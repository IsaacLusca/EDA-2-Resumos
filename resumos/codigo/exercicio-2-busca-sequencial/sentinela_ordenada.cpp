#include <bits/stdc++.h>
using namespace std;

// Versao 4: sentinela + tabela ordenada (parada antecipada)
// O sentinela garante a parada do laco; a ordem crescente permite
// encerrar cedo ao encontrar um elemento maior que x.
int buscarSentinelaOrdenada(int vetor[], int n, int x) {
    vetor[n] = x; // sentinela no final
    int i;
    for(i = 0; vetor[i] != x; i++) {
        if(vetor[i] > x) {
            return -1; // passou do valor: x nao existe (vetor ordenado)
        }
    }
    if(i < n) {
        return i; // parou em elemento real
    } else {
        return -1; // parou no sentinela
    }
}

int main() {
    int vetor[9] = {12, 25, 33, 37, 48, 57, 86, 92, 0};

    cout << "Digite o valor a buscar: " << endl;
    int x;
    cin >> x;

    int pos = buscarSentinelaOrdenada(vetor, 8, x);

    if(pos != -1) {
        cout << "Valor " << x << " encontrado no indice " << pos << endl;
    } else {
        cout << "Valor " << x << " nao encontrado" << endl;
    }

    return 0;
}