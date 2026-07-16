/*
 * =============================================================================
 * Exercicio 8 - Ordenacao das Renas do Papai Noel (Pair)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Ordena as renas do trenó do Papai Noel para viagem.
 *            Criterios de ordenacao:
 *            1) Peso (decrescente)
 *            2) Idade (crescente) - em caso de empate em peso
 *            3) Altura (crescente) - em caso de empate em idade
 *            4) Nome (alfabetica) - em caso de empate em altura
 *            Exibe apenas as N primeiras renas que serao usadas.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct Rena {
    string nome;
    int peso;
    int idade;
    double altura;
};

// Funcao de comparacao
bool compararRenas(const Rena& a, const Rena& b) {
    // Primeiro: peso decrescente
    if (a.peso != b.peso) {
        return a.peso > b.peso;
    }
    // Segundo: idade crescente
    if (a.idade != b.idade) {
        return a.idade < b.idade;
    }
    // Terceiro: altura crescente
    if (abs(a.altura - b.altura) > 0.001) {
        return a.altura < b.altura;
    }
    // Quarto: nome alfabetico
    return a.nome < b.nome;
}

// Versao usando pair aninhado
// pair< pair< pair<-peso, idade>, altura>, nome>
typedef pair< pair< pair<int, int>, double>, string> RenaPair;

RenaPair criarRenaPair(const Rena& r) {
    return make_pair(
        make_pair(
            make_pair(-r.peso, r.idade),  // -peso para ordem decrescente
            r.altura
        ),
        r.nome
    );
}

int main() {
    vector<Rena> renas;
    int totalRenas, renasUsadas;

    cout << "==================================================" << endl;
    cout << "  ORDENACAO DAS RENAS DO PAPAI NOEL" << endl;
    cout << "==================================================" << endl;
    cout << "Criterios de ordenacao:" << endl;
    cout << "  1. Peso (decrescente)" << endl;
    cout << "  2. Idade (crescente) - desempate" << endl;
    cout << "  3. Altura (crescente) - desempate" << endl;
    cout << "  4. Nome (alfabetico) - desempate" << endl;
    cout << "==================================================" << endl;

    // Usando dados do exemplo do enunciado
    cout << "\n--- Usando dados de exemplo ---" << endl;

    renas.push_back({"Rudolph", 50, 100, 1.12});
    renas.push_back({"Dasher", 10, 121, 1.98});
    renas.push_back({"Dancer", 10, 131, 1.14});
    renas.push_back({"Prancer", 7, 142, 1.36});
    renas.push_back({"Vixen", 50, 110, 1.42});
    renas.push_back({"Comet", 50, 121, 1.21});
    renas.push_back({"Cupid", 50, 107, 1.45});
    renas.push_back({"Donner", 30, 106, 1.23});
    renas.push_back({"Blitzen", 50, 180, 1.84});

    totalRenas = 9;
    renasUsadas = 5;

    // Exibir dados originais
    cout << "\nDADOS DAS RENAS:" << endl;
    cout << string(55, '-') << endl;
    cout << left << setw(12) << "Nome" << right
         << setw(8) << "Peso" << setw(8) << "Idade"
         << setw(10) << "Altura" << endl;
    cout << string(55, '-') << endl;

    for (const Rena& r : renas) {
        cout << left << setw(12) << r.nome << right
             << setw(8) << r.peso << setw(8) << r.idade
             << setw(10) << fixed << setprecision(2) << r.altura << endl;
    }

    // Ordenar
    sort(renas.begin(), renas.end(), compararRenas);

    // Exibir resultado (apenas as renas usadas)
    cout << "\n" << string(55, '=') << endl;
    cout << "CENARIO {1}" << endl;
    cout << "Renas selecionadas para o treno (" << renasUsadas << " de " << totalRenas << "):" << endl;
    cout << string(55, '=') << endl;

    for (int i = 0; i < min(renasUsadas, (int)renas.size()); i++) {
        cout << (i + 1) << " - " << renas[i].nome << endl;
    }

    // Exibir ordenacao completa com detalhes
    cout << "\n" << string(55, '=') << endl;
    cout << "ORDENACAO COMPLETA COM DETALHES:" << endl;
    cout << string(55, '=') << endl;
    cout << left << setw(5) << "Pos" << setw(12) << "Nome" << right
         << setw(8) << "Peso" << setw(8) << "Idade"
         << setw(10) << "Altura" << endl;
    cout << string(55, '-') << endl;

    for (size_t i = 0; i < renas.size(); i++) {
        const Rena& r = renas[i];
        cout << left << setw(5) << (i + 1) << setw(12) << r.nome << right
             << setw(8) << r.peso << setw(8) << r.idade
             << setw(10) << fixed << setprecision(2) << r.altura;

        if ((int)i < renasUsadas) {
            cout << " <-- Selecionada";
        }
        cout << endl;
    }
    cout << string(55, '=') << endl;

    // Explicacao da ordenacao
    cout << "\nEXPLICACAO DA ORDENACAO:" << endl;
    cout << string(55, '-') << endl;
    cout << "1. Rudolph, Vixen, Comet, Cupid, Blitzen: peso 50 (maior)" << endl;
    cout << "   - Desempate por idade:" << endl;
    cout << "     - Rudolph: 100 (menor idade)" << endl;
    cout << "     - Cupid: 107" << endl;
    cout << "     - Vixen: 110" << endl;
    cout << "     - Comet: 121" << endl;
    cout << "     - Blitzen: 180 (maior idade)" << endl;
    cout << "2. Donner: peso 30" << endl;
    cout << "3. Dasher, Dancer: peso 10" << endl;
    cout << "4. Prancer: peso 7 (menor)" << endl;

    // Modo interativo
    cout << "\n" << string(55, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(55, '=') << endl;
    cout << "Deseja inserir seus proprios dados? (s/n): ";

    char opcao;
    cin >> opcao;

    if (opcao == 's' || opcao == 'S') {
        renas.clear();

        cout << "Total de renas: ";
        cin >> totalRenas;
        cout << "Renas a utilizar: ";
        cin >> renasUsadas;
        cin.ignore();

        for (int i = 0; i < totalRenas; i++) {
            Rena r;
            cout << "\nRena " << (i + 1) << ":" << endl;
            cout << "  Nome: ";
            getline(cin, r.nome);
            cout << "  Peso: ";
            cin >> r.peso;
            cout << "  Idade: ";
            cin >> r.idade;
            cout << "  Altura: ";
            cin >> r.altura;
            cin.ignore();

            renas.push_back(r);
        }

        sort(renas.begin(), renas.end(), compararRenas);

        cout << "\nCENARIO {1}" << endl;
        for (int i = 0; i < min(renasUsadas, (int)renas.size()); i++) {
            cout << (i + 1) << " - " << renas[i].nome << endl;
        }
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
