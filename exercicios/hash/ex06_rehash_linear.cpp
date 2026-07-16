/*
 * =============================================================================
 * Exercicio 6 - Rehashing Linear
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Esquematizar o rehashing linear das chaves: 11, 5, 23, 22, 38, 55, 39
 *            Funcao inicial: f(chave) = chave % P, onde P e o tamanho da tabela
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

class HashTableRehashLinear {
private:
    vector<int> table;
    vector<bool> occupied;
    int tableSize;

public:
    HashTableRehashLinear(int size) : tableSize(size) {
        table.resize(tableSize, -1);
        occupied.resize(tableSize, false);
    }

    int hashFunction(int key) {
        return key % tableSize;
    }

    // Funcao de rehash linear: h'(k,i) = (h(k) + i) mod P
    int rehash(int key, int i) {
        return (hashFunction(key) + i) % tableSize;
    }

    void insert(int key) {
        int index = hashFunction(key);
        int tentativa = 0;

        cout << "\n--- Inserindo chave " << key << " ---" << endl;
        cout << "f(" << key << ") = " << key << " mod " << tableSize << " = " << index << endl;

        while (occupied[(index + tentativa) % tableSize]) {
            cout << "  Posicao " << (index + tentativa) % tableSize << " ocupada! ";
            cout << "(contem " << table[(index + tentativa) % tableSize] << ")" << endl;
            tentativa++;
            cout << "  Rehash: (" << index << " + " << tentativa << ") mod "
                 << tableSize << " = " << (index + tentativa) % tableSize << endl;
        }

        int finalIndex = (index + tentativa) % tableSize;
        table[finalIndex] = key;
        occupied[finalIndex] = true;

        if (tentativa == 0) {
            cout << "  Posicao " << finalIndex << " livre -> Inserido diretamente" << endl;
        } else {
            cout << "  Posicao " << finalIndex << " livre -> Inserido apos "
                 << tentativa << " colisao(oes)" << endl;
        }
    }

    void display() {
        cout << "\n" << string(40, '=') << endl;
        cout << "ESTADO ATUAL DA TABELA" << endl;
        cout << string(40, '=') << endl;

        for (int i = 0; i < tableSize; i++) {
            cout << "[" << setw(2) << i << "]: ";
            if (!occupied[i]) {
                cout << "(vazio)";
            } else {
                cout << table[i];
            }
            cout << endl;
        }
        cout << string(40, '-') << endl;
    }

    void displayVisual() {
        cout << "\nVisualizacao grafica:" << endl;
        cout << "+";
        for (int i = 0; i < tableSize; i++) cout << "------+";
        cout << endl << "|";
        for (int i = 0; i < tableSize; i++) {
            if (occupied[i])
                cout << setw(5) << table[i] << " |";
            else
                cout << "      |";
        }
        cout << endl << "+";
        for (int i = 0; i < tableSize; i++) cout << "------+";
        cout << endl << " ";
        for (int i = 0; i < tableSize; i++) {
            cout << setw(4) << i << "   ";
        }
        cout << endl;
    }
};

int main() {
    // Definindo tamanho da tabela como 7 (numero primo para boa distribuicao)
    int P = 7;

    int keys[] = {11, 5, 23, 22, 38, 55, 39};
    int n = sizeof(keys) / sizeof(keys[0]);

    cout << "==================================================" << endl;
    cout << "  REHASHING LINEAR" << endl;
    cout << "==================================================" << endl;
    cout << "Tamanho da tabela (P): " << P << endl;
    cout << "Funcao hash inicial: f(chave) = chave mod " << P << endl;
    cout << "Funcao rehash: h'(k,i) = (f(k) + i) mod " << P << endl;
    cout << "==================================================" << endl;

    cout << "\nChaves a inserir: ";
    for (int i = 0; i < n; i++) {
        cout << keys[i];
        if (i < n - 1) cout << ", ";
    }
    cout << endl;

    // Calcular hash inicial para todas as chaves
    cout << "\n--- Hash inicial para cada chave ---" << endl;
    for (int i = 0; i < n; i++) {
        cout << "f(" << keys[i] << ") = " << keys[i] << " mod " << P
             << " = " << (keys[i] % P) << endl;
    }

    HashTableRehashLinear ht(P);

    cout << "\n" << string(50, '=') << endl;
    cout << "PROCESSO DE INSERCAO" << endl;
    cout << string(50, '=') << endl;

    for (int i = 0; i < n; i++) {
        ht.insert(keys[i]);
        ht.displayVisual();
    }

    cout << "\n" << string(50, '=') << endl;
    cout << "TABELA FINAL" << endl;
    cout << string(50, '=') << endl;
    ht.display();
    ht.displayVisual();

    // Analise de clustering
    cout << "\n" << string(50, '=') << endl;
    cout << "ANALISE DE CLUSTERING" << endl;
    cout << string(50, '=') << endl;
    cout << "Clustering primario ocorre quando elementos com" << endl;
    cout << "hash inicial diferente competem pelas mesmas posicoes." << endl;
    cout << "\nNeste exemplo:" << endl;
    cout << "- 11, 22 e 55 tem hash 4, causando cluster" << endl;
    cout << "- 5 tem hash 5" << endl;
    cout << "- 23 e 39 tem hash 2 e 4" << endl;
    cout << "- 38 tem hash 3" << endl;

    return 0;
}
