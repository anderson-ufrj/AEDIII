/*
 * =============================================================================
 * Exercicio 1 - Operacoes com Conjuntos (Set)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Implementa um algoritmo com dois conjuntos A e B, e realiza:
 *            1) Conjunto C = uniao de A e B
 *            2) Conjunto D = interseccao de A e B
 *            3) Conjunto E = subtracao A - B
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// Funcao para ler elementos de um conjunto
void lerConjunto(set<int>& s, const string& nome) {
    int n, elemento;
    cout << "Quantos elementos deseja inserir no conjunto " << nome << "? ";
    cin >> n;

    cout << "Digite os " << n << " elementos do conjunto " << nome << ": ";
    for (int i = 0; i < n; i++) {
        cin >> elemento;
        s.insert(elemento);
    }
}

// Funcao para imprimir um conjunto
void imprimirConjunto(const set<int>& s, const string& nome) {
    cout << nome << " = { ";
    for (set<int>::iterator it = s.begin(); it != s.end(); ++it) {
        if (it != s.begin()) cout << ", ";
        cout << *it;
    }
    cout << " }" << endl;
}

// Funcao para uniao de conjuntos
set<int> uniao(const set<int>& A, const set<int>& B) {
    set<int> C;

    // Adiciona todos os elementos de A
    for (int elemento : A) {
        C.insert(elemento);
    }

    // Adiciona todos os elementos de B (duplicados sao ignorados pelo set)
    for (int elemento : B) {
        C.insert(elemento);
    }

    return C;
}

// Funcao para interseccao de conjuntos
set<int> interseccao(const set<int>& A, const set<int>& B) {
    set<int> D;

    // Elementos que estao em A E em B
    for (int elemento : A) {
        if (B.count(elemento) > 0) {
            D.insert(elemento);
        }
    }

    return D;
}

// Funcao para diferenca de conjuntos (A - B)
set<int> diferenca(const set<int>& A, const set<int>& B) {
    set<int> E;

    // Elementos que estao em A mas NAO em B
    for (int elemento : A) {
        if (B.count(elemento) == 0) {
            E.insert(elemento);
        }
    }

    return E;
}

int main() {
    set<int> A, B, C, D, E;

    cout << "==================================================" << endl;
    cout << "  OPERACOES COM CONJUNTOS (SET)" << endl;
    cout << "==================================================" << endl;

    // Modo demonstracao com valores pre-definidos
    cout << "\n--- Modo Demonstracao ---" << endl;
    cout << "Usando conjuntos de exemplo:" << endl;

    // Valores de exemplo
    int aVals[] = {1, 2, 3, 4, 5};
    int bVals[] = {3, 4, 5, 6, 7};

    for (int v : aVals) A.insert(v);
    for (int v : bVals) B.insert(v);

    cout << endl;
    imprimirConjunto(A, "A");
    imprimirConjunto(B, "B");

    // Operacao 1: Uniao (A U B)
    cout << "\n" << string(50, '-') << endl;
    cout << "OPERACAO 1: UNIAO (C = A U B)" << endl;
    cout << string(50, '-') << endl;
    cout << "Definicao: Conjunto de todos os elementos que" << endl;
    cout << "           pertencem a A OU a B (ou ambos)" << endl;

    C = uniao(A, B);
    imprimirConjunto(C, "C = A U B");

    // Operacao 2: Interseccao (A ∩ B)
    cout << "\n" << string(50, '-') << endl;
    cout << "OPERACAO 2: INTERSECCAO (D = A ∩ B)" << endl;
    cout << string(50, '-') << endl;
    cout << "Definicao: Conjunto de elementos que pertencem" << endl;
    cout << "           a A E a B (simultaneamente)" << endl;

    D = interseccao(A, B);
    imprimirConjunto(D, "D = A ∩ B");

    // Operacao 3: Diferenca (A - B)
    cout << "\n" << string(50, '-') << endl;
    cout << "OPERACAO 3: DIFERENCA (E = A - B)" << endl;
    cout << string(50, '-') << endl;
    cout << "Definicao: Conjunto de elementos que pertencem" << endl;
    cout << "           a A mas NAO pertencem a B" << endl;

    E = diferenca(A, B);
    imprimirConjunto(E, "E = A - B");

    // Usando algoritmos da STL (alternativa)
    cout << "\n" << string(50, '=') << endl;
    cout << "USANDO ALGORITMOS DA STL" << endl;
    cout << string(50, '=') << endl;

    set<int> C_stl, D_stl, E_stl;

    // Uniao com set_union
    set_union(A.begin(), A.end(), B.begin(), B.end(),
              inserter(C_stl, C_stl.begin()));
    imprimirConjunto(C_stl, "C (STL) = A U B");

    // Interseccao com set_intersection
    set_intersection(A.begin(), A.end(), B.begin(), B.end(),
                     inserter(D_stl, D_stl.begin()));
    imprimirConjunto(D_stl, "D (STL) = A ∩ B");

    // Diferenca com set_difference
    set_difference(A.begin(), A.end(), B.begin(), B.end(),
                   inserter(E_stl, E_stl.begin()));
    imprimirConjunto(E_stl, "E (STL) = A - B");

    // Modo interativo
    cout << "\n" << string(50, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(50, '=') << endl;
    cout << "Deseja inserir seus proprios conjuntos? (s/n): ";

    char opcao;
    cin >> opcao;

    if (opcao == 's' || opcao == 'S') {
        A.clear();
        B.clear();

        lerConjunto(A, "A");
        lerConjunto(B, "B");

        cout << endl;
        imprimirConjunto(A, "A");
        imprimirConjunto(B, "B");

        C = uniao(A, B);
        D = interseccao(A, B);
        E = diferenca(A, B);

        cout << "\nResultados:" << endl;
        imprimirConjunto(C, "C = A U B");
        imprimirConjunto(D, "D = A ∩ B");
        imprimirConjunto(E, "E = A - B");
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
