/*
 * =============================================================================
 * Exercicio 1 - Problema das N-Rainhas (Backtracking)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Calcula o numero de maneiras de posicionar N rainhas em um
 *            tabuleiro NxN de forma que nenhuma rainha ataque outra.
 *            Exibe todas as solucoes possiveis com visualizacao do tabuleiro.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

class NRainhas {
private:
    int n;
    vector<int> tabuleiro;  // tabuleiro[linha] = coluna da rainha
    int totalSolucoes;
    bool mostrarSolucoes;

    // Verifica se e seguro colocar uma rainha na posicao (linha, coluna)
    bool ehSeguro(int linha, int coluna) {
        for (int i = 0; i < linha; i++) {
            // Mesma coluna
            if (tabuleiro[i] == coluna) {
                return false;
            }

            // Diagonal principal (diferenca linha == diferenca coluna)
            if (abs(tabuleiro[i] - coluna) == abs(i - linha)) {
                return false;
            }
        }
        return true;
    }

    // Imprime o tabuleiro
    void imprimirTabuleiro() {
        cout << "\n  ";
        for (int j = 0; j < n; j++) {
            cout << " " << j;
        }
        cout << endl;

        cout << "  +" << string(n * 2 + 1, '-') << "+" << endl;

        for (int i = 0; i < n; i++) {
            cout << i << " |";
            for (int j = 0; j < n; j++) {
                if (tabuleiro[i] == j) {
                    cout << " Q";
                } else {
                    cout << " .";
                }
            }
            cout << " |" << endl;
        }

        cout << "  +" << string(n * 2 + 1, '-') << "+" << endl;
    }

    // Funcao recursiva de backtracking
    void resolver(int linha) {
        // Caso base: todas as rainhas foram posicionadas
        if (linha == n) {
            totalSolucoes++;

            if (mostrarSolucoes) {
                cout << "\n" << string(30, '=') << endl;
                cout << "Solucao " << totalSolucoes << ":" << endl;
                imprimirTabuleiro();

                // Mostrar posicoes
                cout << "Posicoes: ";
                for (int i = 0; i < n; i++) {
                    cout << "(" << i << "," << tabuleiro[i] << ")";
                    if (i < n - 1) cout << " ";
                }
                cout << endl;
            }
            return;
        }

        // Tenta colocar uma rainha em cada coluna da linha atual
        for (int coluna = 0; coluna < n; coluna++) {
            if (ehSeguro(linha, coluna)) {
                tabuleiro[linha] = coluna;  // Coloca a rainha
                resolver(linha + 1);        // Tenta resolver para proxima linha
                tabuleiro[linha] = -1;      // Remove a rainha (backtrack)
            }
        }
    }

public:
    NRainhas(int tamanho) : n(tamanho), totalSolucoes(0), mostrarSolucoes(true) {
        tabuleiro.resize(n, -1);
    }

    void setMostrarSolucoes(bool mostrar) {
        mostrarSolucoes = mostrar;
    }

    int encontrarSolucoes() {
        totalSolucoes = 0;
        resolver(0);
        return totalSolucoes;
    }

    int getN() { return n; }
};

int main() {
    int n;

    cout << "==================================================" << endl;
    cout << "  PROBLEMA DAS N-RAINHAS (BACKTRACKING)" << endl;
    cout << "==================================================" << endl;
    cout << "Posicionar N rainhas em um tabuleiro NxN de forma" << endl;
    cout << "que nenhuma rainha ataque outra." << endl;
    cout << "==================================================" << endl;

    // Demonstracao com N=4 (exemplo classico)
    cout << "\n--- Demonstracao com N=4 ---" << endl;
    NRainhas problema4(4);
    int solucoes = problema4.encontrarSolucoes();

    cout << "\n" << string(50, '=') << endl;
    cout << "TOTAL DE SOLUCOES PARA N=4: " << solucoes << endl;
    cout << string(50, '=') << endl;

    // Tabela de solucoes conhecidas
    cout << "\n" << string(40, '=') << endl;
    cout << "NUMERO DE SOLUCOES POR TAMANHO:" << endl;
    cout << string(40, '=') << endl;
    cout << "| N  | Solucoes |" << endl;
    cout << "|----|----------|" << endl;
    cout << "|  1 |        1 |" << endl;
    cout << "|  2 |        0 |" << endl;
    cout << "|  3 |        0 |" << endl;
    cout << "|  4 |        2 |" << endl;
    cout << "|  5 |       10 |" << endl;
    cout << "|  6 |        4 |" << endl;
    cout << "|  7 |       40 |" << endl;
    cout << "|  8 |       92 |" << endl;
    cout << "|  9 |      352 |" << endl;
    cout << "| 10 |      724 |" << endl;
    cout << "| 11 |     2680 |" << endl;
    cout << "| 12 |    14200 |" << endl;
    cout << string(40, '-') << endl;

    // Modo interativo
    cout << "\n" << string(50, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(50, '=') << endl;

    while (true) {
        cout << "\nDigite o valor de N (4-12, ou 0 para sair): ";
        cin >> n;

        if (n == 0) break;

        if (n < 1 || n > 12) {
            cout << "Valor invalido! Use N entre 1 e 12." << endl;
            continue;
        }

        NRainhas problema(n);

        // Para N grande, perguntar se quer ver todas as solucoes
        if (n > 6) {
            cout << "Deseja ver todas as solucoes? (s/n): ";
            char opcao;
            cin >> opcao;
            problema.setMostrarSolucoes(opcao == 's' || opcao == 'S');
        }

        cout << "\nResolvendo para N = " << n << "..." << endl;

        auto inicio = chrono::high_resolution_clock::now();
        solucoes = problema.encontrarSolucoes();
        auto fim = chrono::high_resolution_clock::now();

        auto duracao = chrono::duration_cast<chrono::milliseconds>(fim - inicio);

        cout << "\n" << string(40, '=') << endl;
        cout << "RESULTADO PARA N = " << n << endl;
        cout << string(40, '=') << endl;
        cout << "Total de solucoes: " << solucoes << endl;
        cout << "Tempo de execucao: " << duracao.count() << " ms" << endl;
        cout << string(40, '=') << endl;
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
