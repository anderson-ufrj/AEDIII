/*
 * =============================================================================
 * Exercicio 5 - Estacionamento do Manoel (Deque)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Sistema de estacionamento com entrada e saida no fundo.
 *            Quando um carro precisa sair, os carros sao retirados pela saida,
 *            dao uma volta na quadra e sao colocados no final da fila.
 *            Pressionar 'S' mostra o estado do estacionamento.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

class Estacionamento {
private:
    deque<string> carros;
    int capacidade;

public:
    Estacionamento(int cap = 10) : capacidade(cap) {}

    bool estacionar(const string& placa) {
        if ((int)carros.size() >= capacidade) {
            cout << "Estacionamento LOTADO! Nao foi possivel estacionar " << placa << endl;
            return false;
        }

        // Carros entram pelo final da fila
        carros.push_back(placa);
        cout << "Carro " << placa << " estacionado na posicao " << carros.size() << endl;
        return true;
    }

    bool retirar(const string& placa) {
        // Procura o carro na fila
        int posicao = -1;
        for (int i = 0; i < (int)carros.size(); i++) {
            if (carros[i] == placa) {
                posicao = i;
                break;
            }
        }

        if (posicao == -1) {
            cout << "Carro " << placa << " nao encontrado no estacionamento!" << endl;
            return false;
        }

        cout << "\n--- Retirando carro " << placa << " (posicao " << (posicao + 1) << ") ---" << endl;

        // Se o carro esta no fundo (posicao 0), sai direto
        if (posicao == 0) {
            carros.pop_front();
            cout << "Carro " << placa << " estava na saida, saiu diretamente." << endl;
            return true;
        }

        // Carros que estao antes precisam sair e dar a volta
        vector<string> carrosParaMover;

        // Remove carros da frente (saida) ate chegar no carro desejado
        for (int i = 0; i < posicao; i++) {
            string carroRemovido = carros.front();
            carros.pop_front();
            carrosParaMover.push_back(carroRemovido);
            cout << "  Carro " << carroRemovido << " saiu pela saida (vai dar a volta)" << endl;
        }

        // Remove o carro desejado
        carros.pop_front();
        cout << "  Carro " << placa << " SAIU do estacionamento!" << endl;

        // Carros que deram a volta entram pelo final
        for (const string& c : carrosParaMover) {
            carros.push_back(c);
            cout << "  Carro " << c << " voltou e estacionou no final" << endl;
        }

        return true;
    }

    void mostrarEstado() {
        cout << "\n" << string(50, '=') << endl;
        cout << "ESTADO DO ESTACIONAMENTO" << endl;
        cout << string(50, '=') << endl;

        if (carros.empty()) {
            cout << "Estacionamento VAZIO" << endl;
        } else {
            cout << "Ocupacao: " << carros.size() << "/" << capacidade << endl;
            cout << string(50, '-') << endl;

            // Visualizacao grafica
            cout << "[SAIDA] <- ";
            for (int i = 0; i < (int)carros.size(); i++) {
                cout << "[" << carros[i] << "]";
                if (i < (int)carros.size() - 1) cout << "-";
            }
            cout << " <- [ENTRADA]" << endl;

            cout << string(50, '-') << endl;
            cout << "Lista de carros (da saida para entrada):" << endl;
            for (int i = 0; i < (int)carros.size(); i++) {
                cout << "  Posicao " << (i + 1) << ": " << carros[i];
                if (i == 0) cout << " (proximo a sair)";
                if (i == (int)carros.size() - 1) cout << " (ultimo a entrar)";
                cout << endl;
            }
        }

        cout << string(50, '=') << endl;
    }
};

int main() {
    Estacionamento estacionamento(10);
    char opcao;
    string placa;

    cout << "==================================================" << endl;
    cout << "  ESTACIONAMENTO DO MANOEL" << endl;
    cout << "==================================================" << endl;
    cout << "Sistema com entrada e saida em lados opostos." << endl;
    cout << "Carros entram pela entrada e saem pelo fundo." << endl;
    cout << "==================================================" << endl;

    // Demonstracao inicial
    cout << "\n--- Demonstracao ---" << endl;
    estacionamento.estacionar("ABC-1234");
    estacionamento.estacionar("DEF-5678");
    estacionamento.estacionar("GHI-9012");
    estacionamento.estacionar("JKL-3456");
    estacionamento.estacionar("MNO-7890");

    estacionamento.mostrarEstado();

    // Exemplo de retirada
    cout << "\n--- Exemplo: Retirando carro GHI-9012 ---" << endl;
    estacionamento.retirar("GHI-9012");

    estacionamento.mostrarEstado();

    // Menu interativo
    cout << "\n" << string(50, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(50, '=') << endl;

    while (true) {
        cout << "\nOpcoes:" << endl;
        cout << "E - Estacionar carro" << endl;
        cout << "R - Retirar carro" << endl;
        cout << "S - Mostrar estado" << endl;
        cout << "Q - Sair" << endl;
        cout << "Escolha: ";
        cin >> opcao;

        opcao = toupper(opcao);

        if (opcao == 'Q') break;

        switch (opcao) {
            case 'E':
                cout << "Informe a placa: ";
                cin >> placa;
                estacionamento.estacionar(placa);
                break;

            case 'R':
                cout << "Informe a placa do carro a retirar: ";
                cin >> placa;
                estacionamento.retirar(placa);
                break;

            case 'S':
                estacionamento.mostrarEstado();
                break;

            default:
                cout << "Opcao invalida!" << endl;
        }
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
