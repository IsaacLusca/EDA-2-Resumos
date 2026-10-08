# Bubble Sort — passo a passo

**Como funciona:** compara **pares adjacentes** e troca se estiverem fora de ordem. A cada passagem, o maior elemento "borbulha" até sua posição final. O algoritmo **repete as passagens até uma passagem inteira sem trocas**.

**Fórmulas importantes:**
- Repita: `troca = falso`; para `i` de `0` a `n-2`: se `V[i] > V[i+1]` → **troca** e marca `troca = verdadeiro`
- Para quando uma passagem termina com `troca = falso` (vetor ordenado)
- Pior caso **O(n²)** (n(n-1)/2 comparações); melhor caso (já ordenado) **O(n)** (1 passagem); **estável**

---

## Exemplo 1 (do professor — exercício do slide): `[5, 4, 1, 3, 2]`

```
ESTADO INICIAL: [5, 4, 1, 3, 2]

passagem 1: [4, 1, 3, 2, 5]   (4 trocas — o 5 afundou até o fim)
passagem 2: [1, 3, 2, 4, 5]   (3 trocas — o 4 afundou)
passagem 3: [1, 2, 3, 4, 5]   (1 troca — o 3 afundou)
passagem 4: sem trocas -> encerra

FIM: [1, 2, 3, 4, 5]
```

## Exemplo 2: `[6, 1, 5, 2, 4]`

```
ESTADO INICIAL: [6, 1, 5, 2, 4]

passagem 1: [1, 5, 2, 4, 6]   (4 trocas — o 6 afundou)
passagem 2: [1, 2, 4, 5, 6]   (2 trocas — o 5 afundou)
passagem 3: sem trocas -> encerra

FIM: [1, 2, 4, 5, 6]
```
