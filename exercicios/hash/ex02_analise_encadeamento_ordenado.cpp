/*
 * =============================================================================
 * Exercicio 2 - Analise de Encadeamento Ordenado
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Analisa se manter as listas ordenadas no tratamento de colisoes
 *            por encadeamento afeta o tempo de insercao e pesquisa.
 *            Implementa ambas as versoes para comparacao.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

const int TABLE_SIZE = 9;

// Hash Table com lista NAO ordenada
class HashTableNaoOrdenada {
private:
    vector<list<int>> table;
    int comparacoes_insercao = 0;
    int comparacoes_busca = 0;

public:
    HashTableNaoOrdenada() {
        table.resize(TABLE_SIZE);
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insert(int key) {
        int index = hashFunction(key);
        // Insercao simples no final - O(1)
        table[index].push_back(key);
        comparacoes_insercao++; // Apenas uma operacao
    }

    bool search(int key) {
        int index = hashFunction(key);
        for (int element : table[index]) {
            comparacoes_busca++;
            if (element == key) {
                return true;
            }
        }
        return false;
    }

    int getComparacoesInsercao() { return comparacoes_insercao; }
    int getComparacoesBusca() { return comparacoes_busca; }
    void resetComparacoes() { comparacoes_insercao = 0; comparacoes_busca = 0; }

    void display() {
        cout << "\n=== Hash Table NAO Ordenada ===" << endl;
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "]: ";
            for (int element : table[i]) {
                cout << element << " -> ";
            }
            cout << "NULL" << endl;
        }
    }
};

// Hash Table com lista ORDENADA
class HashTableOrdenada {
private:
    vector<list<int>> table;
    int comparacoes_insercao = 0;
    int comparacoes_busca = 0;

public:
    HashTableOrdenada() {
        table.resize(TABLE_SIZE);
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insert(int key) {
        int index = hashFunction(key);
        // Insercao ordenada - O(n) no pior caso
        auto it = table[index].begin();
        while (it != table[index].end() && *it < key) {
            comparacoes_insercao++;
            ++it;
        }
        comparacoes_insercao++; // Comparacao final
        table[index].insert(it, key);
    }

    bool search(int key) {
        int index = hashFunction(key);
        for (int element : table[index]) {
            comparacoes_busca++;
            if (element == key) {
                return true;
            }
            // Otimizacao: se elemento > key, nao precisa continuar
            if (element > key) {
                return false;
            }
        }
        return false;
    }

    int getComparacoesInsercao() { return comparacoes_insercao; }
    int getComparacoesBusca() { return comparacoes_busca; }
    void resetComparacoes() { comparacoes_insercao = 0; comparacoes_busca = 0; }

    void display() {
        cout << "\n=== Hash Table ORDENADA ===" << endl;
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "]: ";
            for (int element : table[i]) {
                cout << element << " -> ";
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    HashTableNaoOrdenada htNaoOrd;
    HashTableOrdenada htOrd;

    int keys[] = {5, 28, 19, 15, 20, 33, 12, 17, 10};
    int n = sizeof(keys) / sizeof(keys[0]);

    cout << "==================================================" << endl;
    cout << "  ANALISE: ENCADEAMENTO ORDENADO vs NAO ORDENADO" << endl;
    cout << "==================================================" << endl;

    cout << "\n## RESPOSTA DA QUESTAO ##\n" << endl;

    cout << "1. TEMPO DE INSERCAO:" << endl;
    cout << "   - Lista NAO ordenada: O(1) - sempre insere no final" << endl;
    cout << "   - Lista ORDENADA: O(n) no pior caso - precisa percorrer" << endl;
    cout << "     para encontrar a posicao correta" << endl;
    cout << "   CONCLUSAO: Sim, a insercao e MAIS LENTA com lista ordenada\n" << endl;

    cout << "2. TEMPO DE PESQUISA:" << endl;
    cout << "   - Lista NAO ordenada: O(n) - sempre percorre ate encontrar" << endl;
    cout << "   - Lista ORDENADA: O(n) no pior caso, mas pode parar antes" << endl;
    cout << "     se encontrar um elemento maior que a chave buscada" << endl;
    cout << "   CONCLUSAO: A busca pode ser mais RAPIDA com lista ordenada" << endl;
    cout << "              em buscas sem sucesso (elemento nao existe)\n" << endl;

    cout << "==================================================" << endl;
    cout << "DEMONSTRACAO PRATICA" << endl;
    cout << "==================================================" << endl;

    // Insercao
    cout << "\nInserindo chaves: ";
    for (int i = 0; i < n; i++) cout << keys[i] << " ";
    cout << endl;

    for (int i = 0; i < n; i++) {
        htNaoOrd.insert(keys[i]);
        htOrd.insert(keys[i]);
    }

    htNaoOrd.display();
    htOrd.display();

    cout << "\n--- Comparacoes durante INSERCAO ---" << endl;
    cout << "Nao Ordenada: " << htNaoOrd.getComparacoesInsercao() << " operacoes" << endl;
    cout << "Ordenada: " << htOrd.getComparacoesInsercao() << " comparacoes" << endl;

    // Busca - elemento existente
    htNaoOrd.resetComparacoes();
    htOrd.resetComparacoes();

    cout << "\n--- Busca por elemento EXISTENTE (33) ---" << endl;
    htNaoOrd.search(33);
    htOrd.search(33);
    cout << "Nao Ordenada: " << htNaoOrd.getComparacoesBusca() << " comparacoes" << endl;
    cout << "Ordenada: " << htOrd.getComparacoesBusca() << " comparacoes" << endl;

    // Busca - elemento NAO existente
    htNaoOrd.resetComparacoes();
    htOrd.resetComparacoes();

    cout << "\n--- Busca por elemento NAO existente (7) ---" << endl;
    cout << "h(7) = 7 mod 9 = 7 -> Posicao 7 contem: 28" << endl;
    htNaoOrd.search(7);
    htOrd.search(7);
    cout << "Nao Ordenada: " << htNaoOrd.getComparacoesBusca() << " comparacoes (percorre toda lista)" << endl;
    cout << "Ordenada: " << htOrd.getComparacoesBusca() << " comparacoes (para ao encontrar 28 > 7)" << endl;

    return 0;
}
