/*
 * ordenacao.cpp
 *
 *  Created on: 20 de out de 2017
 *      Author: ramide
 */

#ifndef ORDENACAO_H_AULA
#define ORDENACAO_H_AULA

#include <vector>

using namespace std;

//A STL oferece uma sunção swap() que troca elementos; ela pode ser usada abaixo

template<class T>
void bubblesort(vector<T> &array) {
	// TODO
}

template<class T>
void selectionsort(vector<T> &array) {
	// TODO
}

template<class T>
void insertionsort(vector<T> &array) {
	int n = array.size();
	for (int i = 1; i < n; i++) {
		T atual = array[i];
		int j = i - 1;
		while (j >= 0 && array[j] > atual) {
			array[j + 1] = array[j];
			j--;
		}
		array[j + 1] = atual;
	}
}

// Faz o merge dos subarrays em aux para array, isto é, array[...] = aux[...]
template<class T>
void merge(vector<T> &array, vector<T> &aux, int start, int mid, int finish) {
	// TODO
}

// Array: array que vai conter o resultado ordenado
// Aux: array auxiliar usado para ordenar as duas metades, esquerda e direita
// Repare que na chamada recursiva de mergesorte, array e aux se alternam
// Isto é, uma hora um é o principal e o outro é o auxiliar, depois invertem
template<class T>
void mergesort(vector<T> &array, vector<T> &aux, int start, int finish) {
	if (start >= finish) return;

	int mid = (start + finish)/2;

	mergesort(aux, array, start, mid);
	mergesort(aux, array, mid + 1, finish);

	merge(array, aux, start, mid + 1, finish);
}

// Função chamada inicialmente;
// Chama a função mergesorte() acima com os limites start e finish, e o clone do array (aux).
template<class T>
void mergesort(vector<T> &array) {
    vector<T> aux = array; // TODO errado!
	mergesort(array, aux, 0, array.size() - 1);
}

// Partição do QuickSort
template<class T>
int partition(vector<T> &array, int start, int finish) {
	T pivo = array[finish];
	int pos = start;

	for (int i = start; i < finish; i++) {
		if (array[i] <= pivo) {
			swap(array[pos], array[i]);
			pos++;
		}
	}

	swap(array[pos], array[finish]);
	return pos;
}

template<class T>
void quicksort(vector<T> &array, int start, int finish) {
	if (finish <= start) return;
	int pivot = partition(array, start, finish);
	quicksort(array, start, pivot - 1);
	quicksort(array, pivot + 1, finish);
}

// Semelhante ao que ocorre com o MergeSort.
template<class T>
void quicksort(vector<T> &array) {
	quicksort(array, 0, array.size() - 1);
}

template<class T>
void stdsort(vector<T> &array) {
	sort(array.begin(), array.end());
}

// Funções Utilitárias


#endif


