#include <string>
#include <vector>
#include <pthread.h>
using namespace std;

struct Registro
{
    int id;
    string nome;
};

struct TabelaRegistros
{
    vector<Registro> registros;
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
};

void *threadProcessar(void *arg);
void rodarServidor(int fd);
void processarRequisicao(string requisicao);
void insertRegistro(string nome);
void selectRegistros();
void selectRegistroById(int id);
void deleteRegistro(int id);
void updateRegistro(int id, string newNome);