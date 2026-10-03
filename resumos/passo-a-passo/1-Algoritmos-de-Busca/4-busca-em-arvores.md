# Busca em Árvores — passo a passo

**Como funciona (árvore binária de busca):** compara a chave com a raiz; se for **menor**, desce pela **esquerda**; se for **maior**, pela **direita**; se **igual**, encontrou. Se chegar a um ponteiro vazio, não existe. Anote o **caminho** percorrido.

---

## Exemplo 1: montar a árvore e buscar `40`

**Construção** inserindo na ordem: `50, 30, 70, 20, 40, 60, 80`

```
50 vira a raiz
30 < 50 -> esquerda de 50
70 > 50 -> direita de 50
20 < 50 -> esq;  20 < 30 -> esquerda de 30
40 < 50 -> esq;  40 > 30 -> direita de 30
60 > 50 -> dir;  60 < 70 -> esquerda de 70
80 > 50 -> dir;  80 > 70 -> direita de 70

ÁRVORE:
              50
            /    \
          30      70
         /  \    /  \
       20    40 60   80
```

**Busca por 40:**

```
40 == 50 ? não;  40 < 50  -> desce para a ESQUERDA (30)
40 == 30 ? não;  40 > 30  -> desce para a DIREITA (40)
40 == 40 ? SIM -> ENCONTROU

(3 comparações)
```

## Exemplo 2: buscar `65` (não encontrado)

```
65 == 50 ? não;  65 > 50  -> DIREITA (70)
65 == 70 ? não;  65 < 70  -> ESQUERDA (60)
65 == 60 ? não;  65 > 60  -> DIREITA (vazio!)
ponteiro vazio -> NÃO ENCONTRADO

(3 comparações)
```

## Exemplo 3: buscar `20` (encontrado)

```
20 == 50 ? não;  20 < 50  -> ESQUERDA (30)
20 == 30 ? não;  20 < 30  -> ESQUERDA (20)
20 == 20 ? SIM -> ENCONTROU

(3 comparações)
```

---

## Árvore AVL — fator de equilíbrio

**Regra:** `fator = He - Hd` (altura da subárvore esquerda menos a direita). Na AVL, todo nó deve ter fator **-1, 0 ou +1**.

### Árvore balanceada (a do exemplo 1)

```
              50        He=2, Hd=2 -> fator 0
            /    \
          30      70    He=1, Hd=1 -> fator 0 (nos dois)
         /  \    /  \
       20    40 60   80 folhas -> fator 0
```

### Árvore desbalanceada (inserindo `10, 20, 30` em ordem)

```
10 vira a raiz
20 > 10 -> direita
30 > 10 -> dir;  30 > 20 -> direita

        10        He=0, Hd=2 -> fator -2  (VIOLA a AVL!)
          \
           20     He=0, Hd=1 -> fator -1
             \
              30  fator 0

Vira uma "lista": a busca por 30 custa 3 comparações (pior caso O(n)).
Solução: rebalancear (rotações) para voltar a O(log n).
```

> **Ligação com a busca:** árvore balanceada (AVL) garante busca em **O(log n)**; árvore degenerada (lista) cai para **O(n)** — por isso a AVL se transforma após inserções/remoções.
