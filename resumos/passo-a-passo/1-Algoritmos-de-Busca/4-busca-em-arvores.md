# Busca em Árvores — passo a passo

**Como funciona (árvore binária de busca):** compara a chave com a raiz; se for **menor**, desce pela **esquerda**; se for **maior**, pela **direita**; se **igual**, encontrou. Se chegar a um ponteiro vazio, não existe. Anote o **caminho** percorrido.

**Fórmulas importantes:**
- **BST:** `x < nó` → desce esquerda; `x > nó` → direita; `x == nó` → achou; ponteiro vazio → não achou
- **AVL:** fator de equilíbrio `= He - Hd` deve ser **-1, 0 ou +1** em todo nó
- **Árvore-B de ordem m:** nó com `k` chaves tem `k+1` filhos; todos os nós (menos a raiz) têm ≥ `m/2` filhos; todas as folhas no **mesmo nível**
- Complexidade: BST **O(n)** (pior) / O(log n) (médio); **AVL** e **árvore-B: O(log n)** (pior caso)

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

---

## Exemplo 4: busca em ÁRVORE-B (ordem 5)

**Construção resumida** (inserindo `10, 20, 30, ..., 110`, de 10 em 10; quando um nó enche, a chave do meio sobe):

```
               [30 | 60 | 90]
          /         |      \        \
     [10,20]   [40,50]   [70,80]   [100,110]

(ordem 5: cada nó tem no máximo 4 chaves / 5 filhos; mínimo 2 chaves; folhas no MESMO nível)
```

**Busca por `80`:**

```
Nó raiz [30|60|90]:  80 > 30 -> avança
                     80 > 60 -> avança
                     80 < 90 -> desce no filho ENTRE 60 e 90 -> [70,80]
Nó [70,80]:          80 == 80 -> ENCONTROU
```

**Busca por `85` (não existe):**

```
Nó raiz [30|60|90]:  85 > 30 -> avança
                     85 > 60 -> avança
                     85 < 90 -> desce no filho ENTRE 60 e 90 -> [70,80]
Nó [70,80]:          85 > 70 -> avança
                     85 > 80 -> desceria no filho APÓS o 80 (vazio) -> NÃO ENCONTRADO
```

**Dentro de um nó:** você compara com as chaves em ordem; a posição onde "parou" indica **qual filho** descer (ou que achou). Se o filho indicado for vazio → não existe.
