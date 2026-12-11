#ifndef FILAS_LISTA_H
#define FILAS_LISTA_H
#include <vector>

using namespace std;

template <class T>
class ListaOrdenada {
    int num_itens = 0, capacidade;
    vector<T> itens;

public:
    explicit ListaOrdenada(int cap) : capacidade(cap), itens(cap) { }

    void adicionar(T v) {
        if (this->num_itens >= this->capacidade) throw runtime_error("Fila cheia!");

        int i = num_itens - 1;
        while (i >= 0 && itens[i] > v) {
            itens[i + 1] = itens[i];
            i--;
        }
        itens[i + 1] = v;
        num_itens++;
    }

    int buscaSeq(T v) const {
        for (int i = 0; i < num_itens; i++) {
            if (itens[i] == v) {
                return i + 1;
            }
        }
        return -1;
    }

    int buscaEsp(T v) const {
        if (num_itens == 0) {
            return -1;
        }

        int meio = num_itens / 2;

        if (v < itens[meio]) {
            for (int i = 0; i < meio; i++) {
                if (itens[i] == v) {
                    return i + 1;
                }
                if (itens[i] > v) {
                    return -1;
                }
            }
        }
        else {
            for (int i = meio; i < num_itens; i++) {
                if (itens[i] == v) {
                    return i + 1;
                }
                if (itens[i] > v) {
                    return -1;
                }
            }
        }

        return -1;
    }

    int buscaBin(T v) const {
        int inicio = 0;
        int fim = num_itens - 1;

        while (inicio <= fim) {
            int meio = (inicio + fim) / 2;

            if (itens[meio] == v) {
                return meio + 1;
            } else if (itens[meio] < v) {
                inicio = meio + 1;
            } else {
                fim = meio - 1;
            }

        }
        return -1;
    }

    T & operator [] (int idx) {
        if (idx < 1 || idx > tamanho()) throw runtime_error("Indice invalido");
        return itens[idx - 1];
    }

    int tamanho() const { return this->num_itens; }
 };


#endif //FILAS_LISTA_H
