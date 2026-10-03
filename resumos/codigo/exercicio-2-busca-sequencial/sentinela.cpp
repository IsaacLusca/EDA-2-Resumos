#include <bits/stdc++.h>
using namespace std;

// Versao 1: sem vector (C-array com 1 posicao extra reservada para o sentinela)
int buscarSentinelaArray(int vetor[], int n, int x) {
    vetor[n] = x; // coloca a chave na posicao extra (sentinela)
    int i;
    for(i = 0; vetor[i] != x; i++); // so 1 condicao por iteracao
    if(i < n) {
        return i; // parou em elemento real
    } else {
        return -1; // parou no sentinela
    }
}

// Versao 2: com std::vector (push_back adiciona o sentinela, pop_back restaura)
int buscarSentinelaVector(vector<int>& v, int n, int x) {
    v.push_back(x); // sentinela no final
    int i;
    for(i = 0; v[i] != x; i++); // so 1 condicao por iteracao
    v.pop_back(); // remove o sentinela e restaura o vetor
    if(i < n) {
        return i; // parou em elemento real
    } else {
        return -1; // parou no sentinela
    }
}

int main() {
    int vetor[9] = {12, 25, 33, 37, 48, 57, 86, 92, 0}; // 9a posicao reservada
    vector<int> v = {12, 25, 33, 37, 48, 57, 86, 92};

    cout << "Digite o valor a buscar: " << endl;
    int x;
    cin >> x;

    int pos1 = buscarSentinelaArray(vetor, 8, x);

    if(pos1 != -1) {
        cout << "Array: valor " << x << " encontrado no indice " << pos1 << endl;
    } else {
        cout << "Array: valor " << x << " nao encontrado" << endl;
    }

    int pos2 = buscarSentinelaVector(v, v.size(), x);

    if(pos2 != -1) {
        cout << "Vector: valor " << x << " encontrado no indice " << pos2 << endl;
    } else {
        cout << "Vector: valor " << x << " nao encontrado" << endl;
    }

    return 0;
}