/*
 * =============================================================================
 * Exercicio 3 - Resolver Labirinto (Backtracking)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Encontra TODOS os caminhos possiveis em um labirinto.
 *            0 = caminho livre, 1 = parede
 *            Encontra tambem o caminho mais curto.
 *            Suporta movimento em 4 ou 8 direcoes.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

class Labirinto {
private:
    int linhas, colunas;
    vector<vector<int>> mapa;
    vector<vector<bool>> visitado;
    int inicioL, inicioC, fimL, fimC;

    vector<vector<pair<int, int>>> todosCaminhos;
    vector<pair<int, int>> caminhoAtual;

    // Direcoes: 4 direcoes (cima, baixo, esquerda, direita)
    int d4L[4] = {-1, 1, 0, 0};
    int d4C[4] = {0, 0, -1, 1};
    string d4Nome[4] = {"Cima", "Baixo", "Esquerda", "Direita"};

    // Direcoes: 8 direcoes (inclui diagonais)
    int d8L[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int d8C[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    string d8Nome[8] = {"Cima", "Baixo", "Esq", "Dir", "NO", "NE", "SO", "SE"};

    bool usarDiagonais;

    bool posicaoValida(int l, int c) {
        return l >= 0 && l < linhas && c >= 0 && c < colunas;
    }

    bool podeMover(int l, int c) {
        return posicaoValida(l, c) && mapa[l][c] == 0 && !visitado[l][c];
    }

    void encontrarCaminhos(int l, int c) {
        // Chegou ao destino
        if (l == fimL && c == fimC) {
            todosCaminhos.push_back(caminhoAtual);
            return;
        }

        int numDirecoes = usarDiagonais ? 8 : 4;
        int* dL = usarDiagonais ? d8L : d4L;
        int* dC = usarDiagonais ? d8C : d4C;

        for (int d = 0; d < numDirecoes; d++) {
            int novoL = l + dL[d];
            int novoC = c + dC[d];

            if (podeMover(novoL, novoC)) {
                visitado[novoL][novoC] = true;
                caminhoAtual.push_back({novoL, novoC});

                encontrarCaminhos(novoL, novoC);

                // Backtrack
                caminhoAtual.pop_back();
                visitado[novoL][novoC] = false;
            }
        }
    }

public:
    Labirinto(int l, int c) : linhas(l), colunas(c), usarDiagonais(false) {
        mapa.resize(linhas, vector<int>(colunas, 0));
        visitado.resize(linhas, vector<bool>(colunas, false));
    }

    void setParede(int l, int c) {
        if (posicaoValida(l, c)) {
            mapa[l][c] = 1;
        }
    }

    void setInicio(int l, int c) {
        inicioL = l;
        inicioC = c;
    }

    void setFim(int l, int c) {
        fimL = l;
        fimC = c;
    }

    void setUsarDiagonais(bool usar) {
        usarDiagonais = usar;
    }

    void resolver() {
        todosCaminhos.clear();
        caminhoAtual.clear();

        // Resetar visitados
        for (int i = 0; i < linhas; i++) {
            for (int j = 0; j < colunas; j++) {
                visitado[i][j] = false;
            }
        }

        // Iniciar do ponto de inicio
        visitado[inicioL][inicioC] = true;
        caminhoAtual.push_back({inicioL, inicioC});

        encontrarCaminhos(inicioL, inicioC);
    }

    void imprimirMapa() {
        cout << "\n  ";
        for (int j = 0; j < colunas; j++) {
            cout << j << " ";
        }
        cout << endl;

        for (int i = 0; i < linhas; i++) {
            cout << i << " ";
            for (int j = 0; j < colunas; j++) {
                if (i == inicioL && j == inicioC) {
                    cout << "S ";  // Start
                } else if (i == fimL && j == fimC) {
                    cout << "E ";  // End
                } else if (mapa[i][j] == 1) {
                    cout << "# ";  // Parede
                } else {
                    cout << ". ";  // Caminho livre
                }
            }
            cout << endl;
        }
    }

    void imprimirCaminho(const vector<pair<int, int>>& caminho) {
        vector<vector<char>> visual(linhas, vector<char>(colunas, '.'));

        // Marcar paredes
        for (int i = 0; i < linhas; i++) {
            for (int j = 0; j < colunas; j++) {
                if (mapa[i][j] == 1) {
                    visual[i][j] = '#';
                }
            }
        }

        // Marcar caminho
        for (size_t i = 0; i < caminho.size(); i++) {
            int l = caminho[i].first;
            int c = caminho[i].second;
            if (i == 0) {
                visual[l][c] = 'S';
            } else if (i == caminho.size() - 1) {
                visual[l][c] = 'E';
            } else {
                visual[l][c] = '*';
            }
        }

        cout << "\n  ";
        for (int j = 0; j < colunas; j++) cout << j << " ";
        cout << endl;

        for (int i = 0; i < linhas; i++) {
            cout << i << " ";
            for (int j = 0; j < colunas; j++) {
                cout << visual[i][j] << " ";
            }
            cout << endl;
        }
    }

    void mostrarResultados() {
        cout << "\n" << string(50, '=') << endl;
        cout << "RESULTADOS" << endl;
        cout << string(50, '=') << endl;

        if (todosCaminhos.empty()) {
            cout << "Nenhum caminho encontrado!" << endl;
            return;
        }

        cout << "Total de caminhos encontrados: " << todosCaminhos.size() << endl;

        // Encontrar o caminho mais curto
        int menorTamanho = INT_MAX;
        int indiceMenor = 0;

        for (size_t i = 0; i < todosCaminhos.size(); i++) {
            if ((int)todosCaminhos[i].size() < menorTamanho) {
                menorTamanho = todosCaminhos[i].size();
                indiceMenor = i;
            }
        }

        cout << "\nCAMINHO MAIS CURTO (Caminho " << (indiceMenor + 1) << "):" << endl;
        cout << "Tamanho: " << menorTamanho << " passos" << endl;
        imprimirCaminho(todosCaminhos[indiceMenor]);

        // Mostrar coordenadas do caminho mais curto
        cout << "\nSequencia de passos:" << endl;
        for (size_t i = 0; i < todosCaminhos[indiceMenor].size(); i++) {
            cout << "(" << todosCaminhos[indiceMenor][i].first << ","
                 << todosCaminhos[indiceMenor][i].second << ")";
            if (i < todosCaminhos[indiceMenor].size() - 1) cout << " -> ";
        }
        cout << endl;

        // Mostrar todos os caminhos?
        cout << "\nDeseja ver todos os " << todosCaminhos.size() << " caminhos? (s/n): ";
        char opcao;
        cin >> opcao;

        if (opcao == 's' || opcao == 'S') {
            for (size_t i = 0; i < todosCaminhos.size(); i++) {
                cout << "\n--- Caminho " << (i + 1) << " (tamanho: "
                     << todosCaminhos[i].size() << ") ---" << endl;
                imprimirCaminho(todosCaminhos[i]);
            }
        }
    }
};

int main() {
    cout << "==================================================" << endl;
    cout << "  RESOLVER LABIRINTO (BACKTRACKING)" << endl;
    cout << "==================================================" << endl;
    cout << "Encontra TODOS os caminhos possiveis e o mais curto" << endl;
    cout << "S = Inicio, E = Fim, # = Parede, . = Livre" << endl;
    cout << "==================================================" << endl;

    // Criar labirinto de exemplo
    Labirinto lab(6, 6);

    // Definir paredes
    lab.setParede(0, 2);
    lab.setParede(1, 2);
    lab.setParede(2, 2);
    lab.setParede(2, 3);
    lab.setParede(3, 0);
    lab.setParede(3, 4);
    lab.setParede(4, 1);
    lab.setParede(4, 4);

    // Definir inicio e fim
    lab.setInicio(0, 0);
    lab.setFim(5, 5);

    cout << "\nMapa do labirinto:" << endl;
    lab.imprimirMapa();

    // Resolver com 4 direcoes
    cout << "\n" << string(50, '-') << endl;
    cout << "MODO: 4 DIRECOES (cima, baixo, esquerda, direita)" << endl;
    cout << string(50, '-') << endl;

    lab.setUsarDiagonais(false);
    lab.resolver();
    lab.mostrarResultados();

    // Resolver com 8 direcoes
    cout << "\n" << string(50, '-') << endl;
    cout << "MODO: 8 DIRECOES (inclui diagonais)" << endl;
    cout << string(50, '-') << endl;

    lab.setUsarDiagonais(true);
    lab.resolver();
    lab.mostrarResultados();

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
