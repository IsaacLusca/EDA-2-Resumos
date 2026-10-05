# Insertion Sort — passo a passo

**Como funciona:** percorre da esquerda para a direita; a cada elemento (chave da vez), **troca com o anterior enquanto for menor que ele** — ou seja, "insere" o elemento na posição correta entre os já ordenados. Mostre cada troca.

**Fórmulas importantes:**
- `i` vai de `1` até `n-1` (o `V[0]` sozinho já é a "parte ordenada"); em cada `i`: `j = i`
- Enquanto `j != 0` **e** `V[j] < V[j-1]`: troca `V[j] ↔ V[j-1]` e faz `j--`
- Para quando `j == 0` (acabou a parte ordenada) **ou** `V[j] >= V[j-1]` (já está no lugar)
- O teste `j != 0` existe para **não acessar `V[-1]`**
- Comparações: pior caso **O(n²)**; melhor caso (já ordenado) **O(n)**; **estável**

---

## Exemplo 1 (do professor): `[5, 4, 1, 3, 2]`

```
ESTADO INICIAL: [5, 4, 1, 3, 2]

i=1 (insere o 4):
  j=1: 4 < 5 ? SIM -> troca   ->  [4, 5, 1, 3, 2]
  j=0 -> para
  ordenado até aqui: [4, 5]

i=2 (insere o 1):
  j=2: 1 < 5 ? SIM -> troca   ->  [4, 1, 5, 3, 2]
  j=1: 1 < 4 ? SIM -> troca   ->  [1, 4, 5, 3, 2]
  j=0 -> para
  ordenado até aqui: [1, 4, 5]

i=3 (insere o 3):
  j=3: 3 < 5 ? SIM -> troca   ->  [1, 4, 3, 5, 2]
  j=2: 3 < 4 ? SIM -> troca   ->  [1, 3, 4, 5, 2]
  j=1: 3 < 1 ? não -> para
  ordenado até aqui: [1, 3, 4, 5]

i=4 (insere o 2):
  j=4: 2 < 5 ? SIM -> troca   ->  [1, 3, 4, 2, 5]
  j=3: 2 < 4 ? SIM -> troca   ->  [1, 3, 2, 4, 5]
  j=2: 2 < 3 ? SIM -> troca   ->  [1, 2, 3, 4, 5]
  j=1: 2 < 1 ? não -> para

FIM: [1, 2, 3, 4, 5]
```

## Exemplo 2: `[3, 9, 1, 4, 8]`

```
ESTADO INICIAL: [3, 9, 1, 4, 8]

i=1 (insere o 9):
  j=1: 9 < 3 ? não -> para
  ordenado até aqui: [3, 9]

i=2 (insere o 1):
  j=2: 1 < 9 ? SIM -> troca   ->  [3, 1, 9, 4, 8]
  j=1: 1 < 3 ? SIM -> troca   ->  [1, 3, 9, 4, 8]
  j=0 -> para
  ordenado até aqui: [1, 3, 9]

i=3 (insere o 4):
  j=3: 4 < 9 ? SIM -> troca   ->  [1, 3, 4, 9, 8]
  j=2: 4 < 3 ? não -> para
  ordenado até aqui: [1, 3, 4, 9]

i=4 (insere o 8):
  j=4: 8 < 9 ? SIM -> troca   ->  [1, 3, 4, 8, 9]
  j=3: 8 < 4 ? não -> para

FIM: [1, 3, 4, 8, 9]
```
