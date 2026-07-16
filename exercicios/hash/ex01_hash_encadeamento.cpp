/*
 * =============================================================================
 * Exercicio 1 - Tabela Hash com Encadeamento
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Demonstra a insercao das chaves 5, 28, 19, 15, 20, 33, 12, 17 e 10
 *            em uma tabela hash com colisoes resolvidas por encadeamento.
 *            Tabela com 9 posicoes e funcao hash h(k) = k mod 9.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

const int TABLE_SIZE = 9;

class HashTable {
private:
    vector<list<int>> table;

public:
    HashTable() {
        table.resize(TABLE_SIZE);
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insert(int key) {
        int index = hashFunction(key);
        table[index].push_back(key);
        cout << "Inserindo " << key << " na posicao " << index << endl;
    }

    bool search(int key) {
        int index = hashFunction(key);
        for (int element : table[index]) {
            if (element == key) {
                return true;
            }
        }
        return false;
    }

    void display() {
        cout << "\n=== Tabela Hash com Encadeamento ===" << endl;
        cout << "Funcao Hash: h(k) = k mod " << TABLE_SIZE << endl;
        cout << "----------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Posicao " << i << ": ";
            if (table[i].empty()) {
                cout << "[vazio]";
            } else {
                bool first = true;
                for (int element : table[i]) {
                    if (!first) cout << " -> ";
                    cout << element;
                    first = false;
                }
            }
            cout << endl;
        }
        cout << "----------------------------------------" << endl;
    }
};

int main() {
    HashTable ht;

    // Chaves a serem inseridas
    int keys[] = {5, 28, 19, 15, 20, 33, 12, 17, 10};
    int n = sizeof(keys) / sizeof(keys[0]);

    cout << "==================================================" << endl;
    cout << "  TABELA HASH COM ENCADEAMENTO" << endl;
    cout << "==================================================" << endl;
    cout << "Tamanho da tabela: " << TABLE_SIZE << endl;
    cout << "Funcao hash: h(k) = k mod " << TABLE_SIZE << endl;
    cout << "==================================================" << endl;
    cout << "\nInserindo chaves: ";
    for (int i = 0; i < n; i++) {
        cout << keys[i];
        if (i < n - 1) cout << ", ";
    }
    cout << endl << endl;

    // Demonstrando o calculo do hash para cada chave
    cout << "Calculo do hash para cada chave:" << endl;
    cout << "----------------------------------------" << endl;
    for (int i = 0; i < n; i++) {
        cout << "h(" << keys[i] << ") = " << keys[i] << " mod " << TABLE_SIZE
             << " = " << (keys[i] % TABLE_SIZE) << endl;
    }
    cout << "----------------------------------------" << endl << endl;

    // Inserindo as chaves
    cout << "Processo de insercao:" << endl;
    cout << "----------------------------------------" << endl;
    for (int i = 0; i < n; i++) {
        ht.insert(keys[i]);
    }

    // Exibindo a tabela final
    ht.display();

    // Demonstrando busca
    cout << "\nTestando busca:" << endl;
    cout << "Buscar 19: " << (ht.search(19) ? "Encontrado" : "Nao encontrado") << endl;
    cout << "Buscar 50: " << (ht.search(50) ? "Encontrado" : "Nao encontrado") << endl;

    return 0;
}
