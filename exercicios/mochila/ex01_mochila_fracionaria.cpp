/*
 * =============================================================================
 * Exercicio 1 - Mochila Fracionaria (Algoritmo Guloso)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Resolve o problema da mochila fracionaria usando algoritmo guloso.
 *            O ladrao pode levar fracoes de itens.
 *            Ordena por valor/peso e pega o maximo de cada item.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct Item {
    int id;
    double valor;
    double peso;
    double valorPorPeso;
    double fracaoUsada;  // Fracao do item colocada na mochila
};

// Comparador: ordena por valor/peso decrescente
bool compararPorValorPeso(const Item& a, const Item& b) {
    return a.valorPorPeso > b.valorPorPeso;
}

class MochilaFracionaria {
private:
    vector<Item> itens;
    double capacidade;
    double valorTotal;
    double pesoTotal;

public:
    MochilaFracionaria(double cap) : capacidade(cap), valorTotal(0), pesoTotal(0) {}

    void adicionarItem(int id, double valor, double peso) {
        Item item;
        item.id = id;
        item.valor = valor;
        item.peso = peso;
        item.valorPorPeso = valor / peso;
        item.fracaoUsada = 0;
        itens.push_back(item);
    }

    void resolver() {
        // Ordenar por valor/peso (decrescente)
        sort(itens.begin(), itens.end(), compararPorValorPeso);

        double capacidadeRestante = capacidade;
        valorTotal = 0;
        pesoTotal = 0;

        cout << "\n" << string(60, '=') << endl;
        cout << "PROCESSO DE RESOLUCAO (Algoritmo Guloso)" << endl;
        cout << string(60, '=') << endl;

        cout << "\nItens ordenados por valor/peso:" << endl;
        cout << string(50, '-') << endl;
        cout << left << setw(8) << "Item" << setw(12) << "Valor"
             << setw(12) << "Peso" << "Valor/Peso" << endl;
        cout << string(50, '-') << endl;

        for (const Item& item : itens) {
            cout << left << setw(8) << item.id
                 << setw(12) << fixed << setprecision(2) << item.valor
                 << setw(12) << item.peso
                 << item.valorPorPeso << endl;
        }

        cout << "\nCapacidade da mochila: " << capacidade << " Kg" << endl;
        cout << "\nProcesso de preenchimento:" << endl;
        cout << string(50, '-') << endl;

        for (Item& item : itens) {
            if (capacidadeRestante <= 0) break;

            if (item.peso <= capacidadeRestante) {
                // Pode colocar o item inteiro
                item.fracaoUsada = 1.0;
                valorTotal += item.valor;
                pesoTotal += item.peso;
                capacidadeRestante -= item.peso;

                cout << "Item " << item.id << ": " << fixed << setprecision(0)
                     << (item.fracaoUsada * 100) << "% (completo)" << endl;
                cout << "  + R$ " << item.valor << " | Peso: " << item.peso << " Kg" << endl;
                cout << "  Capacidade restante: " << capacidadeRestante << " Kg" << endl;
            } else if (capacidadeRestante > 0) {
                // Colocar fracao do item
                item.fracaoUsada = capacidadeRestante / item.peso;
                double valorFracao = item.valor * item.fracaoUsada;
                valorTotal += valorFracao;
                pesoTotal += capacidadeRestante;

                cout << "Item " << item.id << ": " << fixed << setprecision(1)
                     << (item.fracaoUsada * 100) << "% (fracionado)" << endl;
                cout << "  + R$ " << valorFracao << " | Peso: " << capacidadeRestante << " Kg" << endl;

                capacidadeRestante = 0;
                cout << "  Capacidade restante: 0 Kg (CHEIA!)" << endl;
            }
        }
    }

    void mostrarResultado() {
        cout << "\n" << string(60, '=') << endl;
        cout << "SOLUCAO OTIMA (MOCHILA FRACIONARIA)" << endl;
        cout << string(60, '=') << endl;

        cout << "\nItens selecionados:" << endl;
        cout << string(55, '-') << endl;
        cout << left << setw(8) << "Item" << setw(12) << "Fracao"
             << setw(15) << "Valor (R$)" << "Peso (Kg)" << endl;
        cout << string(55, '-') << endl;

        for (const Item& item : itens) {
            if (item.fracaoUsada > 0) {
                cout << left << setw(8) << item.id
                     << setw(12) << fixed << setprecision(1) << (item.fracaoUsada * 100) << "%"
                     << setw(15) << setprecision(2) << (item.valor * item.fracaoUsada)
                     << (item.peso * item.fracaoUsada) << endl;
            }
        }

        cout << string(55, '-') << endl;
        cout << left << setw(8) << "TOTAL" << setw(12) << ""
             << setw(15) << valorTotal << pesoTotal << endl;
        cout << string(55, '=') << endl;

        cout << "\nResumo:" << endl;
        cout << "  Valor maximo: R$ " << fixed << setprecision(2) << valorTotal << endl;
        cout << "  Peso total: " << pesoTotal << " Kg" << endl;
        cout << "  Capacidade: " << capacidade << " Kg" << endl;
        cout << "  Utilizacao: " << (pesoTotal / capacidade * 100) << "%" << endl;
    }
};

int main() {
    cout << "==================================================" << endl;
    cout << "  PROBLEMA DA MOCHILA FRACIONARIA" << endl;
    cout << "  (Algoritmo Guloso)" << endl;
    cout << "==================================================" << endl;

    // Exemplo do material de aula
    cout << "\n--- Exemplo do Material ---" << endl;
    cout << "Capacidade: 50 Kg" << endl;
    cout << "Itens: 3" << endl;

    MochilaFracionaria mochila(50);
    mochila.adicionarItem(1, 60, 10);   // Valor/Peso = 6
    mochila.adicionarItem(2, 100, 20);  // Valor/Peso = 5
    mochila.adicionarItem(3, 120, 30);  // Valor/Peso = 4

    mochila.resolver();
    mochila.mostrarResultado();

    // Modo interativo
    cout << "\n" << string(50, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(50, '=') << endl;
    cout << "Deseja inserir seus proprios dados? (s/n): ";

    char opcao;
    cin >> opcao;

    if (opcao == 's' || opcao == 'S') {
        double capacidade;
        int n;

        cout << "\nCapacidade da mochila (Kg): ";
        cin >> capacidade;
        cout << "Numero de itens: ";
        cin >> n;

        MochilaFracionaria mochila2(capacidade);

        for (int i = 0; i < n; i++) {
            double valor, peso;
            cout << "\nItem " << (i + 1) << ":" << endl;
            cout << "  Valor (R$): ";
            cin >> valor;
            cout << "  Peso (Kg): ";
            cin >> peso;

            mochila2.adicionarItem(i + 1, valor, peso);
        }

        mochila2.resolver();
        mochila2.mostrarResultado();
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
