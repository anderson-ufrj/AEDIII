/*
 * =============================================================================
 * Exercicio 2 - Mochila 0-1 (Programacao Dinamica)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Resolve o problema da mochila 0-1 usando programacao dinamica.
 *            O ladrao deve levar itens inteiros (nao pode fracionar).
 *            Usa tabela DP[i][w] para encontrar valor maximo.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct Item {
    int id;
    int valor;
    int peso;
};

class Mochila01 {
private:
    vector<Item> itens;
    int capacidade;
    vector<vector<int>> dp;
    vector<bool> itensSelecionados;

public:
    Mochila01(int cap) : capacidade(cap) {}

    void adicionarItem(int id, int valor, int peso) {
        itens.push_back({id, valor, peso});
    }

    int resolver() {
        int n = itens.size();

        // Criar tabela DP: dp[i][w] = valor maximo usando itens 0..i-1 com capacidade w
        dp.assign(n + 1, vector<int>(capacidade + 1, 0));

        // Preencher tabela
        for (int i = 1; i <= n; i++) {
            for (int w = 0; w <= capacidade; w++) {
                // Nao incluir item i
                dp[i][w] = dp[i - 1][w];

                // Incluir item i (se couber)
                if (itens[i - 1].peso <= w) {
                    int valorComItem = dp[i - 1][w - itens[i - 1].peso] + itens[i - 1].valor;
                    dp[i][w] = max(dp[i][w], valorComItem);
                }
            }
        }

        return dp[n][capacidade];
    }

    void reconstruirSolucao() {
        int n = itens.size();
        itensSelecionados.assign(n, false);

        int w = capacidade;
        for (int i = n; i > 0 && w > 0; i--) {
            // Se o valor mudou, significa que o item i foi incluido
            if (dp[i][w] != dp[i - 1][w]) {
                itensSelecionados[i - 1] = true;
                w -= itens[i - 1].peso;
            }
        }
    }

    void mostrarTabelaDP() {
        int n = itens.size();

        cout << "\n" << string(60, '=') << endl;
        cout << "TABELA DE PROGRAMACAO DINAMICA" << endl;
        cout << string(60, '=') << endl;

        // Cabecalho
        cout << "     | ";
        for (int w = 0; w <= capacidade; w++) {
            cout << setw(4) << w;
        }
        cout << endl;
        cout << string(8 + 4 * (capacidade + 1), '-') << endl;

        for (int i = 0; i <= n; i++) {
            if (i == 0) {
                cout << setw(4) << "0" << " | ";
            } else {
                cout << "I" << itens[i-1].id << " " << setw(2) << " | ";
            }

            for (int w = 0; w <= capacidade; w++) {
                cout << setw(4) << dp[i][w];
            }
            cout << endl;
        }
    }

    void mostrarResultado() {
        int valorTotal = dp[itens.size()][capacidade];
        int pesoTotal = 0;

        cout << "\n" << string(60, '=') << endl;
        cout << "SOLUCAO OTIMA (MOCHILA 0-1)" << endl;
        cout << string(60, '=') << endl;

        cout << "\nItens selecionados:" << endl;
        cout << string(45, '-') << endl;
        cout << left << setw(8) << "Item" << setw(15) << "Valor (R$)"
             << "Peso (Kg)" << endl;
        cout << string(45, '-') << endl;

        for (size_t i = 0; i < itens.size(); i++) {
            if (itensSelecionados[i]) {
                cout << left << setw(8) << itens[i].id
                     << setw(15) << itens[i].valor
                     << itens[i].peso << endl;
                pesoTotal += itens[i].peso;
            }
        }

        cout << string(45, '-') << endl;
        cout << left << setw(8) << "TOTAL" << setw(15) << valorTotal
             << pesoTotal << endl;
        cout << string(45, '=') << endl;

        cout << "\nResumo:" << endl;
        cout << "  Valor maximo: R$ " << valorTotal << endl;
        cout << "  Peso total: " << pesoTotal << " Kg" << endl;
        cout << "  Capacidade: " << capacidade << " Kg" << endl;
        cout << "  Utilizacao: " << fixed << setprecision(1)
             << (100.0 * pesoTotal / capacidade) << "%" << endl;
    }

    void mostrarComparacao() {
        cout << "\n" << string(60, '=') << endl;
        cout << "COMPARACAO: GULOSO vs PROGRAMACAO DINAMICA" << endl;
        cout << string(60, '=') << endl;

        cout << "\nAbordagem Gulosa (por valor/peso):" << endl;
        cout << "  - Ordenaria: Item 1 (6), Item 2 (5), Item 3 (4)" << endl;
        cout << "  - Selecionaria: Item 1 (10Kg) + Item 2 (20Kg) = 30Kg" << endl;
        cout << "  - Item 3 (30Kg) nao cabe nos 20Kg restantes" << endl;
        cout << "  - Valor Guloso: R$ 160" << endl;

        cout << "\nAbordagem Programacao Dinamica:" << endl;
        cout << "  - Testa todas as combinacoes possiveis" << endl;
        cout << "  - Encontra combinacao otima: Item 2 + Item 3" << endl;
        cout << "  - Valor DP: R$ " << dp[itens.size()][capacidade] << endl;

        cout << "\n>>> CONCLUSAO: Guloso NAO garante otimo para mochila 0-1!" << endl;
    }
};

int main() {
    cout << "==================================================" << endl;
    cout << "  PROBLEMA DA MOCHILA 0-1" << endl;
    cout << "  (Programacao Dinamica)" << endl;
    cout << "==================================================" << endl;

    // Exemplo do material de aula
    cout << "\n--- Exemplo do Material ---" << endl;
    cout << "Capacidade: 50 Kg" << endl;
    cout << "Item 1: R$ 60, 10 Kg (valor/kg = 6)" << endl;
    cout << "Item 2: R$ 100, 20 Kg (valor/kg = 5)" << endl;
    cout << "Item 3: R$ 120, 30 Kg (valor/kg = 4)" << endl;

    Mochila01 mochila(50);
    mochila.adicionarItem(1, 60, 10);
    mochila.adicionarItem(2, 100, 20);
    mochila.adicionarItem(3, 120, 30);

    int valorMaximo = mochila.resolver();
    cout << "\nValor maximo encontrado: R$ " << valorMaximo << endl;

    mochila.mostrarTabelaDP();
    mochila.reconstruirSolucao();
    mochila.mostrarResultado();
    mochila.mostrarComparacao();

    // Modo interativo
    cout << "\n" << string(50, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(50, '=') << endl;
    cout << "Deseja inserir seus proprios dados? (s/n): ";

    char opcao;
    cin >> opcao;

    if (opcao == 's' || opcao == 'S') {
        int capacidade, n;

        cout << "\nCapacidade da mochila (Kg): ";
        cin >> capacidade;
        cout << "Numero de itens: ";
        cin >> n;

        Mochila01 mochila2(capacidade);

        for (int i = 0; i < n; i++) {
            int valor, peso;
            cout << "\nItem " << (i + 1) << ":" << endl;
            cout << "  Valor (R$): ";
            cin >> valor;
            cout << "  Peso (Kg): ";
            cin >> peso;

            mochila2.adicionarItem(i + 1, valor, peso);
        }

        mochila2.resolver();
        mochila2.reconstruirSolucao();

        cout << "\nDeseja ver a tabela DP? (s/n): ";
        cin >> opcao;
        if (opcao == 's' || opcao == 'S') {
            mochila2.mostrarTabelaDP();
        }

        mochila2.mostrarResultado();
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
