/*
 * =============================================================================
 * Exercicio 7 - Tabela Hash com Letras do Alfabeto
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Utiliza Tabela Hash com M=16 entradas, resolucao de colisoes
 *            por rehash linear. Funcao hash: h(chave) = 11*K % M
 *            onde K e a posicao da letra no alfabeto.
 *            Inserir na ordem: E A S Y Q U T I O N
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

class HashTableLetras {
private:
    vector<char> table;
    vector<bool> occupied;
    int M;  // Tamanho da tabela

public:
    HashTableLetras(int size) : M(size) {
        table.resize(M, ' ');
        occupied.resize(M, false);
    }

    // Retorna a posicao da letra no alfabeto (A=1, B=2, ..., Z=26)
    int getPosicaoAlfabeto(char letra) {
        return toupper(letra) - 'A' + 1;
    }

    // Funcao hash: h(chave) = 11 * K % M
    int hashFunction(char letra) {
        int K = getPosicaoAlfabeto(letra);
        return (11 * K) % M;
    }

    void insert(char letra) {
        int K = getPosicaoAlfabeto(letra);
        int hash = hashFunction(letra);
        int index = hash;
        int tentativa = 0;

        cout << "\n--- Inserindo '" << letra << "' ---" << endl;
        cout << "  K (posicao no alfabeto) = " << K << endl;
        cout << "  h('" << letra << "') = 11 * " << K << " mod " << M
             << " = " << (11 * K) << " mod " << M << " = " << hash << endl;

        // Rehash linear
        while (occupied[index]) {
            cout << "  Posicao " << index << " ocupada por '" << table[index] << "'!" << endl;
            tentativa++;
            index = (hash + tentativa) % M;
            cout << "  Rehash: (" << hash << " + " << tentativa << ") mod " << M
                 << " = " << index << endl;
        }

        table[index] = letra;
        occupied[index] = true;

        if (tentativa == 0) {
            cout << "  Inserido na posicao " << index << endl;
        } else {
            cout << "  Inserido na posicao " << index << " apos " << tentativa
                 << " colisao(oes)" << endl;
        }
    }

    void display() {
        cout << "\n" << string(50, '=') << endl;
        cout << "TABELA HASH (M = " << M << ")" << endl;
        cout << string(50, '=') << endl;

        // Cabecalho
        cout << "Indice: ";
        for (int i = 0; i < M; i++) {
            cout << setw(3) << i << " ";
        }
        cout << endl;

        // Valores
        cout << "Valor:  ";
        for (int i = 0; i < M; i++) {
            if (occupied[i]) {
                cout << setw(3) << table[i] << " ";
            } else {
                cout << "  - ";
            }
        }
        cout << endl;
        cout << string(50, '-') << endl;
    }

    void displayVertical() {
        cout << "\n--- Tabela (formato vertical) ---" << endl;
        for (int i = 0; i < M; i++) {
            cout << "[" << setw(2) << i << "]: ";
            if (occupied[i]) {
                cout << "'" << table[i] << "'";
            } else {
                cout << "(vazio)";
            }
            cout << endl;
        }
    }
};

int main() {
    int M = 16;  // Tamanho da tabela

    // Chaves a inserir
    string chaves = "EASYQUTION";

    cout << "==================================================" << endl;
    cout << "  TABELA HASH COM LETRAS DO ALFABETO" << endl;
    cout << "==================================================" << endl;
    cout << "Tamanho da tabela (M): " << M << endl;
    cout << "Funcao hash: h(chave) = 11 * K mod " << M << endl;
    cout << "  onde K = posicao da letra no alfabeto (A=1, B=2, ...)" << endl;
    cout << "Tratamento de colisao: Rehash Linear" << endl;
    cout << "==================================================" << endl;

    cout << "\nChaves a inserir (na ordem): ";
    for (char c : chaves) {
        cout << c << " ";
    }
    cout << endl;

    // Mostrar calculo do hash para cada letra
    cout << "\n--- Calculo inicial do hash para cada letra ---" << endl;
    cout << "| Letra | K | 11*K | h(letra) = 11*K mod " << M << " |" << endl;
    cout << "|-------|---|------|" << string(22, '-') << "|" << endl;

    for (char c : chaves) {
        int K = toupper(c) - 'A' + 1;
        int hash = (11 * K) % M;
        cout << "|   " << c << "   | " << setw(2) << K << "|  " << setw(3) << (11 * K)
             << " |          " << setw(2) << hash << "          |" << endl;
    }

    HashTableLetras ht(M);

    cout << "\n" << string(50, '=') << endl;
    cout << "PROCESSO DE INSERCAO" << endl;
    cout << string(50, '=') << endl;

    for (char c : chaves) {
        ht.insert(c);
    }

    cout << "\n" << string(50, '=') << endl;
    cout << "TABELA FINAL" << endl;
    cout << string(50, '=') << endl;

    ht.display();
    ht.displayVertical();

    // Analise das colisoes
    cout << "\n" << string(50, '=') << endl;
    cout << "ANALISE DAS COLISOES" << endl;
    cout << string(50, '=') << endl;

    cout << "Colisoes ocorreram quando duas letras tiveram" << endl;
    cout << "o mesmo valor de hash e a posicao ja estava ocupada." << endl;
    cout << "\nExemplos de colisoes neste problema:" << endl;
    cout << "- E (h=7) e U (h=7) colidem" << endl;
    cout << "- A (h=11) e Q (h=11) colidem" << endl;
    cout << "- S (h=3) e I (h=3) colidem" << endl;

    return 0;
}
