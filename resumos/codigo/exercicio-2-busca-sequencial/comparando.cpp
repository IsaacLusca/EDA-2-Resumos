#include <bits/stdc++.h>
using namespace std;

int buscarBasico(int vetor[], int n, int x) {
    int comp = 0;
    for(int i = 0; i < n; i++) {
        comp++;               // 1: condicao i < n
        if(vetor[i] == x) {
            comp++;           // 2: A[i] == x
            cout << "basico: " << comp << " comparacoes" << endl;
            return i;
        }
        comp++;               // 2: A[i] == x
    }
    comp++;                   // i < n (saiu do laco)
    cout << "basico: " << comp << " comparacoes" << endl;
    return -1;
}

int buscarSentinela(int vetor[], int n, int x) {
    vetor[n] = x;
    int comp = 0;
    int i;
    for(i = 0; vetor[i] != x; i++) {
        comp++;               // 1: vetor[i] != x
    }
    comp++;                   // 1: vetor[i] != x (parou no sentinela)
    cout << "sentinela: " << comp << " comparacoes" << endl;
    if(i < n) {
        return i;
    } else {
        return -1;
    }
}

int main() {
    int vetor[9] = {12, 25, 33, 37, 48, 57, 86, 92, 0};

    cout << "Buscando o 33 (existe, indice 2):" << endl;
    buscarBasico(vetor, 8, 33);
    buscarSentinela(vetor, 8, 33);

    cout << endl << "Buscando o 99 (nao existe):" << endl;
    buscarBasico(vetor, 8, 99);
    buscarSentinela(vetor, 8, 99);

    return 0;
}