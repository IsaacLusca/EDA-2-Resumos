#include <bits/stdc++.h>
using namespace std;

// Versao 3: busca em tabela ORDENADA com parada antecipada
// Como o vetor esta em ordem crescente, ao encontrar um elemento maior
// que x, pode-se parar: x nao existe mais adiante.
int buscarOrdenada(int vetor[], int n, int x) {
    for(int i = 0; i < n; i++) {
        if(vetor[i] == x) {
            return i; // achou
        }
        if(vetor[i] > x) {
            return -1; // parada antecipada: passou do valor
        }
    }
    return -1; // percorreu tudo sem achar
}

int main() {
    int vetor[8] = {12, 25, 33, 37, 48, 57, 86, 92};

    cout << "Digite o valor a buscar: " << endl;
    int x;
    cin >> x;

    int pos = buscarOrdenada(vetor, 8, x);

    if(pos != -1) {
        cout << "Valor " << x << " encontrado no indice " << pos << endl;
    } else {
        cout << "Valor " << x << " nao encontrado" << endl;
    }

    return 0;
}