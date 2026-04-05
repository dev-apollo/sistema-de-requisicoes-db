#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "servidor.hpp"
using namespace std;

//g++ cliente.cpp servidor.cpp -o bd -lpthread

int main()
{
    int fd[2];
    pipe(fd);
    pid_t pid = fork();
    if (pid == 0)
    {
        close(fd[1]);
        rodarServidor(fd[0]);
        return 0;
    }
    close(fd[0]);
    int opcao = 1;
    do
    {
        cout << "BANCO DE DADOS\nSelecione uma operação:\n[1] - INSERT registro\n[2] - SELECT registro(s)\n[3] - SELECT registro por ID\n[4] - DELETE registro\n[5] - UPDATE registro\n[0] - Sair do sistema\n";
        do
        {
            cin >> opcao;
            if (opcao > 5 || opcao < 0)
                cout << "Selecione uma opção válida.\n";
        } while (opcao > 5 || opcao < 0);

        string requisicao, nome;
        int id;
        switch (opcao)
        {
        case 1:
            cout << "Digite um nome para o registro:\n";
            cin.ignore();
            getline(cin, nome);
            requisicao = "INSERT " + nome;
            break;
        case 2:
            requisicao = "SELECT ALL";
            break;
        case 3:
            cout << "Digite o ID de um registro:\n";
            cin >> id;
            requisicao = "SELECT " + to_string(id);
            break;
        case 4:
            cout << "Digite o ID de um registro:\n";
            cin >> id;
            requisicao = "DELETE " + to_string(id);
            break;
        case 5:
            cout << "Digite o ID de um registro:\n";
            cin >> id;
            cout << "Digite um novo nome para o registro:\n";
            cin.ignore();
            getline(cin, nome);
            requisicao = "UPDATE " + to_string(id) + " " + nome;
            break;
        }
        if (opcao != 0)
        {
            cout << "Requisição feita: " << requisicao << "\n";
            write(fd[1], requisicao.c_str(), requisicao.size() + 1);
        }
    } while (opcao != 0);
    close(fd[1]);
    wait(nullptr);
    cout << "Desligando sistema...\n";
    return 0;
}