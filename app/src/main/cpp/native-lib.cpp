#include <jni.h>
#include <string>
#include <algorithm>
#include <climits>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/ptrace.h>
#include <errno.h>
#include <android/log.h>

#define LOG_TAG "JNI_DEMO"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// --- CONTROLES DE SECURITE (LABO 2) ---

// 1) Detection de tracage (ptrace)
static bool isBeingTraced() {
    errno = 0;
    long result = ptrace(PTRACE_TRACEME, 0, 0, 0);
    if (result == -1) {
        int err = errno;
        if (err == EPERM) {
            // Sur beaucoup d'Android, ptrace est bloque par SELinux.
            // Ce n'est pas forcement un debugger.
            LOGW("ptrace bloque par le systeme (EPERM) - Probablement pas un debug");
            return false;
        }
        LOGE("Etat suspect : trace/debug detecte (errno=%d)", err);
        return true;
    }
    LOGI("Aucun trace/debug detecte via ptrace");
    return false;
}

// 2) Inspection de /proc/self/maps
static bool containsSuspiciousLibraryNames() {
    FILE* maps = fopen("/proc/self/maps", "r");
    if (!maps) {
        LOGW("Impossible d'ouvrir /proc/self/maps");
        return false;
    }

    char line[512];
    bool detected = false;

    while (fgets(line, sizeof(line), maps)) {
        if (strstr(line, "frida") ||
            strstr(line, "xposed") ||
            strstr(line, "libfrida") ||
            strstr(line, "gdbserver") ||
            strstr(line, "libgdb") ||
            strstr(line, "magisk")) {
            LOGE("Signature suspecte trouvee dans maps : %s", line);
            detected = true;
            break;
        }
    }

    fclose(maps);
    if (!detected) {
        LOGI("Aucune signature suspecte trouvee dans /proc/self/maps");
    }
    return detected;
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_example_jnidemo_MainActivity_isDebugDetected(
        JNIEnv* env,
        jobject /* this */) {
    bool traced = isBeingTraced();
    bool suspiciousMaps = containsSuspiciousLibraryNames();
    return (traced || suspiciousMaps) ? JNI_TRUE : JNI_FALSE;
}

// --- FONCTIONS PRECEDENTES (LABO 1) ---

extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_jnidemo_MainActivity_helloFromJNI(
        JNIEnv* env,
        jobject /* this */) {
    LOGI("Appel de helloFromJNI depuis le natif");
    return env->NewStringUTF("Hello from C++ via JNI !");
}

extern "C"
JNIEXPORT jint JNICALL
Java_com_example_jnidemo_MainActivity_factorial(
        JNIEnv* env,
        jobject /* this */,
        jint n) {
    if (n < 0) return -1;
    long long fact = 1;
    for (int i = 1; i <= n; i++) {
        fact *= i;
        if (fact > INT_MAX) return -2;
    }
    return static_cast<jint>(fact);
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_jnidemo_MainActivity_reverseString(
        JNIEnv* env,
        jobject /* this */,
        jstring javaString) {
    if (javaString == nullptr) return env->NewStringUTF("Erreur");
    const char* chars = env->GetStringUTFChars(javaString, nullptr);
    std::string s(chars);
    env->ReleaseStringUTFChars(javaString, chars);
    std::reverse(s.begin(), s.end());
    return env->NewStringUTF(s.c_str());
}

extern "C"
JNIEXPORT jint JNICALL
Java_com_example_jnidemo_MainActivity_sumArray(
        JNIEnv* env,
        jobject /* this */,
        jintArray array) {
    if (array == nullptr) return -1;
    jsize len = env->GetArrayLength(array);
    jint* elements = env->GetIntArrayElements(array, nullptr);
    long long sum = 0;
    for (jsize i = 0; i < len; i++) sum += elements[i];
    env->ReleaseIntArrayElements(array, elements, 0);
    return (sum > INT_MAX) ? -3 : static_cast<jint>(sum);
}

extern "C"
JNIEXPORT jintArray JNICALL
Java_com_example_jnidemo_MainActivity_multiplyMatrices(
        JNIEnv* env,
        jobject /* this */,
        jintArray matrixA,
        jintArray matrixB) {
    if (matrixA == nullptr || matrixB == nullptr) return nullptr;
    jint* a = env->GetIntArrayElements(matrixA, nullptr);
    jint* b = env->GetIntArrayElements(matrixB, nullptr);
    jintArray resultObj = env->NewIntArray(4);
    jint res[4];
    res[0] = a[0] * b[0] + a[1] * b[2];
    res[1] = a[0] * b[1] + a[1] * b[3];
    res[2] = a[2] * b[0] + a[3] * b[2];
    res[3] = a[2] * b[1] + a[3] * b[3];
    env->SetIntArrayRegion(resultObj, 0, 4, res);
    env->ReleaseIntArrayElements(matrixA, a, JNI_ABORT);
    env->ReleaseIntArrayElements(matrixB, b, JNI_ABORT);
    return resultObj;
}