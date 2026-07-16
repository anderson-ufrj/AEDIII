/*
 * =============================================================================
 * Exercicio 4 - Simulacao de Agencia Bancaria (Queue)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Simulacao de atendimento em agencia bancaria.
 *            - 5 caixas de atendimento
 *            - A cada minuto chegam de 4 a 16 clientes
 *            - Cada caixa atende de 1 a 2 clientes por minuto
 *            - Cliente escolhe fila com menor numero de pessoas
 *            - Calcula tempo medio de espera na fila
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

const int NUM_CAIXAS = 5;

struct Cliente {
    int id;
    int tempoChegada;
};

class SimulacaoBanco {
private:
    queue<Cliente> filas[NUM_CAIXAS];
    int clienteId = 0;
    int totalClientesAtendidos = 0;
    int somaTemposEspera = 0;

    // Encontra a fila com menos clientes
    int encontrarMenorFila() {
        int menorFila = 0;
        int menorTamanho = filas[0].size();

        for (int i = 1; i < NUM_CAIXAS; i++) {
            if (filas[i].size() < (size_t)menorTamanho) {
                menorTamanho = filas[i].size();
                menorFila = i;
            }
        }
        return menorFila;
    }

public:
    void simular(int minutos) {
        srand(time(NULL));

        cout << "\n" << string(70, '=') << endl;
        cout << "INICIANDO SIMULACAO: " << minutos << " minutos" << endl;
        cout << string(70, '=') << endl;

        for (int minuto = 1; minuto <= minutos; minuto++) {
            cout << "\n--- MINUTO " << minuto << " ---" << endl;

            // Chegada de clientes (4 a 16 por minuto)
            int clientesChegando = 4 + rand() % 13;
            cout << "Clientes chegando: " << clientesChegando << endl;

            for (int i = 0; i < clientesChegando; i++) {
                clienteId++;
                Cliente c;
                c.id = clienteId;
                c.tempoChegada = minuto;

                int filaEscolhida = encontrarMenorFila();
                filas[filaEscolhida].push(c);
            }

            // Atendimento em cada caixa (1 a 2 clientes por minuto)
            for (int caixa = 0; caixa < NUM_CAIXAS; caixa++) {
                int atendimentos = 1 + rand() % 2;

                for (int a = 0; a < atendimentos && !filas[caixa].empty(); a++) {
                    Cliente c = filas[caixa].front();
                    filas[caixa].pop();

                    int tempoEspera = minuto - c.tempoChegada;
                    somaTemposEspera += tempoEspera;
                    totalClientesAtendidos++;
                }
            }

            // Estado das filas
            mostrarEstadoFilas();
        }

        // Estatisticas finais
        mostrarEstatisticas();
    }

    void mostrarEstadoFilas() {
        cout << "\nEstado das filas:" << endl;
        cout << "+--------+------------+------------+" << endl;
        cout << "| Caixa  | Na Fila    | Atendendo  |" << endl;
        cout << "+--------+------------+------------+" << endl;

        for (int i = 0; i < NUM_CAIXAS; i++) {
            cout << "|   " << (i + 1) << "    | " << setw(10) << filas[i].size()
                 << " |     Sim    |" << endl;
        }
        cout << "+--------+------------+------------+" << endl;

        int totalNaFila = 0;
        for (int i = 0; i < NUM_CAIXAS; i++) {
            totalNaFila += filas[i].size();
        }
        cout << "Total de clientes aguardando: " << totalNaFila << endl;
    }

    void mostrarEstatisticas() {
        cout << "\n" << string(70, '=') << endl;
        cout << "ESTATISTICAS FINAIS DA SIMULACAO" << endl;
        cout << string(70, '=') << endl;

        cout << "\nClientes atendidos: " << totalClientesAtendidos << endl;

        int clientesRestantes = 0;
        for (int i = 0; i < NUM_CAIXAS; i++) {
            clientesRestantes += filas[i].size();
        }
        cout << "Clientes ainda na fila: " << clientesRestantes << endl;

        if (totalClientesAtendidos > 0) {
            double tempoMedio = (double)somaTemposEspera / totalClientesAtendidos;
            cout << "\nTEMPO MEDIO DE ESPERA: " << fixed << setprecision(2)
                 << tempoMedio << " minutos" << endl;
        }

        cout << string(70, '=') << endl;
    }
};

int main() {
    int minutos;

    cout << "==================================================" << endl;
    cout << "  SIMULACAO DE AGENCIA BANCARIA" << endl;
    cout << "==================================================" << endl;
    cout << "Configuracao:" << endl;
    cout << "  - Numero de caixas: " << NUM_CAIXAS << endl;
    cout << "  - Clientes por minuto: 4 a 16" << endl;
    cout << "  - Atendimentos por caixa/minuto: 1 a 2" << endl;
    cout << "==================================================" << endl;

    cout << "\nQuantos minutos deseja simular? ";
    cin >> minutos;

    if (minutos <= 0) {
        cout << "Tempo invalido. Usando 10 minutos." << endl;
        minutos = 10;
    }

    SimulacaoBanco simulacao;
    simulacao.simular(minutos);

    return 0;
}
