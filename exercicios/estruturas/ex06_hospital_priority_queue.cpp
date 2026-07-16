/*
 * =============================================================================
 * Exercicio 6 - Sistema de Transplante de Coracao (Priority Queue)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Sistema para hospital de cardiologia para cadastro de pacientes
 *            que necessitam de doacao de coracao.
 *            Graus de urgencia: (5) Muito urgente, (4) Urgente, (3) Medio,
 *            (2) Pouco urgente, (1) Sem urgencia.
 *            Quando chega um coracao, sistema indica proximo paciente.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct Paciente {
    string nome;
    string telefone;
    int urgencia;  // 1 a 5 (5 = muito urgente)
    int ordemChegada;  // Para desempate (quem chegou primeiro tem prioridade)

    // Operador de comparacao para priority_queue (maior urgencia primeiro)
    bool operator<(const Paciente& outro) const {
        if (urgencia != outro.urgencia) {
            return urgencia < outro.urgencia;  // Maior urgencia tem prioridade
        }
        return ordemChegada > outro.ordemChegada;  // Quem chegou primeiro tem prioridade
    }
};

class FilaTransplante {
private:
    priority_queue<Paciente> fila;
    int contadorOrdem = 0;

    string getDescricaoUrgencia(int urgencia) {
        switch (urgencia) {
            case 5: return "Muito urgente";
            case 4: return "Urgente";
            case 3: return "Medio";
            case 2: return "Pouco urgente";
            case 1: return "Sem urgencia";
            default: return "Desconhecido";
        }
    }

public:
    void cadastrarPaciente(const string& nome, const string& telefone, int urgencia) {
        if (urgencia < 1 || urgencia > 5) {
            cout << "Erro: Grau de urgencia deve ser entre 1 e 5!" << endl;
            return;
        }

        Paciente p;
        p.nome = nome;
        p.telefone = telefone;
        p.urgencia = urgencia;
        p.ordemChegada = ++contadorOrdem;

        fila.push(p);

        cout << "\n" << string(50, '-') << endl;
        cout << "PACIENTE CADASTRADO COM SUCESSO!" << endl;
        cout << string(50, '-') << endl;
        cout << "Nome: " << nome << endl;
        cout << "Telefone: " << telefone << endl;
        cout << "Urgencia: " << urgencia << " - " << getDescricaoUrgencia(urgencia) << endl;
        cout << "Posicao na fila: " << fila.size() << endl;
        cout << string(50, '-') << endl;
    }

    void receberCoracao() {
        if (fila.empty()) {
            cout << "\nNao ha pacientes na fila de espera!" << endl;
            return;
        }

        Paciente proximo = fila.top();
        fila.pop();

        cout << "\n" << string(60, '=') << endl;
        cout << "!!! CORACAO DISPONIVEL - PROXIMO PACIENTE !!!" << endl;
        cout << string(60, '=') << endl;
        cout << "\nNOME: " << proximo.nome << endl;
        cout << "TELEFONE: " << proximo.telefone << endl;
        cout << "URGENCIA: " << proximo.urgencia << " - "
             << getDescricaoUrgencia(proximo.urgencia) << endl;
        cout << "\n>>> CONTATAR IMEDIATAMENTE PARA CIRURGIA <<<" << endl;
        cout << string(60, '=') << endl;

        cout << "\nPacientes restantes na fila: " << fila.size() << endl;
    }

    void visualizarFila() {
        if (fila.empty()) {
            cout << "\nFila de espera VAZIA." << endl;
            return;
        }

        cout << "\n" << string(60, '=') << endl;
        cout << "FILA DE ESPERA PARA TRANSPLANTE DE CORACAO" << endl;
        cout << string(60, '=') << endl;
        cout << "Total de pacientes: " << fila.size() << endl;
        cout << string(60, '-') << endl;

        // Para visualizar, precisamos copiar a fila
        priority_queue<Paciente> copia = fila;
        int posicao = 1;

        cout << left << setw(5) << "Pos" << setw(25) << "Nome"
             << setw(15) << "Telefone" << setw(20) << "Urgencia" << endl;
        cout << string(60, '-') << endl;

        while (!copia.empty()) {
            Paciente p = copia.top();
            copia.pop();

            cout << left << setw(5) << posicao++
                 << setw(25) << p.nome.substr(0, 24)
                 << setw(15) << p.telefone
                 << "(" << p.urgencia << ") " << getDescricaoUrgencia(p.urgencia) << endl;
        }

        cout << string(60, '=') << endl;
    }

    int tamanhoFila() {
        return fila.size();
    }
};

int main() {
    FilaTransplante hospital;
    int opcao, urgencia;
    string nome, telefone;

    cout << "==================================================" << endl;
    cout << "  SISTEMA DE TRANSPLANTE DE CORACAO" << endl;
    cout << "  Hospital de Cardiologia" << endl;
    cout << "==================================================" << endl;
    cout << "\nGraus de Urgencia:" << endl;
    cout << "  (5) Muito urgente" << endl;
    cout << "  (4) Urgente" << endl;
    cout << "  (3) Medio" << endl;
    cout << "  (2) Pouco urgente" << endl;
    cout << "  (1) Sem urgencia" << endl;
    cout << "==================================================" << endl;

    // Cadastrar pacientes de exemplo
    cout << "\n--- Cadastrando pacientes de exemplo ---" << endl;
    hospital.cadastrarPaciente("Maria Silva", "(35) 99999-1111", 5);
    hospital.cadastrarPaciente("Joao Santos", "(35) 99999-2222", 3);
    hospital.cadastrarPaciente("Ana Costa", "(35) 99999-3333", 5);
    hospital.cadastrarPaciente("Pedro Lima", "(35) 99999-4444", 2);
    hospital.cadastrarPaciente("Carla Souza", "(35) 99999-5555", 4);

    hospital.visualizarFila();

    // Menu interativo
    while (true) {
        cout << "\n" << string(40, '-') << endl;
        cout << "MENU:" << endl;
        cout << "1 - Cadastrar novo paciente" << endl;
        cout << "2 - Coracao disponivel (chamar proximo)" << endl;
        cout << "3 - Visualizar fila de espera" << endl;
        cout << "4 - Ver tamanho da fila" << endl;
        cout << "0 - Sair" << endl;
        cout << "Escolha: ";
        cin >> opcao;

        if (opcao == 0) break;

        switch (opcao) {
            case 1:
                cout << "\nNome do paciente: ";
                cin.ignore();
                getline(cin, nome);
                cout << "Telefone: ";
                getline(cin, telefone);
                cout << "Grau de urgencia (1-5): ";
                cin >> urgencia;
                hospital.cadastrarPaciente(nome, telefone, urgencia);
                break;

            case 2:
                hospital.receberCoracao();
                break;

            case 3:
                hospital.visualizarFila();
                break;

            case 4:
                cout << "\nTamanho atual da fila: " << hospital.tamanhoFila()
                     << " pacientes" << endl;
                break;

            default:
                cout << "Opcao invalida!" << endl;
        }
    }

    cout << "\nSistema encerrado." << endl;
    return 0;
}
