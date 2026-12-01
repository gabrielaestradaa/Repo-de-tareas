#ifndef SORTS_H
#define SORTS_H

#include <vector>

using namespace std;

template <class T>
class Sorts {
private:
	void swap(vector<T>&, int, int);
	void copyArray(vector<T>&, vector<T>&, int, int);
	void mergeArray(vector<T>&, vector<T>&, int, int, int);
	void mergeSplit(vector<T>&, vector<T>&, int, int);

public:
	vector<T> ordenaSeleccion(vector<T>&);
	vector<T> ordenaBurbuja(vector<T>&);
	vector<T> ordenaMerge(vector<T>&);
	int busqSecuencial(const vector<T>&, int);
	int busqBinaria(const vector<T>&, int);
};

template <class T>
void Sorts<T>::swap(vector<T> &v, int i, int j) {
	T aux = v[i];
	v[i] = v[j];
	v[j] = aux;
}

template <class T>
vector<T> Sorts<T>::ordenaSeleccion(vector<T> &v) {
	for (int i = 0; i < (int)v.size() - 1; i++) {
		int pos = i;
		for (int j = i + 1; j < (int)v.size(); j++) {
			if (v[j] < v[pos]) {
				pos = j;
			}
		}
		if (pos != i) {
			swap(v, i, pos);
		}
	}
	return v;
}

template <class T>
vector<T> Sorts<T>::ordenaBurbuja(vector<T> &v) {
	for (int i = v.size() - 1; i > 0; i--) {
		for (int j = 0; j < i; j++) {
			if (v[j] > v[j + 1]) {
				swap(v, j, j + 1);
			}
		}
	}
	return v;
}

template <class T>
void Sorts<T>::copyArray(vector<T> &A, vector<T> &B, int low, int high) {
	for (int i = low; i <= high; i++) {
		A[i] = B[i];
	}
}

template <class T>
void Sorts<T>::mergeArray(vector<T> &A, vector<T> &B, int low, int mid, int high) {
	int i, j, k;

	i = low;
	j = mid + 1;
	k = low;

	while (i <= mid && j <= high) {
		if (A[i] < A[j]) {
			B[k] = A[i];
			i++;
		} else {
			B[k] = A[j];
			j++;
		}
		k++;
	}
	if (i > mid) {
		for (; j <= high; j++) {
			B[k++] = A[j];
		}
	} else {
		for (; i <= mid; i++) {
			B[k++] = A[i];
		}
	}
}

template <class T>
void Sorts<T>::mergeSplit(vector<T> &A, vector<T> &B, int low, int high) {
	int mid;

	if ((high - low) < 1) {
		return;
	}
	mid = (high + low) / 2;
	mergeSplit(A, B, low, mid);
	mergeSplit(A, B, mid + 1, high);
	mergeArray(A, B, low, mid, high);
	copyArray(A, B, low, high);
}

template <class T>
vector<T> Sorts<T>::ordenaMerge(vector<T> &v) {
	vector<T> tmp(v.size());
	mergeSplit(v, tmp, 0, v.size() - 1);
	return v;
}

template <class T>
int Sorts<T>::busqSecuencial(const vector<T> &v, int valor) {
	int pos = -1;
	for (int i = 0; i < (int)v.size(); i++) {
		if (v[i] == valor) {
			pos = i;
		}
	}
	return pos;
}

template <class T>
int Sorts<T>::busqBinaria(const vector<T> &v, int valor) {
	int low = 0;
	int high = v.size() - 1;

	while (low <= high) {
		int mid = low + (high - low) / 2;
		if (v[mid] == valor) {
			return mid;
		} else if (valor < v[mid]) {
			high = mid - 1;
		} else {
			low = mid + 1;
		}
	}
	return -1;
}

#endif