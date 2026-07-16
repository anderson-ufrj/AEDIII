/*
 * =============================================================================
 * Exercicio 3 - Funcao Hash por Multiplicacao
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Calcula as localizacoes para as chaves 61, 62, 63, 64 e 65
 *            usando tabela hash de tamanho m = 1000 e funcao hash
 *            h(k) = floor(m * (kA mod 1)) para A = (sqrt(5) - 1) / 2
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
    const int m = 1000;
    const double A = (sqrt(5.0) - 1.0) / 2.0;  // Constante de Knuth

    int keys[] = {61, 62, 63, 64, 65};
    int n = sizeof(keys) / sizeof(keys[0]);

    cout << "==================================================" << endl;
    cout << "  FUNCAO HASH POR MULTIPLICACAO" << endl;
    cout << "==================================================" << endl;
    cout << fixed << setprecision(10);
    cout << "Tamanho da tabela (m): " << m << endl;
    cout << "Constante A = (sqrt(5) - 1) / 2 = " << A << endl;
    cout << "Funcao hash: h(k) = floor(m * (kA mod 1))" << endl;
    cout << "==================================================" << endl;

    cout << "\nNota: 'kA mod 1' significa a parte fracionaria de k*A" << endl;
    cout << "      Ou seja, k*A - floor(k*A)" << endl;

    cout << "\n" << string(70, '-') << endl;
    printf("| %-6s | %-15s | %-15s | %-15s | %-6s |\n",
           "Chave", "k * A", "kA mod 1", "m * (kA mod 1)", "h(k)");
    cout << string(70, '-') << endl;

    for (int i = 0; i < n; i++) {
        int k = keys[i];

        // Passo 1: Calcular k * A
        double kA = k * A;

        // Passo 2: Calcular a parte fracionaria (kA mod 1)
        double fracional = kA - floor(kA);

        // Passo 3: Multiplicar por m
        double mFracional = m * fracional;

        // Passo 4: Arredondar para baixo (floor)
        int hash = (int)floor(mFracional);

        printf("| %-6d | %-15.6f | %-15.10f | %-15.6f | %-6d |\n",
               k, kA, fracional, mFracional, hash);
    }

    cout << string(70, '-') << endl;

    cout << "\n==================================================" << endl;
    cout << "RESUMO DAS LOCALIZACOES:" << endl;
    cout << "==================================================" << endl;

    for (int i = 0; i < n; i++) {
        int k = keys[i];
        double kA = k * A;
        double fracional = kA - floor(kA);
        int hash = (int)floor(m * fracional);
        cout << "h(" << k << ") = " << hash << endl;
    }

    cout << "\n==================================================" << endl;
    cout << "CALCULO DETALHADO PASSO A PASSO:" << endl;
    cout << "==================================================" << endl;

    cout << setprecision(10);
    for (int i = 0; i < n; i++) {
        int k = keys[i];
        double kA = k * A;
        double fracional = kA - floor(kA);
        double mFracional = m * fracional;
        int hash = (int)floor(mFracional);

        cout << "\nChave k = " << k << ":" << endl;
        cout << "  1. k * A = " << k << " * " << A << " = " << kA << endl;
        cout << "  2. kA mod 1 = " << kA << " - " << floor(kA) << " = " << fracional << endl;
        cout << "  3. m * (kA mod 1) = " << m << " * " << fracional << " = " << mFracional << endl;
        cout << "  4. h(" << k << ") = floor(" << mFracional << ") = " << hash << endl;
    }

    cout << "\n==================================================" << endl;
    cout << "OBSERVACAO:" << endl;
    cout << "==================================================" << endl;
    cout << "A constante A = (sqrt(5) - 1) / 2 e conhecida como" << endl;
    cout << "'razao aurea conjugada' e foi sugerida por Knuth." << endl;
    cout << "Ela produz uma boa distribuicao das chaves na tabela." << endl;

    return 0;
}
