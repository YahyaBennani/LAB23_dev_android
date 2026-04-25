package com.example.jnidemo;

import androidx.appcompat.app.AppCompatActivity;
import android.graphics.Color;
import android.os.Bundle;
import android.view.View;
import android.widget.Button;
import android.widget.EditText;
import android.widget.TextView;
import android.widget.Toast;

import java.util.Locale;

public class MainActivity extends AppCompatActivity {

    // Déclarations des méthodes natives
    public native boolean isDebugDetected();
    public native String helloFromJNI();
    public native int factorial(int n);
    public native String reverseString(String s);
    public native int sumArray(int[] values);
    public native int[] multiplyMatrices(int[] a, int[] b);

    // Chargement de la bibliothèque native
    static {
        System.loadLibrary("native-lib");
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        TextView tvStatus = findViewById(R.id.tvStatus);
        TextView tvHello = findViewById(R.id.tvHello);
        
        // Sections interactives
        final EditText etFactorial = findViewById(R.id.etFactorial);
        final Button btnFactorial = findViewById(R.id.btnFactorial);
        final TextView tvFactResult = findViewById(R.id.tvFactResult);

        final EditText etReverse = findViewById(R.id.etReverse);
        final Button btnReverse = findViewById(R.id.btnReverse);
        final TextView tvReverseResult = findViewById(R.id.tvReverseResult);

        final EditText etArray = findViewById(R.id.etArray);
        final Button btnArray = findViewById(R.id.btnArray);
        final TextView tvArrayResult = findViewById(R.id.tvArrayResult);

        final EditText etMatrixA = findViewById(R.id.etMatrixA);
        final EditText etMatrixB = findViewById(R.id.etMatrixB);
        final Button btnMatrix = findViewById(R.id.btnMatrix);
        final TextView tvMatrixResult = findViewById(R.id.tvMatrixResult);

        // --- CONTRÔLE DE SÉCURITÉ ---
        boolean suspicious = isDebugDetected();

        if (suspicious) {
            tvStatus.setText("État sécurité : ALERTE (Environnement suspect)");
            tvStatus.setTextColor(Color.parseColor("#FF9800")); // Orange (Alerte non bloquante)
            tvHello.setText(helloFromJNI() + " (Attention)");
            Toast.makeText(this, "Note : Détection native d'un environnement d'analyse", Toast.LENGTH_SHORT).show();
        } else {
            tvStatus.setText("État sécurité : OK");
            tvStatus.setTextColor(Color.parseColor("#2E7D32")); // Vert foncé
            tvHello.setText(helloFromJNI());
        }

        // --- LISTENERS TOUJOURS ACTIFS (POUR LE TP) ---
        btnFactorial.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                String input = etFactorial.getText().toString().trim();
                if (!input.isEmpty()) {
                    try {
                        int n = Integer.parseInt(input);
                        int result = factorial(n);
                        if (result >= 0) tvFactResult.setText("Résultat : " + result);
                        else tvFactResult.setText("Erreur : " + result);
                    } catch (NumberFormatException e) {
                        Toast.makeText(MainActivity.this, "Entrez un nombre", Toast.LENGTH_SHORT).show();
                    }
                }
            }
        });

        btnReverse.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                String input = etReverse.getText().toString();
                if (!input.isEmpty()) {
                    tvReverseResult.setText("Résultat : " + reverseString(input));
                }
            }
        });

        btnArray.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                String input = etArray.getText().toString().trim();
                if (!input.isEmpty()) {
                    try {
                        int[] nums = parseMatrix(input);
                        tvArrayResult.setText("Résultat : " + sumArray(nums));
                    } catch (Exception e) {
                        Toast.makeText(MainActivity.this, "Erreur format", Toast.LENGTH_SHORT).show();
                    }
                }
            }
        });

        btnMatrix.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                String inputA = etMatrixA.getText().toString().trim();
                String inputB = etMatrixB.getText().toString().trim();
                if (!inputA.isEmpty() && !inputB.isEmpty()) {
                    try {
                        int[] a = parseMatrix(inputA);
                        int[] b = parseMatrix(inputB);
                        int[] res = multiplyMatrices(a, b);
                        if (res != null) {
                            tvMatrixResult.setText(String.format(Locale.US, "Résultat : [%d %d, %d %d]",
                                    res[0], res[1], res[2], res[3]));
                        }
                    } catch (Exception e) {
                        Toast.makeText(MainActivity.this, "Format invalide", Toast.LENGTH_SHORT).show();
                    }
                }
            }
        });
    }

    private int[] parseMatrix(String input) {
        String[] parts = input.split("[\\s,]+");
        int[] result = new int[parts.length];
        for (int i = 0; i < parts.length; i++) {
            result[i] = Integer.parseInt(parts[i]);
        }
        return result;
    }
}