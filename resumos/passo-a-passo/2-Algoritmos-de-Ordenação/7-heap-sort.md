# Heap Sort — passo a passo

**Como funciona:** (1) **Build-Heap** — transforma o vetor em um **max-heap** rodando Heapify de `n/2` até 1 (de baixo para cima); (2) **ordenação** — troca a raiz (maior) com a última posição, diminui o heap e roda Heapify na raiz; repete até sobrar 1 elemento.

**Índices (1-based):** filho esquerdo de `i` = `2i`, direito = `2i+1`, pai = `i/2`. Mostre o vetor e a árvore a cada passo.

**Fórmulas importantes:**
- Índices (1-based): pai de `i` = `i/2`; filho esquerdo = `2i`; filho direito = `2i+1`
- **Build-Heap:** `Heapify(i)` para `i = n/2` até `1` (de baixo para cima); o maior entre pai/filhos sobe e o Heapify desce recursivamente
- **Ordenação:** troca `A[1] ↔ A[i]` (raiz com a última), `heap-size--`, `Heapify(1)`; repete para `i = n..2`
- **Inserção (subir):** coloca na próxima folha e **troca com o pai enquanto for maior**
- Pior caso **O(n log n)**; in-place; **instável**

---

## Exemplo 1: `[4, 10, 3, 5, 1]`

```
Árvore inicial (índices 1..5):
              4 (1)
            /       \
        10 (2)      3 (3)
       /      \
    5 (4)    1 (5)

============ BUILD-HEAP ============
i = 5/2 = 2 -> Heapify(2):  filhos 5 (4) e 1 (5); 10 é o maior -> nada
i = 1 -> Heapify(1):  filhos 10 (2) e 3 (3); 10 > 4 -> TROCA A[1] <-> A[2]
     vetor: [10, 4, 3, 5, 1]
     desce em 2: Heapify(2): filho 5 (4); 5 > 4 -> TROCA A[2] <-> A[4]
     vetor: [10, 5, 3, 4, 1]
     desce em 4: sem filhos -> para

HEAP: [10, 5, 3, 4, 1]

============ ORDENAÇÃO ============
i=5: troca A[1] <-> A[5]  ->  [1, 5, 3, 4 | 10]   (10 na posição final)
     heap-size=4; Heapify(1): filhos 5 (2) e 3 (3); 5 > 1 -> TROCA
     -> [5, 1, 3, 4]; desce em 2: filho 4 (4); 4 > 1 -> TROCA -> [5, 4, 3, 1]

i=4: troca A[1] <-> A[4]  ->  [1, 4, 3 | 5, 10]   (5 na posição final)
     heap-size=3; Heapify(1): filhos 4 (2) e 3 (3); 4 > 1 -> TROCA
     -> [4, 1, 3]; desce em 2: sem filhos no heap -> para

i=3: troca A[1] <-> A[3]  ->  [3, 1 | 4, 5, 10]   (4 na posição final)
     heap-size=2; Heapify(1): filho 1 (2); 1 > 3? não -> nada

i=2: troca A[1] <-> A[2]  ->  [1 | 3, 4, 5, 10]   (3 na posição final)
     heap-size=1 -> fim

FIM: [1, 3, 4, 5, 10]
```

## Exemplo 2: `[6, 2, 8, 1, 4]`

```
Árvore inicial (índices 1..5):
              6 (1)
            /       \
        2 (2)       8 (3)
       /      \
    1 (4)    4 (5)

============ BUILD-HEAP ============
i = 5/2 = 2 -> Heapify(2):  filhos 1 (4) e 4 (5); 4 > 2 -> TROCA A[2] <-> A[5]
     vetor: [6, 4, 8, 1, 2]
i = 1 -> Heapify(1):  filhos 4 (2) e 8 (3); 8 > 6 -> TROCA A[1] <-> A[3]
     vetor: [8, 4, 6, 1, 2]
     desce em 3: sem filhos -> para

HEAP: [8, 4, 6, 1, 2]

============ ORDENAÇÃO ============
i=5: troca A[1] <-> A[5]  ->  [2, 4, 6, 1 | 8]    (8 na posição final)
     heap-size=4; Heapify(1): filhos 4 (2) e 6 (3); 6 > 2 -> TROCA
     -> [6, 4, 2, 1]; desce em 3: sem filhos no heap -> para

i=4: troca A[1] <-> A[4]  ->  [1, 4, 2 | 6, 8]    (6 na posição final)
     heap-size=3; Heapify(1): filhos 4 (2) e 2 (3); 4 > 1 -> TROCA -> [4, 1, 2]

i=3: troca A[1] <-> A[3]  ->  [2, 1 | 4, 6, 8]    (4 na posição final)
     heap-size=2; Heapify(1): filho 1 (2); 1 > 2? não -> nada

i=2: troca A[1] <-> A[2]  ->  [1 | 2, 4, 6, 8]    (2 na posição final)
     heap-size=1 -> fim

FIM: [1, 2, 4, 6, 8]
```

## Exemplo 3 (do material): INSERÇÃO no heap (o elemento "sobe")

Heap `[20, 14, 17]` (árvore: 20 com filhos 14 e 17). Inserir `15`:

```
1) Coloca na PRÓXIMA folha livre (índice 4):   [20, 14, 17, 15]
2) Compara com o pai (4/2 = índice 2 -> valor 14):
      14 < 15 -> TROCA (o 15 sobe):            [20, 15, 17, 14]
3) Compara com o novo pai (2/2 = índice 1 -> valor 20):
      15 <= 20 -> PARA

FIM: [20, 15, 17, 14]
```

> **Regra:** inserir = colocar na próxima folha + **trocar com o pai enquanto for maior** (é o inverso do Heapify, que desce).
