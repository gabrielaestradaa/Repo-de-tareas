#ifndef FUNCIONES_H_
#define FUNCIONES_H_

#include <iostream>

using namespace std;

class Funciones {
public:

    long sumaIterativa(int n) {
        long resultado = 0;

        for (int i = 1; i <= n; i++) {
            resultado = resultado + i;
        }

        return resultado;
    }

    long sumaRecursiva(int n) {
        if (n <= 0) {
            return 0;
        }

        return n + sumaRecursiva(n - 1);
    }

    long sumaDirecta(int n) {
        long resultado = n * (n + 1) / 2;
        return resultado;
    }
};

#endif