#include <bits/stdc++.h>
using namespace std;


void buscaSeq(const vector<int>& lista, int busca) {
    for(int i = 0; i < lista.size(); i++) {
        if(busca == lista[i]) {
            cout << "Encontrou!" << endl;
            return;
        }
    }
    cout << "Nao encontrou :(" << endl;
}

void buscaSeqOrdenada(const vector<int> &lista, int busca) {
    for(int i = 0; i < lista.size(); i++) {
        if(lista[i] == busca) {
            cout << "Encontrou!\n";
            return;
        } else if(lista[i] > busca) {
            cout << "Nao Encontrou :(\n";
            return;
        }
    }

    cout << "Nao Encontrou :(\n";
}

void

int main() {
    vector<int> listaSeq = {12, 25, 33, 37, 48, 57, 86, 92};

    // buscaSeq(listaSeq, 57);
    // buscaSeq(listaSeq, 7);

    // buscaSeqOrdenada(listaSeq, 29);


    return 0;
}