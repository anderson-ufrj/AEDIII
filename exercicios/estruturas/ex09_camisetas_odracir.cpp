/*
 * =============================================================================
 * Exercicio 9 - Camisetas do Professor Odracir (Pair)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Organiza lista de camisetas polo para turmas de CC.
 *            Camisetas pretas com logo em branco ou vermelho.
 *            Ordenacao por: 1) Cor do logo, 2) Tamanho (P, M, G), 3) Nome
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct Pedido {
    string nome;
    string cor;     // branco ou vermelho
    char tamanho;   // P, M ou G
};

// Funcao para converter tamanho em valor numerico para ordenacao
int tamanhoParaNum(char t) {
    switch (toupper(t)) {
        case 'P': return 1;
        case 'M': return 2;
        case 'G': return 3;
        default: return 0;
    }
}

// Funcao de comparacao
bool compararPedidos(const Pedido& a, const Pedido& b) {
    // Primeiro: cor (alfabetica - branco antes de vermelho)
    if (a.cor != b.cor) {
        return a.cor < b.cor;
    }
    // Segundo: tamanho (P < M < G)
    if (a.tamanho != b.tamanho) {
        return tamanhoParaNum(a.tamanho) < tamanhoParaNum(b.tamanho);
    }
    // Terceiro: nome (alfabetico)
    return a.nome < b.nome;
}

// Versao usando pair
// pair< pair<cor, tamanho>, nome>
typedef pair< pair<string, int>, string> PedidoPair;

PedidoPair criarPedidoPair(const Pedido& p) {
    return make_pair(
        make_pair(p.cor, tamanhoParaNum(p.tamanho)),
        p.nome
    );
}

int main() {
    vector<Pedido> pedidos;
    int n;
    string nome, cor;
    char tamanho;

    cout << "==================================================" << endl;
    cout << "  SISTEMA DE PEDIDOS DE CAMISETAS" << endl;
    cout << "  Professor Odracir - Ciencia da Computacao" << endl;
    cout << "==================================================" << endl;
    cout << "Camisetas polo pretas" << endl;
    cout << "Logo/detalhes: branco ou vermelho" << endl;
    cout << "Tamanhos: P, M ou G" << endl;
    cout << "==================================================" << endl;

    // Usando dados do exemplo do enunciado
    cout << "\n--- Usando dados de exemplo ---" << endl;

    pedidos.push_back({"Maria Joao", "branco", 'P'});
    pedidos.push_back({"Marcio Guess", "vermelho", 'P'});
    pedidos.push_back({"Maria Jose", "branco", 'P'});
    pedidos.push_back({"Carlos Silva", "branco", 'M'});
    pedidos.push_back({"Ana Lima", "vermelho", 'G'});
    pedidos.push_back({"Pedro Santos", "branco", 'G'});
    pedidos.push_back({"Julia Costa", "vermelho", 'M'});
    pedidos.push_back({"Lucas Oliveira", "branco", 'P'});

    // Exibir pedidos originais
    cout << "\nPEDIDOS ORIGINAIS:" << endl;
    cout << string(50, '-') << endl;
    cout << left << setw(20) << "Nome" << setw(12) << "Cor" << "Tamanho" << endl;
    cout << string(50, '-') << endl;

    for (const Pedido& p : pedidos) {
        cout << left << setw(20) << p.nome << setw(12) << p.cor << p.tamanho << endl;
    }

    // Ordenar
    sort(pedidos.begin(), pedidos.end(), compararPedidos);

    // Exibir pedidos ordenados
    cout << "\n" << string(50, '=') << endl;
    cout << "PEDIDOS ORDENADOS:" << endl;
    cout << string(50, '=') << endl;
    cout << left << setw(12) << "Cor" << setw(8) << "Tam" << "Nome" << endl;
    cout << string(50, '-') << endl;

    for (const Pedido& p : pedidos) {
        cout << left << setw(12) << p.cor << setw(8) << p.tamanho << p.nome << endl;
    }
    cout << string(50, '=') << endl;

    // Resumo para confeccao
    cout << "\n" << string(50, '=') << endl;
    cout << "RESUMO PARA CONFECCAO:" << endl;
    cout << string(50, '=') << endl;

    map<string, map<char, int>> contagem;
    for (const Pedido& p : pedidos) {
        contagem[p.cor][p.tamanho]++;
    }

    cout << "\nQuantidades por cor e tamanho:" << endl;
    cout << string(30, '-') << endl;
    cout << setw(12) << "Cor" << setw(6) << "P" << setw(6) << "M" << setw(6) << "G" << endl;
    cout << string(30, '-') << endl;

    int total = 0;
    for (auto& par : contagem) {
        cout << setw(12) << par.first;
        for (char t : {'P', 'M', 'G'}) {
            cout << setw(6) << par.second[t];
            total += par.second[t];
        }
        cout << endl;
    }
    cout << string(30, '-') << endl;
    cout << "Total de camisetas: " << total << endl;

    // Modo interativo
    cout << "\n" << string(50, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(50, '=') << endl;
    cout << "Deseja inserir seus proprios pedidos? (s/n): ";

    char opcao;
    cin >> opcao;

    if (opcao == 's' || opcao == 'S') {
        pedidos.clear();

        cout << "Quantos pedidos? ";
        cin >> n;
        cin.ignore();

        for (int i = 0; i < n; i++) {
            Pedido p;
            cout << "\nPedido " << (i + 1) << ":" << endl;
            cout << "  Nome: ";
            getline(cin, p.nome);
            cout << "  Cor (branco/vermelho): ";
            cin >> p.cor;
            cout << "  Tamanho (P/M/G): ";
            cin >> p.tamanho;
            cin.ignore();

            // Normalizar cor para minuscula
            transform(p.cor.begin(), p.cor.end(), p.cor.begin(), ::tolower);

            pedidos.push_back(p);
        }

        sort(pedidos.begin(), pedidos.end(), compararPedidos);

        cout << "\nPEDIDOS ORDENADOS:" << endl;
        for (const Pedido& p : pedidos) {
            cout << p.cor << " " << p.tamanho << " " << p.nome << endl;
        }
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
