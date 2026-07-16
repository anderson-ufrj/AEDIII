/*
 * =============================================================================
 * Exercicio 3 - Funcionarios com Map (Nome e Salario)
 * =============================================================================
 * Autor: Anderson Henrique da Silva
 * Instituicao: IFSULDEMINAS - Campus Muzambinho
 * Disciplina: AED III - Algoritmos e Estruturas de Dados III
 * Professor: Ricardo Martins
 * =============================================================================
 * Descricao: Implementa um algoritmo utilizando map para representar
 *            Nome e Salario de funcionarios de uma empresa.
 *            Imprime o nome de quem tem o maior e o menor salario.
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

class EmpresaFuncionarios {
private:
    map<string, double> funcionarios;

public:
    void adicionarFuncionario(const string& nome, double salario) {
        funcionarios[nome] = salario;
        cout << "Funcionario '" << nome << "' adicionado com salario R$ "
             << fixed << setprecision(2) << salario << endl;
    }

    void removerFuncionario(const string& nome) {
        if (funcionarios.count(nome) > 0) {
            funcionarios.erase(nome);
            cout << "Funcionario '" << nome << "' removido." << endl;
        } else {
            cout << "Funcionario '" << nome << "' nao encontrado." << endl;
        }
    }

    void listarFuncionarios() {
        if (funcionarios.empty()) {
            cout << "Nenhum funcionario cadastrado." << endl;
            return;
        }

        cout << "\n" << string(50, '-') << endl;
        cout << "LISTA DE FUNCIONARIOS" << endl;
        cout << string(50, '-') << endl;
        cout << left << setw(25) << "Nome" << right << setw(15) << "Salario (R$)" << endl;
        cout << string(50, '-') << endl;

        for (map<string, double>::iterator it = funcionarios.begin();
             it != funcionarios.end(); ++it) {
            cout << left << setw(25) << it->first
                 << right << setw(15) << fixed << setprecision(2) << it->second << endl;
        }
        cout << string(50, '-') << endl;
    }

    pair<string, double> encontrarMaiorSalario() {
        if (funcionarios.empty()) {
            return make_pair("", 0);
        }

        string nomeMaior = "";
        double maiorSalario = -1;

        for (map<string, double>::iterator it = funcionarios.begin();
             it != funcionarios.end(); ++it) {
            if (it->second > maiorSalario) {
                maiorSalario = it->second;
                nomeMaior = it->first;
            }
        }

        return make_pair(nomeMaior, maiorSalario);
    }

    pair<string, double> encontrarMenorSalario() {
        if (funcionarios.empty()) {
            return make_pair("", 0);
        }

        string nomeMenor = "";
        double menorSalario = numeric_limits<double>::max();

        for (map<string, double>::iterator it = funcionarios.begin();
             it != funcionarios.end(); ++it) {
            if (it->second < menorSalario) {
                menorSalario = it->second;
                nomeMenor = it->first;
            }
        }

        return make_pair(nomeMenor, menorSalario);
    }

    void mostrarMaiorMenorSalario() {
        if (funcionarios.empty()) {
            cout << "Nenhum funcionario cadastrado." << endl;
            return;
        }

        pair<string, double> maior = encontrarMaiorSalario();
        pair<string, double> menor = encontrarMenorSalario();

        cout << "\n" << string(50, '=') << endl;
        cout << "ANALISE SALARIAL" << endl;
        cout << string(50, '=') << endl;

        cout << "\nMAIOR SALARIO:" << endl;
        cout << "  Nome: " << maior.first << endl;
        cout << "  Salario: R$ " << fixed << setprecision(2) << maior.second << endl;

        cout << "\nMENOR SALARIO:" << endl;
        cout << "  Nome: " << menor.first << endl;
        cout << "  Salario: R$ " << fixed << setprecision(2) << menor.second << endl;

        // Calcular media
        double soma = 0;
        for (map<string, double>::iterator it = funcionarios.begin();
             it != funcionarios.end(); ++it) {
            soma += it->second;
        }
        double media = soma / funcionarios.size();

        cout << "\nESTATISTICAS:" << endl;
        cout << "  Total de funcionarios: " << funcionarios.size() << endl;
        cout << "  Soma dos salarios: R$ " << fixed << setprecision(2) << soma << endl;
        cout << "  Media salarial: R$ " << fixed << setprecision(2) << media << endl;
        cout << "  Amplitude: R$ " << fixed << setprecision(2) << (maior.second - menor.second) << endl;

        cout << string(50, '=') << endl;
    }

    int tamanho() {
        return funcionarios.size();
    }
};

int main() {
    EmpresaFuncionarios empresa;
    int opcao;
    string nome;
    double salario;

    cout << "==================================================" << endl;
    cout << "  SISTEMA DE FUNCIONARIOS - USANDO MAP" << endl;
    cout << "==================================================" << endl;

    // Adicionar funcionarios de exemplo
    cout << "\n--- Adicionando funcionarios de exemplo ---" << endl;
    empresa.adicionarFuncionario("Maria Silva", 5500.00);
    empresa.adicionarFuncionario("Joao Santos", 3200.00);
    empresa.adicionarFuncionario("Ana Costa", 7800.00);
    empresa.adicionarFuncionario("Pedro Oliveira", 4100.00);
    empresa.adicionarFuncionario("Carla Souza", 6200.00);

    empresa.listarFuncionarios();
    empresa.mostrarMaiorMenorSalario();

    // Menu interativo
    cout << "\n" << string(50, '=') << endl;
    cout << "MODO INTERATIVO" << endl;
    cout << string(50, '=') << endl;

    while (true) {
        cout << "\nOpcoes:" << endl;
        cout << "1 - Adicionar funcionario" << endl;
        cout << "2 - Remover funcionario" << endl;
        cout << "3 - Listar funcionarios" << endl;
        cout << "4 - Mostrar maior e menor salario" << endl;
        cout << "5 - Buscar funcionario" << endl;
        cout << "0 - Sair" << endl;
        cout << "Escolha: ";
        cin >> opcao;

        if (opcao == 0) break;

        switch (opcao) {
            case 1:
                cout << "Nome do funcionario: ";
                cin.ignore();
                getline(cin, nome);
                cout << "Salario: R$ ";
                cin >> salario;
                empresa.adicionarFuncionario(nome, salario);
                break;

            case 2:
                cout << "Nome do funcionario a remover: ";
                cin.ignore();
                getline(cin, nome);
                empresa.removerFuncionario(nome);
                break;

            case 3:
                empresa.listarFuncionarios();
                break;

            case 4:
                empresa.mostrarMaiorMenorSalario();
                break;

            case 5:
                cout << "Nome do funcionario: ";
                cin.ignore();
                getline(cin, nome);
                // Busca simples usando map
                cout << "Busca nao implementada diretamente, veja lista." << endl;
                break;

            default:
                cout << "Opcao invalida!" << endl;
        }
    }

    cout << "\nPrograma encerrado." << endl;
    return 0;
}
