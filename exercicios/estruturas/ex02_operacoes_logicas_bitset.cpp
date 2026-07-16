/*
 * =============================================================================
 * Exercicio 2 - Operacoes Logicas com Bitset
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Resolve as operacoes logicas:
 *            12 & 10 (AND)
 *            12 | 10 (OR)
 *            12 ^ 10 (XOR)
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// Funcao para converter inteiro para string binaria
string toBinary(int n, int bits = 8) {
    string result = "";
    for (int i = bits - 1; i >= 0; i--) {
        result += ((n >> i) & 1) ? '1' : '0';
    }
    return result;
}

// Funcao para exibir operacao bit a bit detalhada
void mostrarOperacao(int a, int b, char op, int resultado) {
    cout << "\n" << string(40, '-') << endl;

    string opName;
    switch (op) {
        case '&': opName = "AND"; break;
        case '|': opName = "OR"; break;
        case '^': opName = "XOR"; break;
    }

    cout << "Operacao: " << a << " " << op << " " << b << " (" << opName << ")" << endl;
    cout << string(40, '-') << endl;

    cout << "  " << setw(3) << a << " em binario: " << toBinary(a, 4) << endl;
    cout << "  " << setw(3) << b << " em binario: " << toBinary(b, 4) << endl;
    cout << "  " << string(20, '-') << endl;

    // Mostrar operacao bit a bit
    string binA = toBinary(a, 4);
    string binB = toBinary(b, 4);
    string binR = toBinary(resultado, 4);

    cout << "  Operacao bit a bit:" << endl;
    for (int i = 0; i < 4; i++) {
        char bitA = binA[i];
        char bitB = binB[i];
        char bitR = binR[i];

        cout << "    " << bitA << " " << op << " " << bitB << " = " << bitR << endl;
    }

    cout << "  " << string(20, '-') << endl;
    cout << "  Resultado binario: " << binR << endl;
    cout << "  Resultado decimal: " << resultado << endl;
}

int main() {
    int a = 12;
    int b = 10;

    cout << "==================================================" << endl;
    cout << "  OPERACOES LOGICAS BIT A BIT (BITWISE)" << endl;
    cout << "==================================================" << endl;
    cout << "Valores: a = " << a << ", b = " << b << endl;
    cout << "==================================================" << endl;

    // Representacao binaria dos numeros
    cout << "\nREPRESENTACAO BINARIA:" << endl;
    cout << "  " << a << " = " << toBinary(a, 4) << " (1100 em binario)" << endl;
    cout << "  " << b << " = " << toBinary(b, 4) << " (1010 em binario)" << endl;

    // Tabela verdade das operacoes
    cout << "\n" << string(50, '=') << endl;
    cout << "TABELA VERDADE" << endl;
    cout << string(50, '=') << endl;
    cout << "| A | B | A & B | A | B | A ^ B |" << endl;
    cout << "|---|---|-------|-------|-------|" << endl;
    cout << "| 0 | 0 |   0   |   0   |   0   |" << endl;
    cout << "| 0 | 1 |   0   |   1   |   1   |" << endl;
    cout << "| 1 | 0 |   0   |   1   |   1   |" << endl;
    cout << "| 1 | 1 |   1   |   1   |   0   |" << endl;

    // Operacao AND
    int andResult = a & b;
    mostrarOperacao(a, b, '&', andResult);

    // Operacao OR
    int orResult = a | b;
    mostrarOperacao(a, b, '|', orResult);

    // Operacao XOR
    int xorResult = a ^ b;
    mostrarOperacao(a, b, '^', xorResult);

    // Resumo
    cout << "\n" << string(50, '=') << endl;
    cout << "RESUMO DOS RESULTADOS" << endl;
    cout << string(50, '=') << endl;
    cout << "12 & 10 (AND) = " << andResult << endl;
    cout << "12 | 10 (OR)  = " << orResult << endl;
    cout << "12 ^ 10 (XOR) = " << xorResult << endl;

    // Usando bitset da STL
    cout << "\n" << string(50, '=') << endl;
    cout << "USANDO BITSET DA STL" << endl;
    cout << string(50, '=') << endl;

    bitset<4> bsA(12);
    bitset<4> bsB(10);

    cout << "bitset<4> a(" << a << ") = " << bsA << endl;
    cout << "bitset<4> b(" << b << ") = " << bsB << endl;
    cout << endl;
    cout << "a & b = " << (bsA & bsB) << " = " << (bsA & bsB).to_ulong() << endl;
    cout << "a | b = " << (bsA | bsB) << " = " << (bsA | bsB).to_ulong() << endl;
    cout << "a ^ b = " << (bsA ^ bsB) << " = " << (bsA ^ bsB).to_ulong() << endl;

    // Explicacao das operacoes
    cout << "\n" << string(50, '=') << endl;
    cout << "EXPLICACAO DAS OPERACOES" << endl;
    cout << string(50, '=') << endl;

    cout << "\nAND (&): Retorna 1 apenas quando AMBOS os bits sao 1" << endl;
    cout << "  Uso comum: Mascara de bits, verificar se bit esta setado" << endl;

    cout << "\nOR (|): Retorna 1 quando PELO MENOS UM bit e 1" << endl;
    cout << "  Uso comum: Setar bits especificos" << endl;

    cout << "\nXOR (^): Retorna 1 quando os bits sao DIFERENTES" << endl;
    cout << "  Uso comum: Toggle de bits, criptografia simples, deteccao de diferenca" << endl;

    return 0;
}
