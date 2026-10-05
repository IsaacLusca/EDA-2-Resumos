# Bubble Sort — passo a passo

**Como funciona:** compara **pares adjacentes** e troca se estiverem fora de ordem. A cada passagem, o maior elemento "borbulha" até sua posição final. O algoritmo **repete as passagens até uma passagem inteira sem trocas**. Mostre o vetor após cada troca.

**Fórmulas importantes:**
- Repita: `troca = falso`; para `i` de `0` a `n-2`: se `V[i] > V[i+1]` → **troca** e marca `troca = verdadeiro`
- Para quando uma passagem termina com `troca = falso` (vetor ordenado)
- Pior caso **O(n²)** (n(n-1)/2 comparações); melhor caso (já ordenado) **O(n)** (1 passagem); **estável**

---

## Exemplo 1 (do professor — exercício do slide): `[5, 4, 1, 3, 2]`

```
ESTADO INICIAL: [5, 4, 1, 3, 2]

--- PASSAGEM 1 ---
i=0: 5 > 4 ? SIM -> troca  ->  [4, 5, 1, 3, 2]
i=1: 5 > 1 ? SIM -> troca  ->  [4, 1, 5, 3, 2]
i=2: 5 > 3 ? SIM -> troca  ->  [4, 1, 3, 5, 2]
i=3: 5 > 2 ? SIM -> troca  ->  [4, 1, 3, 2, 5]
     (o 5 borbulhou até o final — posição final garantida)

--- PASSAGEM 2 ---
i=0: 4 > 1 ? SIM -> troca  ->  [1, 4, 3, 2, 5]
i=1: 4 > 3 ? SIM -> troca  ->  [1, 3, 4, 2, 5]
i=2: 4 > 2 ? SIM -> troca  ->  [1, 3, 2, 4, 5]
i=3: 4 > 5 ? não

--- PASSAGEM 3 ---
i=0: 1 > 3 ? não
i=1: 3 > 2 ? SIM -> troca  ->  [1, 2, 3, 4, 5]
i=2: 3 > 4 ? não
i=3: 4 > 5 ? não

--- PASSAGEM 4 ---
i=0: 1 > 2 ? não
i=1: 2 > 3 ? não
i=2: 3 > 4 ? não
i=3: 4 > 5 ? não
     NENHUMA TROCA -> encerra

FIM: [1, 2, 3, 4, 5]
```

## Exemplo 2: `[6, 1, 5, 2, 4]`

```
ESTADO INICIAL: [6, 1, 5, 2, 4]

--- PASSAGEM 1 ---
i=0: 6 > 1 ? SIM -> troca  ->  [1, 6, 5, 2, 4]
i=1: 6 > 5 ? SIM -> troca  ->  [1, 5, 6, 2, 4]
i=2: 6 > 2 ? SIM -> troca  ->  [1, 5, 2, 6, 4]
i=3: 6 > 4 ? SIM -> troca  ->  [1, 5, 2, 4, 6]

--- PASSAGEM 2 ---
i=0: 1 > 5 ? não
i=1: 5 > 2 ? SIM -> troca  ->  [1, 2, 5, 4, 6]
i=2: 5 > 4 ? SIM -> troca  ->  [1, 2, 4, 5, 6]
i=3: 5 > 6 ? não

--- PASSAGEM 3 ---
i=0: 1 > 2 ? não
i=1: 2 > 4 ? não
i=2: 4 > 5 ? não
i=3: 5 > 6 ? não
     NENHUMA TROCA -> encerra

FIM: [1, 2, 4, 5, 6]
```
