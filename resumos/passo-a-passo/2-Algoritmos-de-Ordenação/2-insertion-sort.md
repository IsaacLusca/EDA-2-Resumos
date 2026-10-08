# Insertion Sort — passo a passo

**Como funciona:** percorre da esquerda para a direita; a cada elemento (chave da vez), **troca com o anterior enquanto for menor que ele** — ou seja, "insere" o elemento na posição correta entre os já ordenados.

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

i=1: insere 4  (1 troca)  -> [4, 5, 1, 3, 2]
i=2: insere 1  (2 trocas) -> [1, 4, 5, 3, 2]
i=3: insere 3  (2 trocas) -> [1, 3, 4, 5, 2]
i=4: insere 2  (3 trocas) -> [1, 2, 3, 4, 5]

FIM: [1, 2, 3, 4, 5]
```

## Exemplo 2: `[3, 9, 1, 4, 8]`

```
ESTADO INICIAL: [3, 9, 1, 4, 8]

i=1: insere 9  (sem troca) -> [3, 9, 1, 4, 8]
i=2: insere 1  (2 trocas)  -> [1, 3, 9, 4, 8]
i=3: insere 4  (1 troca)   -> [1, 3, 4, 9, 8]
i=4: insere 8  (1 troca)   -> [1, 3, 4, 8, 9]

FIM: [1, 3, 4, 8, 9]
```
