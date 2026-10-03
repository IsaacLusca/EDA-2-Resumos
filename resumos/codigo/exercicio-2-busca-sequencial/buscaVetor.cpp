#include <bits/stdc++.h>
using namespace std;

int buscarValor(int vetor[], int n, int x) {
    for(int i = 0; i < n; i++) {
        if(vetor[i] == x) {
            return i;
        }
    }
    return -1;
}

int buscarComSentinela(int vetor[], int n, int x) {
    vetor[n] = x;
    int i;
    for(i = 0; vetor[i] != x; i++);

    if(i < n) {
        return i;
    } else {
        return -1;
    }
}

int main() {
    int vetor[9] = {12, 25, 33, 37, 48, 57, 86, 92, 0};

    cout << "Digite o valor a buscar: " << endl;
    int x;
    cin >> x;

    int pos1 = buscarValor(vetor, 8, x);

    if(pos1 != -1) {
        cout << "Busca basica: valor " << x << " encontrado no indice " << pos1 << endl;
    } else {
        cout << "Busca basica: valor " << x << " nao encontrado" << endl;
    }

    int pos2 = buscarComSentinela(vetor, 8, x);

    if(pos2 != -1) {
        cout << "Busca sentinela: valor " << x << " encontrado no indice " << pos2 << endl;
    } else {
        cout << "Busca sentinela: valor " << x << " nao encontrado" << endl;
    }

    return 0;
}