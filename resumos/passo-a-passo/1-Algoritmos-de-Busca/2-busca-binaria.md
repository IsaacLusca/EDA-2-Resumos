# Busca Binária — passo a passo

**Como funciona:** compara a chave com o elemento do **meio** do intervalo `[inf, sup]`; se for menor, vai para a metade inferior; se for maior, para a metade superior. A cada passo o intervalo **cai pela metade**.

**Vetor do professor (N = 8):** `[12, 25, 33, 37, 48, 57, 86, 92]` — o slide usa **inf = 1, sup = N = 8** e `meio = (inf + sup) / 2` (divisão inteira).

**Fórmulas importantes:**
- Início: `inf = 1`, `sup = N` (1-indexado, como no slide) — no código, `inf = 0`, `sup = n-1`
- `meio = (inf + sup) / 2` — **divisão inteira** (trunca: `9/2 = 4`)
- `x == V[meio]` → **achou** (retorna `meio`)
- `x < V[meio]` → `sup = meio - 1` (descarta a metade direita)
- `x > V[meio]` → `inf = meio + 1` (descarta a metade esquerda)
- Para quando `inf > sup` → **não encontrado** (-1)
- Complexidade: **O(log n)** — o intervalo cai pela metade a cada passo

---

## Exemplo 1 (do professor): buscar `25`

```
inf=1, sup=8  ->  meio = (1+8)/2 = 4  ->  V[4] = 37
     25 < 37  ->  descarta a metade superior  ->  sup = 4 - 1 = 3

inf=1, sup=3  ->  meio = (1+3)/2 = 2  ->  V[2] = 25
     25 == 25  ->  ENCONTROU na posição 2

(2 comparações)
```

## Exemplo 2: buscar `86` (encontrado)

```
inf=1, sup=8  ->  meio = 4  ->  V[4] = 37
     86 > 37  ->  descarta a metade inferior  ->  inf = 5

inf=5, sup=8  ->  meio = (5+8)/2 = 6  ->  V[6] = 57
     86 > 57  ->  inf = 7

inf=7, sup=8  ->  meio = (7+8)/2 = 7  ->  V[7] = 86
     86 == 86  ->  ENCONTROU na posição 7

(3 comparações)
```

## Exemplo 3: buscar `40` (não encontrado)

```
inf=1, sup=8  ->  meio = 4  ->  V[4] = 37
     40 > 37  ->  inf = 5

inf=5, sup=8  ->  meio = 6  ->  V[6] = 57
     40 < 57  ->  sup = 5

inf=5, sup=5  ->  meio = 5  ->  V[5] = 48
     40 < 48  ->  sup = 4

inf=5 > sup=4  ->  NÃO ENCONTRADO (-1)

(3 comparações)
```

> **Dica:** anote `inf` e `sup` no topo do vetor a cada passo e **risque** a metade descartada. O intervalo sempre divide por 2 — em no máximo `log2(n)` comparações a busca termina.
