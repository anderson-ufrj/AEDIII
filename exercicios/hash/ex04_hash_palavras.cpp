/*
 * =============================================================================
 * Exercicio 4 - Tabela Hash para Palavras
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Monta uma tabela hash para armazenar palavras do usuario.
 *            Cada palavra e transformada em numero inteiro pelo somatorio
 *            do codigo ASCII de seus caracteres.
 *            Funcao hash: hash(palavra) = soma_ASCII % m
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

const int TABLE_SIZE = 13;  // Numero primo para melhor distribuicao

class HashTablePalavras {
private:
    vector<list<string>> table;

public:
    HashTablePalavras() {
        table.resize(TABLE_SIZE);
    }

    // Calcula a soma dos codigos ASCII
    int calcularSomaASCII(const string& palavra) {
        int soma = 0;
        for (char c : palavra) {
            soma += (int)c;
        }
        return soma;
    }

    // Funcao hash
    int hashFunction(const string& palavra) {
        int somaASCII = calcularSomaASCII(palavra);
        return somaASCII % TABLE_SIZE;
    }

    void insert(const string& palavra) {
        int somaASCII = calcularSomaASCII(palavra);
        int index = somaASCII % TABLE_SIZE;

        // Verifica se ja existe
        for (const string& p : table[index]) {
            if (p == palavra) {
                cout << "Palavra '" << palavra << "' ja existe na tabela!" << endl;
                return;
            }
        }

        table[index].push_back(palavra);
        cout << "Palavra: '" << palavra << "'" << endl;
        cout << "  Soma ASCII: " << somaASCII << endl;
        cout << "  Hash: " << somaASCII << " mod " << TABLE_SIZE << " = " << index << endl;
        cout << "  Inserida na posicao " << index << endl << endl;
    }

    bool search(const string& palavra) {
        int index = hashFunction(palavra);
        for (const string& p : table[index]) {
            if (p == palavra) {
                return true;
            }
        }
        return false;
    }

    void remove(const string& palavra) {
        int index = hashFunction(palavra);
        table[index].remove(palavra);
    }

    void display() {
        cout << "\n" << string(50, '=') << endl;
        cout << "TABELA HASH DE PALAVRAS" << endl;
        cout << "Tamanho: " << TABLE_SIZE << endl;
        cout << string(50, '=') << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << setw(2) << i << "]: ";
            if (table[i].empty()) {
                cout << "(vazio)";
            } else {
                bool first = true;
                for (const string& palavra : table[i]) {
                    if (!first) cout << " -> ";
                    cout << "\"" << palavra << "\"";
                    first = false;
                }
            }
            cout << endl;
        }
        cout << string(50, '=') << endl;
    }

    void mostrarDetalheASCII(const string& palavra) {
        cout << "\nDetalhes ASCII para '" << palavra << "':" << endl;
        int soma = 0;
        for (size_t i = 0; i < palavra.length(); i++) {
            char c = palavra[i];
            cout << "  '" << c << "' = " << (int)c;
            if (i < palavra.length() - 1) cout << " +";
            cout << endl;
            soma += (int)c;
        }
        cout << "  Soma total: " << soma << endl;
        cout << "  Hash: " << soma << " mod " << TABLE_SIZE << " = " << (soma % TABLE_SIZE) << endl;
    }
};

int main() {
    HashTablePalavras ht;
    string palavra;
    int opcao;

    cout << "==================================================" << endl;
    cout << "  TABELA HASH PARA PALAVRAS" << endl;
    cout << "==================================================" << endl;
    cout << "Funcao hash: soma_ASCII(palavra) mod " << TABLE_SIZE << endl;
    cout << "==================================================" << endl;

    // Demonstracao com palavras pre-definidas
    cout << "\n--- Demonstracao com palavras exemplo ---\n" << endl;

    vector<string> exemplos = {"algoritmo", "hash", "tabela", "colisao", "chave", "busca"};

    for (const string& p : exemplos) {
        ht.insert(p);
    }

    ht.display();

    // Mostrar detalhes de uma palavra
    ht.mostrarDetalheASCII("hash");

    // Menu interativo
    cout << "\n--- Modo Interativo ---\n" << endl;

    while (true) {
        cout << "\nOpcoes:" << endl;
        cout << "1 - Inserir palavra" << endl;
        cout << "2 - Buscar palavra" << endl;
        cout << "3 - Remover palavra" << endl;
        cout << "4 - Exibir tabela" << endl;
        cout << "5 - Ver detalhes ASCII de uma palavra" << endl;
        cout << "0 - Sair" << endl;
        cout << "Escolha: ";
        cin >> opcao;

        if (opcao == 0) break;

        switch (opcao) {
            case 1:
                cout << "Digite a palavra para inserir: ";
                cin >> palavra;
                ht.insert(palavra);
                break;

            case 2:
                cout << "Digite a palavra para buscar: ";
                cin >> palavra;
                if (ht.search(palavra)) {
                    cout << "Palavra '" << palavra << "' encontrada!" << endl;
                } else {
                    cout << "Palavra '" << palavra << "' NAO encontrada." << endl;
                }
                break;

            case 3:
                cout << "Digite a palavra para remover: ";
                cin >> palavra;
                ht.remove(palavra);
                cout << "Palavra removida (se existia)." << endl;
                break;

            case 4:
                ht.display();
                break;

            case 5:
                cout << "Digite a palavra: ";
                cin >> palavra;
                ht.mostrarDetalheASCII(palavra);
                break;

            default:
                cout << "Opcao invalida!" << endl;
        }
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
