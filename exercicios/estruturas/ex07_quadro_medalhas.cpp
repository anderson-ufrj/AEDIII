/*
 * =============================================================================
 * Exercicio 7 - Quadro de Medalhas das Olimpiadas (Pair)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Ordena o quadro de medalhas das olimpiadas.
 *            Criterios de ordenacao (nesta ordem):
 *            1) Mais medalhas de ouro
 *            2) Mais medalhas de prata (empate em ouro)
 *            3) Mais medalhas de bronze (empate em ouro e prata)
 *            4) Ordem alfabetica (empate nos tres tipos)
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct Pais {
    string nome;
    int ouro;
    int prata;
    int bronze;

    // Total de medalhas
    int total() const {
        return ouro + prata + bronze;
    }
};

// Funcao de comparacao para ordenacao
bool compararPaises(const Pais& a, const Pais& b) {
    // Primeiro criterio: ouro (decrescente)
    if (a.ouro != b.ouro) {
        return a.ouro > b.ouro;
    }
    // Segundo criterio: prata (decrescente)
    if (a.prata != b.prata) {
        return a.prata > b.prata;
    }
    // Terceiro criterio: bronze (decrescente)
    if (a.bronze != b.bronze) {
        return a.bronze > b.bronze;
    }
    // Quarto criterio: nome (alfabetica crescente)
    return a.nome < b.nome;
}

// Versao usando pair (como no material)
// pair< pair< pair<int, int>, int>, string>
// Estrutura: (((-ouro, -prata), -bronze), nome)
// Negativos para ordenacao decrescente
typedef pair< pair< pair<int, int>, int>, string> PaisPair;

PaisPair criarPaisPair(const Pais& p) {
    // Usa valores negativos para ordenar em ordem decrescente
    return make_pair(
        make_pair(
            make_pair(-p.ouro, -p.prata),
            -p.bronze
        ),
        p.nome
    );
}

int main() {
    vector<Pais> paises;
    string linha;
    int n;

    cout << "==================================================" << endl;
    cout << "  QUADRO DE MEDALHAS DAS OLIMPIADAS" << endl;
    cout << "==================================================" << endl;
    cout << "Formato de entrada: Nome Ouro Prata Bronze" << endl;
    cout << "Exemplo: Brasil 7 6 6" << endl;
    cout << "==================================================" << endl;

    // Usando dados do exemplo do enunciado
    cout << "\n--- Usando dados de exemplo ---" << endl;

    paises.push_back({"Belgica", 2, 2, 2});
    paises.push_back({"Brasil", 7, 6, 6});
    paises.push_back({"Franca", 10, 18, 14});
    paises.push_back({"Italia", 8, 12, 8});
    paises.push_back({"Australia", 8, 11, 10});
    paises.push_back({"Colombia", 3, 2, 3});
    paises.push_back({"Suica", 3, 2, 2});
    paises.push_back({"Tailandia", 2, 2, 2});

    // Exibir quadro original
    cout << "\nQUADRO ORIGINAL (desordenado):" << endl;
    cout << string(55, '-') << endl;
    cout << left << setw(15) << "Pais" << right
         << setw(8) << "Ouro" << setw(8) << "Prata"
         << setw(8) << "Bronze" << setw(8) << "Total" << endl;
    cout << string(55, '-') << endl;

    for (const Pais& p : paises) {
        cout << left << setw(15) << p.nome << right
             << setw(8) << p.ouro << setw(8) << p.prata
             << setw(8) << p.bronze << setw(8) << p.total() << endl;
    }

    // Ordenar usando funcao de comparacao
    sort(paises.begin(), paises.end(), compararPaises);

    // Exibir quadro ordenado
    cout << "\n" << string(55, '=') << endl;
    cout << "QUADRO ORDENADO:" << endl;
    cout << string(55, '=') << endl;
    cout << left << setw(5) << "Pos" << setw(15) << "Pais" << right
         << setw(8) << "Ouro" << setw(8) << "Prata"
         << setw(8) << "Bronze" << setw(8) << "Total" << endl;
    cout << string(55, '-') << endl;

    for (size_t i = 0; i < paises.size(); i++) {
        const Pais& p = paises[i];
        cout << left << setw(5) << (i + 1) << setw(15) << p.nome << right
             << setw(8) << p.ouro << setw(8) << p.prata
             << setw(8) << p.bronze << setw(8) << p.total() << endl;
    }
    cout << string(55, '=') << endl;

    // Demonstrar versao com pair (como no material da aula)
    cout << "\n" << string(55, '=') << endl;
    cout << "VERSAO USANDO PAIR (como no material)" << endl;
    cout << string(55, '=') << endl;

    vector<PaisPair> paisesPair;
    for (const Pais& p : paises) {
        paisesPair.push_back(criarPaisPair(p));
    }

    // O sort padrao ja ordena corretamente pela estrutura do pair
    sort(paisesPair.begin(), paisesPair.end());

    cout << "\nEstrutura do pair:" << endl;
    cout << "pair< pair< pair<-ouro, -prata>, -bronze>, nome >" << endl;
    cout << "\nOrdenacao automatica pelo sort():" << endl;
    cout << "1. Compara -ouro (maior ouro primeiro)" << endl;
    cout << "2. Empate: compara -prata" << endl;
    cout << "3. Empate: compara -bronze" << endl;
    cout << "4. Empate: compara nome (alfabeticamente)" << endl;

    cout << "\nResultado:" << endl;
    for (size_t i = 0; i < paisesPair.size(); i++) {
        cout << (i + 1) << ". " << paisesPair[i].second << endl;
    }

    // Modo interativo
    cout << "\n" << string(55, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(55, '=') << endl;
    cout << "Deseja inserir seus proprios dados? (s/n): ";

    char opcao;
    cin >> opcao;

    if (opcao == 's' || opcao == 'S') {
        paises.clear();

        cout << "Quantos paises? ";
        cin >> n;
        cin.ignore();

        for (int i = 0; i < n; i++) {
            Pais p;
            cout << "\nPais " << (i + 1) << ":" << endl;
            cout << "  Nome: ";
            getline(cin, p.nome);
            cout << "  Ouro: ";
            cin >> p.ouro;
            cout << "  Prata: ";
            cin >> p.prata;
            cout << "  Bronze: ";
            cin >> p.bronze;
            cin.ignore();

            paises.push_back(p);
        }

        sort(paises.begin(), paises.end(), compararPaises);

        cout << "\n" << string(55, '=') << endl;
        cout << "QUADRO DE MEDALHAS ORDENADO:" << endl;
        cout << string(55, '=') << endl;

        for (size_t i = 0; i < paises.size(); i++) {
            const Pais& p = paises[i];
            cout << (i + 1) << ". " << p.nome << " " << p.ouro
                 << " " << p.prata << " " << p.bronze << endl;
        }
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
