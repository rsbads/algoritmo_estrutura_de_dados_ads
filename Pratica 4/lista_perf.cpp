
#include <iostream>
#include <chrono>
#include "lista_ord.h"

using namespace std;
using namespace chrono;

int main() {
    const int N = 50000;
    const int NUM_BUSCAS = 100000;

    srand(1234);

    ListaOrdenada<int> lista(N);

    cout << "Numero de elementos: " << N << endl;
    cout << "Numero de buscas:    " << NUM_BUSCAS << endl;

    cout << "Adicionando elementos..." << endl;

    auto inicioInsercao = steady_clock::now();

    for (int i = 0; i < N; i++) {
        lista.adicionar(rand());
    }

    auto fimInsercao = steady_clock::now();

    cout << "Realizando buscas (sequencial)..." << endl;
    auto inicioBuscaSeq = steady_clock::now();
    for (int i = 0; i < NUM_BUSCAS; i++) lista.buscaSeq(rand());
    auto fimBuscaSeq = steady_clock::now();

    cout << "Realizando buscas (binaria)..." << endl;
    auto inicioBuscaBin = steady_clock::now();
    for (int i = 0; i < NUM_BUSCAS; i++) lista.buscaBin(rand());
    auto fimBuscaBin = steady_clock::now();

    cout << "Realizando buscas (especial)..." << endl;
    auto inicioBuscaEsp = steady_clock::now();
    for (int i = 0; i < NUM_BUSCAS; i++) lista.buscaEsp(rand());
    auto fimBuscaEsp = steady_clock::now();

    auto tempoInsercao = duration_cast<milliseconds>(fimInsercao - inicioInsercao).count();
    auto tempoBuscaSeq = duration_cast<milliseconds>(fimBuscaSeq - inicioBuscaSeq).count();
    auto tempoBuscaBin = duration_cast<milliseconds>(fimBuscaBin - inicioBuscaBin).count();
    auto tempoBuscaEsp = duration_cast<milliseconds>(fimBuscaEsp - inicioBuscaEsp).count();

    cout << "Tempo de insercao: " << tempoInsercao << " ms" << endl;
    cout << "Tempo de busca (sequencial): " << tempoBuscaSeq << " ms" << endl;
    cout << "Tempo de busca (binaria):    " << tempoBuscaBin  << " ms" << endl;
    cout << "Tempo de busca (especial):   " << tempoBuscaEsp  << " ms" << endl;

    return 0;
}