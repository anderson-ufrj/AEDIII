/*
 * =============================================================================
 * Exercicio 2 - Resolvedor de Sudoku 9x9 (Backtracking)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Resolve puzzles de Sudoku 9x9 usando backtracking.
 *            Valida a grade inicial e encontra a solucao unica.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

#define N 9
#define VAZIO 0

class Sudoku {
private:
    int grid[N][N];
    int chamadas;  // Contador de chamadas recursivas

    // Verifica se um numero ja foi usado na linha
    bool usadoNaLinha(int linha, int num) {
        for (int col = 0; col < N; col++) {
            if (grid[linha][col] == num) {
                return true;
            }
        }
        return false;
    }

    // Verifica se um numero ja foi usado na coluna
    bool usadoNaColuna(int col, int num) {
        for (int linha = 0; linha < N; linha++) {
            if (grid[linha][col] == num) {
                return true;
            }
        }
        return false;
    }

    // Verifica se um numero ja foi usado no bloco 3x3
    bool usadoNoBloco(int inicioLinha, int inicioCol, int num) {
        for (int linha = 0; linha < 3; linha++) {
            for (int col = 0; col < 3; col++) {
                if (grid[linha + inicioLinha][col + inicioCol] == num) {
                    return true;
                }
            }
        }
        return false;
    }

    // Verifica se e seguro colocar um numero na posicao
    bool ehSeguro(int linha, int col, int num) {
        return !usadoNaLinha(linha, num) &&
               !usadoNaColuna(col, num) &&
               !usadoNoBloco(linha - linha % 3, col - col % 3, num);
    }

    // Encontra a proxima celula vazia
    bool encontrarVazia(int& linha, int& col) {
        for (linha = 0; linha < N; linha++) {
            for (col = 0; col < N; col++) {
                if (grid[linha][col] == VAZIO) {
                    return true;
                }
            }
        }
        return false;
    }

public:
    Sudoku() : chamadas(0) {
        memset(grid, 0, sizeof(grid));
    }

    // Carrega um puzzle
    void carregar(int puzzle[N][N]) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                grid[i][j] = puzzle[i][j];
            }
        }
    }

    // Valida se a grade inicial e valida
    bool validarGradeInicial() {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[i][j] != VAZIO) {
                    int num = grid[i][j];
                    grid[i][j] = VAZIO;  // Temporariamente remove

                    if (!ehSeguro(i, j, num)) {
                        grid[i][j] = num;  // Restaura
                        cout << "Erro: Numero " << num << " invalido na posicao ("
                             << i << "," << j << ")" << endl;
                        return false;
                    }

                    grid[i][j] = num;  // Restaura
                }
            }
        }
        return true;
    }

    // Resolve o Sudoku usando backtracking
    bool resolver() {
        chamadas++;
        int linha, col;

        // Se nao ha celulas vazias, esta resolvido
        if (!encontrarVazia(linha, col)) {
            return true;
        }

        // Tenta numeros de 1 a 9
        for (int num = 1; num <= 9; num++) {
            if (ehSeguro(linha, col, num)) {
                grid[linha][col] = num;  // Tenta o numero

                if (resolver()) {
                    return true;  // Sucesso!
                }

                grid[linha][col] = VAZIO;  // Backtrack
            }
        }

        return false;  // Nenhum numero funciona
    }

    // Imprime o grid
    void imprimir() {
        cout << "+-------+-------+-------+" << endl;
        for (int i = 0; i < N; i++) {
            cout << "| ";
            for (int j = 0; j < N; j++) {
                if (grid[i][j] == VAZIO) {
                    cout << ". ";
                } else {
                    cout << grid[i][j] << " ";
                }
                if ((j + 1) % 3 == 0) cout << "| ";
            }
            cout << endl;
            if ((i + 1) % 3 == 0) {
                cout << "+-------+-------+-------+" << endl;
            }
        }
    }

    int getChamadas() { return chamadas; }
    void resetChamadas() { chamadas = 0; }

    // Conta celulas vazias
    int contarVazias() {
        int count = 0;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[i][j] == VAZIO) count++;
            }
        }
        return count;
    }
};

int main() {
    cout << "==================================================" << endl;
    cout << "  RESOLVEDOR DE SUDOKU 9x9 (BACKTRACKING)" << endl;
    cout << "==================================================" << endl;

    // Puzzle FACIL
    int puzzleFacil[N][N] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    // Puzzle MEDIO
    int puzzleMedio[N][N] = {
        {0, 0, 0, 6, 0, 0, 4, 0, 0},
        {7, 0, 0, 0, 0, 3, 6, 0, 0},
        {0, 0, 0, 0, 9, 1, 0, 8, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 5, 0, 1, 8, 0, 0, 0, 3},
        {0, 0, 0, 3, 0, 6, 0, 4, 5},
        {0, 4, 0, 2, 0, 0, 0, 6, 0},
        {9, 0, 3, 0, 0, 0, 0, 0, 0},
        {0, 2, 0, 0, 0, 0, 1, 0, 0}
    };

    // Puzzle DIFICIL (do material)
    int puzzleDificil[N][N] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };

    Sudoku sudoku;
    int opcao;

    while (true) {
        cout << "\n" << string(40, '-') << endl;
        cout << "Escolha um puzzle:" << endl;
        cout << "1 - Facil" << endl;
        cout << "2 - Medio" << endl;
        cout << "3 - Dificil (exemplo do material)" << endl;
        cout << "0 - Sair" << endl;
        cout << "Opcao: ";
        cin >> opcao;

        if (opcao == 0) break;

        int (*puzzle)[N];
        string dificuldade;

        switch (opcao) {
            case 1:
                puzzle = puzzleFacil;
                dificuldade = "FACIL";
                break;
            case 2:
                puzzle = puzzleMedio;
                dificuldade = "MEDIO";
                break;
            case 3:
                puzzle = puzzleDificil;
                dificuldade = "DIFICIL";
                break;
            default:
                cout << "Opcao invalida!" << endl;
                continue;
        }

        sudoku.carregar(puzzle);
        sudoku.resetChamadas();

        cout << "\n" << string(40, '=') << endl;
        cout << "PUZZLE " << dificuldade << endl;
        cout << string(40, '=') << endl;
        cout << "Celulas vazias: " << sudoku.contarVazias() << endl;
        cout << "\nPuzzle inicial:" << endl;
        sudoku.imprimir();

        // Validar grade
        if (!sudoku.validarGradeInicial()) {
            cout << "Grade inicial INVALIDA!" << endl;
            continue;
        }
        cout << "Grade inicial valida." << endl;

        // Resolver
        cout << "\nResolvendo..." << endl;
        auto inicio = chrono::high_resolution_clock::now();
        bool resolvido = sudoku.resolver();
        auto fim = chrono::high_resolution_clock::now();
        auto duracao = chrono::duration_cast<chrono::microseconds>(fim - inicio);

        if (resolvido) {
            cout << "\n" << string(40, '=') << endl;
            cout << "SOLUCAO ENCONTRADA!" << endl;
            cout << string(40, '=') << endl;
            sudoku.imprimir();

            cout << "\nEstatisticas:" << endl;
            cout << "  Chamadas recursivas: " << sudoku.getChamadas() << endl;
            cout << "  Tempo: " << duracao.count() << " microsegundos" << endl;
        } else {
            cout << "Nao foi possivel resolver o puzzle!" << endl;
        }
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
