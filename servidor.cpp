#include <iostream>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include "servidor.hpp"
using namespace std;

TabelaRegistros tabela;
int contador = 1;

void *threadProcessar(void *arg)
{
    string *req = (string *)arg;
    processarRequisicao(*req);
    delete req;
    return nullptr;
}

void rodarServidor(int fd)
{
    char buffer[512];
    while (true)
    {
        memset(buffer, 0, sizeof(buffer));
        ssize_t bytes = read(fd, buffer, sizeof(buffer) - 1);
        if (bytes <= 0)
            break;
        string requisicao(buffer);
        pthread_t tid;
        string *req = new string(requisicao);
        pthread_create(&tid, nullptr, threadProcessar, (void *)req);
        pthread_detach(tid);
    }
    close(fd);
    cout << "Servidor encerrado.\n";
}

void processarRequisicao(string requisicao)
{
    stringstream ss(requisicao);
    string comando;
    ss >> comando;
    if (comando == "INSERT")
    {
        string nome;
        getline(ss, nome);
        if (nome.size() > 0 && nome[0] == ' ')
            nome = nome.substr(1);
        insertRegistro(nome);
    }
    else if (comando == "SELECT")
    {
        string arg;
        ss >> arg;
        if (arg == "ALL")
        {
            selectRegistros();
        }
        else
        {
            int id = stoi(arg);
            selectRegistroById(id);
        }
    }
    else if (comando == "DELETE")
    {
        int id;
        ss >> id;
        deleteRegistro(id);
    }
    else if (comando == "UPDATE")
    {
        int id;
        ss >> id;
        string nome;
        getline(ss, nome);
        if (nome.size() > 0 && nome[0] == ' ')
            nome = nome.substr(1);
        updateRegistro(id, nome);
    }
    else
        cout << "Comando inválido.\n";
}

void insertRegistro(string nome)
{
    pthread_mutex_lock(&tabela.mutex);
    Registro novoRegistro;
    novoRegistro.id = contador;
    novoRegistro.nome = nome;
    tabela.registros.push_back(novoRegistro);
    contador++;
    pthread_mutex_unlock(&tabela.mutex);
    cout << "Registro " << novoRegistro.nome << " de ID " << novoRegistro.id << " inserido.\n";
}

void selectRegistros()
{
    pthread_mutex_lock(&tabela.mutex);
    cout << "ID  |  Nome\n";
    for (auto &&r : tabela.registros)
    {
        cout << r.id << " | " << r.nome << "\n";
    }
    pthread_mutex_unlock(&tabela.mutex);
}

void selectRegistroById(int id)
{
    pthread_mutex_lock(&tabela.mutex);
    cout << "ID  |  Nome\n";
    for (auto &&r : tabela.registros)
    {
        if (r.id == id)
        {
            cout << r.id << " | " << r.nome << "\n";
            pthread_mutex_unlock(&tabela.mutex);
            return;
        }
    }
    pthread_mutex_unlock(&tabela.mutex);
    cout << "ID não encontrado!\n";
}

void deleteRegistro(int id)
{
    pthread_mutex_lock(&tabela.mutex);
    for (auto r = tabela.registros.begin(); r != tabela.registros.end(); r++)
    {
        if (r->id == id)
        {
            int idDeleted = r->id;
            string nomeDeleted = r->nome;
            tabela.registros.erase(r);
            cout << "Registro " << nomeDeleted << " de ID " << idDeleted << " deletado.\n";
            pthread_mutex_unlock(&tabela.mutex);
            return;
        }
    }
    pthread_mutex_unlock(&tabela.mutex);
    cout << "ID não encontrado!\n";
}

void updateRegistro(int id, string newNome)
{
    pthread_mutex_lock(&tabela.mutex);
    for (auto r = tabela.registros.begin(); r != tabela.registros.end(); r++)
    {
        if (r->id == id)
        {
            string oldNome = r->nome;
            r->nome = newNome;
            cout << "Registro " << oldNome << " de ID " << r->id << " foi atualizado para " << newNome << ".\n";
            pthread_mutex_unlock(&tabela.mutex);
            return;
        }
    }
    pthread_mutex_unlock(&tabela.mutex);
    cout << "ID não encontrado!\n";
}