/*
 * =============================================================================
 * Exercicio 1 - Icosaedros do Lagarto (Permutacao - Caixeiro Viajante)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Kogu precisa coletar os 7 icosaedros usando sua nuvem voadora.
 *            Dado as coordenadas dos icosaedros, encontrar o caminho de menor
 *            distancia partindo de casa, coletando todos e voltando para casa.
 *            Problema classico do Caixeiro Viajante resolvido com forca bruta.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct Ponto {
    int id;       // Numero do icosaedro (4 = casa de Kogu)
    int x, y;     // Coordenadas
};

// Calcula distancia euclidiana entre dois pontos
double calcularDistancia(const Ponto& a, const Ponto& b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

// Calcula distancia total de um caminho
double calcularDistanciaTotal(const vector<Ponto>& pontos, const vector<int>& ordem) {
    double total = 0;

    // Distancia da casa (indice 0) ate o primeiro ponto da ordem
    total += calcularDistancia(pontos[0], pontos[ordem[0]]);

    // Distancia entre os pontos na ordem
    for (size_t i = 0; i < ordem.size() - 1; i++) {
        total += calcularDistancia(pontos[ordem[i]], pontos[ordem[i + 1]]);
    }

    // Distancia do ultimo ponto de volta para casa
    total += calcularDistancia(pontos[ordem.back()], pontos[0]);

    return total;
}

int main() {
    int caso = 1;
    int casaX, casaY;

    cout << "==================================================" << endl;
    cout << "  ICOSAEDROS DO LAGARTO - PROBLEMA DO CAIXEIRO" << endl;
    cout << "==================================================" << endl;
    cout << "Kogu precisa coletar os 7 icosaedros para invocar" << endl;
    cout << "o Lagarto Shen Long Int e pedir um desejo!" << endl;
    cout << "==================================================" << endl;

    // Loop para processar casos de teste
    while (true) {
        cout << "\n--- CASO " << caso << " ---" << endl;
        cout << "Digite as coordenadas da casa de Kogu (x y): ";

        if (!(cin >> casaX >> casaY)) break;

        vector<Ponto> pontos;

        // Ponto 0 = Casa de Kogu (icosaedro 4)
        pontos.push_back({4, casaX, casaY});

        cout << "Digite os 6 icosaedros (id x y) - um por linha:" << endl;
        cout << "(ids: 1, 2, 3, 5, 6, 7 - fora o 4 que Kogu ja tem)" << endl;

        for (int i = 0; i < 6; i++) {
            Ponto p;
            cin >> p.id >> p.x >> p.y;
            pontos.push_back(p);
        }

        // Exibir pontos
        cout << "\nPontos registrados:" << endl;
        cout << "Casa de Kogu (icosaedro 4): (" << pontos[0].x << ", " << pontos[0].y << ")" << endl;
        for (size_t i = 1; i < pontos.size(); i++) {
            cout << "Icosaedro " << pontos[i].id << ": (" << pontos[i].x << ", " << pontos[i].y << ")" << endl;
        }

        // Gerar todas as permutacoes dos indices 1 a 6 (os icosaedros a visitar)
        vector<int> ordem;
        for (int i = 1; i <= 6; i++) {
            ordem.push_back(i);
        }

        double menorDistancia = numeric_limits<double>::max();
        vector<int> melhorCaminho;

        // Testar todas as permutacoes (6! = 720 possibilidades)
        int totalPermutacoes = 0;
        do {
            totalPermutacoes++;
            double dist = calcularDistanciaTotal(pontos, ordem);

            if (dist < menorDistancia) {
                menorDistancia = dist;
                melhorCaminho = ordem;
            }
        } while (next_permutation(ordem.begin(), ordem.end()));

        // Exibir resultado
        cout << "\n" << string(50, '=') << endl;
        cout << "RESULTADO:" << endl;
        cout << string(50, '=') << endl;
        cout << "Permutacoes testadas: " << totalPermutacoes << endl;

        cout << "\nMelhor caminho encontrado:" << endl;
        cout << "Caso " << caso << ":" << endl;

        // Montar string do caminho
        cout << "4";  // Casa de Kogu
        for (int idx : melhorCaminho) {
            cout << "->" << pontos[idx].id;
        }
        cout << "->4";  // Volta para casa

        cout << ": " << fixed << setprecision(5) << menorDistancia << endl;

        // Detalhes do caminho
        cout << "\nDetalhes das distancias:" << endl;
        cout << string(40, '-') << endl;

        // Da casa ao primeiro
        double d = calcularDistancia(pontos[0], pontos[melhorCaminho[0]]);
        cout << "4 -> " << pontos[melhorCaminho[0]].id << ": " << fixed << setprecision(2) << d << endl;

        // Entre os icosaedros
        for (size_t i = 0; i < melhorCaminho.size() - 1; i++) {
            d = calcularDistancia(pontos[melhorCaminho[i]], pontos[melhorCaminho[i + 1]]);
            cout << pontos[melhorCaminho[i]].id << " -> " << pontos[melhorCaminho[i + 1]].id
                 << ": " << fixed << setprecision(2) << d << endl;
        }

        // Volta para casa
        d = calcularDistancia(pontos[melhorCaminho.back()], pontos[0]);
        cout << pontos[melhorCaminho.back()].id << " -> 4: " << fixed << setprecision(2) << d << endl;

        cout << string(40, '-') << endl;
        cout << "Distancia total: " << fixed << setprecision(5) << menorDistancia << endl;
        cout << string(50, '=') << endl;

        caso++;
        cout << "\nDeseja testar outro caso? (s/n): ";
        char opcao;
        cin >> opcao;
        if (opcao != 's' && opcao != 'S') break;
    }

    // Demonstracao com exemplo do enunciado
    if (caso == 1) {
        cout << "\n--- DEMONSTRACAO COM EXEMPLO ---" << endl;

        vector<Ponto> pontos;
        pontos.push_back({4, 11, 11});  // Casa de Kogu
        pontos.push_back({1, 15, 14});
        pontos.push_back({2, 19, 17});
        pontos.push_back({3, 23, 20});
        pontos.push_back({5, 23, 2});
        pontos.push_back({6, 19, 5});
        pontos.push_back({7, 15, 8});

        vector<int> ordem = {1, 2, 3, 4, 5, 6};
        double menorDistancia = numeric_limits<double>::max();
        vector<int> melhorCaminho;

        do {
            double dist = calcularDistanciaTotal(pontos, ordem);
            if (dist < menorDistancia) {
                menorDistancia = dist;
                melhorCaminho = ordem;
            }
        } while (next_permutation(ordem.begin(), ordem.end()));

        cout << "\nCaso 1:" << endl;
        cout << "4";
        for (int idx : melhorCaminho) {
            cout << "->" << pontos[idx].id;
        }
        cout << "->4: " << fixed << setprecision(5) << menorDistancia << endl;
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
