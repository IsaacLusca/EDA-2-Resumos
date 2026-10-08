#include <bits/stdc++.h>
using namespace std;

int buscaBinaria(const vector<int>& lista, int busca) {
    int inf = 0;
    int sup = lista.size() - 1;

    int passos = 0;

    while(inf <= sup) {
        passos++;
        int meio = (inf + sup)/2;

        if(lista[meio] == busca) {
            cout << "Encontrado em " << passos << " passos.";
            return meio;
        }
        if(lista[meio] > busca) {
            sup = meio - 1;
        } else {
            inf = meio + 1;
        }
    }
    
    cout << "Nao encontrado. Foram " << passos << " passos.";
    return -1;
}

int main() {

    vector<int> listaOrd = {12, 25, 33, 37, 48, 57, 86, 92};
    
    buscaBinaria(listaOrd, 40);

    return 0;
}