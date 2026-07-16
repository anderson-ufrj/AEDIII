/*
 * =============================================================================
 * Exercicio 5 - Encadeamento vs Enderecamento Aberto
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Considerando as chaves 4, 5, 7 e 15 e tamanho do vetor n = 4.
 *            Utiliza funcao hash: chave mod n
 *            Apresenta versao com encadeamento e enderecamento aberto.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

const int TABLE_SIZE = 4;

// ============== VERSAO COM ENCADEAMENTO ==============
class HashTableEncadeamento {
private:
    vector<list<int>> table;

public:
    HashTableEncadeamento() {
        table.resize(TABLE_SIZE);
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insert(int key) {
        int index = hashFunction(key);
        table[index].push_back(key);
    }

    void display() {
        cout << "\n=== ENCADEAMENTO ===" << endl;
        cout << "Funcao: h(k) = k mod " << TABLE_SIZE << endl;
        cout << string(30, '-') << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "]: ";
            if (table[i].empty()) {
                cout << "NULL";
            } else {
                bool first = true;
                for (int element : table[i]) {
                    if (!first) cout << " -> ";
                    cout << element;
                    first = false;
                }
                cout << " -> NULL";
            }
            cout << endl;
        }
    }
};

// ============== VERSAO COM ENDERECAMENTO ABERTO (Linear Probing) ==============
class HashTableEnderecamento {
private:
    vector<int> table;
    vector<bool> occupied;

public:
    HashTableEnderecamento() {
        table.resize(TABLE_SIZE, -1);
        occupied.resize(TABLE_SIZE, false);
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insert(int key) {
        int index = hashFunction(key);
        int originalIndex = index;
        int tentativas = 0;

        cout << "Inserindo " << key << ": h(" << key << ") = " << index;

        // Linear probing
        while (occupied[index]) {
            tentativas++;
            cout << " -> Colisao! ";
            index = (index + 1) % TABLE_SIZE;
            cout << "Tentando posicao " << index;

            if (index == originalIndex) {
                cout << " -> Tabela cheia!" << endl;
                return;
            }
        }

        table[index] = key;
        occupied[index] = true;
        cout << " -> Inserido na posicao " << index << endl;
    }

    void display() {
        cout << "\n=== ENDERECAMENTO ABERTO (Linear Probing) ===" << endl;
        cout << "Funcao: h(k) = k mod " << TABLE_SIZE << endl;
        cout << "Rehash: h'(k,i) = (h(k) + i) mod " << TABLE_SIZE << endl;
        cout << string(30, '-') << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "]: ";
            if (!occupied[i]) {
                cout << "(vazio)";
            } else {
                cout << table[i];
            }
            cout << endl;
        }
    }
};

int main() {
    int keys[] = {4, 5, 7, 15};
    int n = sizeof(keys) / sizeof(keys[0]);

    cout << "==================================================" << endl;
    cout << "  ENCADEAMENTO vs ENDERECAMENTO ABERTO" << endl;
    cout << "==================================================" << endl;
    cout << "Tamanho da tabela (n): " << TABLE_SIZE << endl;
    cout << "Funcao hash: h(k) = k mod " << TABLE_SIZE << endl;
    cout << "Chaves: ";
    for (int i = 0; i < n; i++) {
        cout << keys[i];
        if (i < n - 1) cout << ", ";
    }
    cout << endl;
    cout << "==================================================" << endl;

    // Calculo do hash para cada chave
    cout << "\nCalculo do hash para cada chave:" << endl;
    cout << string(30, '-') << endl;
    for (int i = 0; i < n; i++) {
        cout << "h(" << keys[i] << ") = " << keys[i] << " mod " << TABLE_SIZE
             << " = " << (keys[i] % TABLE_SIZE) << endl;
    }

    // ========== ENCADEAMENTO ==========
    cout << "\n" << string(50, '=') << endl;
    cout << "METODO 1: ENCADEAMENTO" << endl;
    cout << string(50, '=') << endl;

    HashTableEncadeamento htEnc;

    cout << "\nProcesso de insercao:" << endl;
    for (int i = 0; i < n; i++) {
        int index = keys[i] % TABLE_SIZE;
        cout << "Inserindo " << keys[i] << ": h(" << keys[i] << ") = " << index << endl;
        htEnc.insert(keys[i]);
    }

    htEnc.display();

    cout << "\nObservacao: No encadeamento, colisoes sao resolvidas" << endl;
    cout << "adicionando elementos em listas ligadas na mesma posicao." << endl;
    cout << "Chaves 4 e 0 colidem na posicao 0 (h(4) = h(0) = 0 mod 4 = 0)" << endl;

    // ========== ENDERECAMENTO ABERTO ==========
    cout << "\n" << string(50, '=') << endl;
    cout << "METODO 2: ENDERECAMENTO ABERTO (Linear Probing)" << endl;
    cout << string(50, '=') << endl;

    HashTableEnderecamento htEnd;

    cout << "\nProcesso de insercao:" << endl;
    for (int i = 0; i < n; i++) {
        htEnd.insert(keys[i]);
    }

    htEnd.display();

    cout << "\nObservacao: No enderecamento aberto, quando ha colisao," << endl;
    cout << "busca-se a proxima posicao vazia (linear probing)." << endl;

    // ========== COMPARACAO ==========
    cout << "\n" << string(50, '=') << endl;
    cout << "COMPARACAO DOS METODOS" << endl;
    cout << string(50, '=') << endl;

    cout << "\n| Aspecto              | Encadeamento      | Enderecamento    |" << endl;
    cout << "|----------------------|-------------------|------------------|" << endl;
    cout << "| Memoria              | Extra (ponteiros) | Fixa (so tabela) |" << endl;
    cout << "| Fator de carga       | Pode ser > 1      | Deve ser < 1     |" << endl;
    cout << "| Cache                | Ruim (ponteiros)  | Bom (contiguos)  |" << endl;
    cout << "| Remocao              | Simples           | Complexa         |" << endl;
    cout << "| Clustering           | Nao ocorre        | Pode ocorrer     |" << endl;

    return 0;
}
