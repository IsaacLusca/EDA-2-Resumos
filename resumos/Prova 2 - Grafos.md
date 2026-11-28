# Prova 2 — Grafos (simulado)

> **Formato:** 5 questões de traço à mão + 1 conceitual, no estilo da prova (sem código). O **gabarito** está no fim.
>
> **Convenções:** `Q` = fila da BFS; `P` = pilha/chamadas abertas da DFS; `d/f` = tempos de descoberta/término; `post` = `f`; `pred` = predecessor (maior da subárvore esquerda).
>
> Os grafos usados são os do material: o grafo de 7 nós (BFS/DFS), o DAG `v1..v7`, o grafo dirigido `a..h` e a grade 7×5 do flood fill.

---

## Questão 1 — BFS

Use o grafo não dirigido:

```
V = {1,2,3,4,5,6,7}
E = {1-4, 1-5, 1-2, 4-2, 4-5, 2-6, 3-7}
Adj[1] = [4,5,2]
Adj[2] = [1,4,6]
Adj[3] = [7]
Adj[4] = [1,5,2]
Adj[5] = [1,4]
Adj[6] = [2]
Adj[7] = [3]
```

![Grafo do BFS/DFS](img/grafos/grafo-bfs-dfs.png)

Faça a BFS **a partir de 4**. Mostre:
1. a fila `Q` passo a passo;
2. a ordem de visita;
3. as camadas;
4. a árvore BFS e as arestas que **não** são de árvore;
5. as distâncias de `4` até os vértices alcançáveis;
6. o que acontece com a componente `3-7`.

---

## Questão 2 — DFS

No **mesmo grafo**, faça a DFS **a partir de 2**. Mostre:
1. a pilha/chamadas abertas `P`;
2. os tempos `d/f` de cada vértice;
3. a árvore DFS;
4. as arestas **não utilizadas** (retorno);
5. as componentes conexas e a ordem de visita.

---

## Questão 3 — Ordenação topológica

Use o DAG:

```
v1 → v4, v5, v7
v2 → v3, v5, v6
v3 → v4, v5
v4 → v5
v5 → v6, v7
v6 → v7
```

![DAG do exemplo](img/grafos/grafo-topologico.png)

1. Calcule os indegrees (`count`) e faça a ordenação topológica usando o conjunto `S` de candidatos.
2. Mostre a ordem final.
3. Acrescente a aresta `v7 → v1` e mostre em que ponto o algoritmo detecta o ciclo.

---

## Questão 4 — Grafos fortemente conectados (SCC)

Use o grafo dirigido:

```
a → b
b → e
e → b
c → c
c → b
d → b, c, e, f
f → g, h, e
g → d
h → f
```

![Grafo dirigido do exemplo de SCC](img/grafos/grafo-scc.png)

1. Faça a 1ª DFS e mostre `d/f` (ou `pre/post`) de cada vértice.
2. Liste `post` em ordem decrescente.
3. Construa `G^R`.
4. Faça a 2ª DFS e mostre as SCCs.
5. Desenhe o grafo das SCCs e identifique fontes e sorvedouros.

---

## Questão 5 — Flood fill

Grade **5 linhas × 7 colunas** (linha 0 no topo, coluna 0 à esquerda). A mancha é:

```
(1,2), (1,3), (1,4), (2,2), (2,3), (3,2), (3,3)
```

![Grade 7×5 do flood fill](img/grafos/flood-fill-grade.png)

1. Faça o flood fill com **BFS** a partir de `(1,3)`, usando vizinhos **cima, baixo, esquerda, direita**. Mostre a fila e a ordem dos pixels pintados.
2. Faça com **DFS** a partir de `(3,2)`. Mostre a pilha e a ordem.
3. Explique por que uma segunda mancha da mesma cor, mas separada, não é pintada.

---

## Questão 6 — Conceitual

Responda em poucas linhas:

1. Por que a BFS dá o **menor caminho em número de arestas** e a DFS não?
2. Qual é a complexidade de BFS e DFS com **lista** e com **matriz** de adjacência?
3. No flood fill, por que o professor rejeita os **8 vizinhos** (diagonais)?
4. Em SCC, por que a segunda DFS é feita em **`G^R`** e na ordem **decrescente de `post`**?

---

# Gabarito

## Questão 1 — BFS a partir de 4

```
Q=[4]; visitados={4}; camada[4]=0

u=4: Q=[]
  Adj[4]=[1,5,2]
  1 -> Q=[1];   árvore 4-1; camada[1]=1
  5 -> Q=[1,5]; árvore 4-5; camada[5]=1
  2 -> Q=[1,5,2]; árvore 4-2; camada[2]=1

u=1: Q=[5,2]; Adj[1]=[4,5,2] todos visitados
u=5: Q=[2]; Adj[5]=[1,4] todos visitados
u=2: Q=[]; Adj[2]=[1,4,6]; 6 -> Q=[6]; árvore 2-6; camada[6]=2
u=6: Q=[]; Adj[6]=[2] visitado

Fim da componente; reinicia em 3:
Q=[3]; u=3 -> Q=[7]; árvore 3-7; u=7 -> fim.
```

**Resposta:**

- Ordem: `4, 1, 5, 2, 6, 3, 7`.
- Camadas: `L0={4}`, `L1={1,5,2}`, `L2={6}`; segunda componente `L0={3}`, `L1={7}`.
- Árvore: `4-1, 4-5, 4-2, 2-6, 3-7`.
- Não-árvore: `1-5, 1-2` (ligam vértices da mesma camada).
- Distâncias de 4: `d(4)=0`, `d(1)=d(5)=d(2)=1`, `d(6)=2`; `3` e `7` são de outra componente.

---

## Questão 2 — DFS a partir de 2

```
ABRE DFS-Visit(2)  P=[2]
  Adj[2]=[1,4,6]
  1 -> árvore 2-1; ABRE 1 P=[2,1]
    Adj[1]=[4,5,2]
    4 -> árvore 1-4; ABRE 4 P=[2,1,4]
      Adj[4]=[1,5,2]
      5 -> árvore 4-5; ABRE 5 P=[2,1,4,5]
        Adj[5]=[1,4]: 1 está na pilha -> descarta 1-5; 4 é pai
        FECHA 5 P=[2,1,4]
      2 está na pilha -> descarta 2-4
      FECHA 4 P=[2,1]
    FECHA 1 P=[2]
  4 já visitado; 6 -> árvore 2-6; ABRE 6 P=[2,6]; FECHA 6
  FECHA 2 P=[]

Próximo: 3 -> 3-7; FECHA 3.
```

**Resposta:**

| vértice | d | f |
|---|---|---|
| 2 | 1 | 10 |
| 1 | 2 | 7 |
| 4 | 3 | 6 |
| 5 | 4 | 5 |
| 6 | 8 | 9 |
| 3 | 11 | 14 |
| 7 | 12 | 13 |

- Árvore: `2-1, 1-4, 4-5, 2-6, 3-7`.
- Não utilizadas: `1-5` e `2-4`.
- Componentes: `{1,2,4,5,6}` e `{3,7}`.
- Ordem: `2, 1, 4, 5, 6, 3, 7`.

---

## Questão 3 — Ordenação topológica

**Contadores iniciais:**

```
count = [v1:0, v2:0, v3:1, v4:2, v5:4, v6:2, v7:3]
S = {v1, v2}
```

```
remove v1 -> v4:1, v5:3, v7:2; S={v2}
remove v2 -> v3:0 (entra), v5:2, v6:1; S={v3}
remove v3 -> v4:0 (entra), v5:1; S={v4}
remove v4 -> v5:0 (entra); S={v5}
remove v5 -> v6:0 (entra), v7:1; S={v6}
remove v6 -> v7:0 (entra); S={v7}
remove v7 -> fim
```

**Ordem:** `v1, v2, v3, v4, v5, v6, v7`.

**Com `v7 → v1`:**

```
count = [v1:1, v2:0, v3:1, v4:2, v5:4, v6:2, v7:3]
S={v2}
remove v2 -> v3:0; v5:3; v6:1; S={v3}
remove v3 -> v4:1; v5:2; S={}
counts restantes: v1:1, v4:1, v5:2, v6:1, v7:3
Nenhum count 0 -> há ciclo (v1 -> v4 -> v5 -> v7 -> v1).
```

---

## Questão 4 — SCC

**1ª DFS:** `a 1/6, b 2/5, e 3/4, c 7/8, d 9/16, f 10/15, g 11/12, h 13/14`.

**`post` decrescente:** `d(16), f(15), h(14), g(12), c(8), a(6), b(5), e(4)`.

**`G^R`:**

```
a: []
b: [a,e,c,d]
c: [c,d]
d: [g]
e: [b,d,f]
f: [d,h]
g: [f]
h: [f]
```

**2ª DFS:**

- `d → g → f → h` → `{d,f,g,h}`;
- `c` → `{c}`;
- `a` → `{a}`;
- `b ↔ e` → `{b,e}`.

**SCCs:** `{d,f,g,h}`, `{c}`, `{a}`, `{b,e}`.

**Grafo das SCCs:**

```
{a} -> {b,e}
{c} -> {b,e}
{d,f,g,h} -> {b,e}, {c}
```

- Fontes: `{a}` e `{d,f,g,h}`.
- Sorvedouro: `{b,e}`.

---

## Questão 5 — Flood fill

**BFS a partir de `(1,3)`:**

```
Q=[(1,3)]
tira (1,3): (2,3), (1,2), (1,4) entram
tira (2,3): (3,3), (2,2) entram
tira (1,2): nada novo
tira (1,4): nada novo
tira (3,3): (3,2) entra
tira (2,2): nada novo
tira (3,2): fim
```

Ordem: `(1,3), (2,3), (1,2), (1,4), (3,3), (2,2), (3,2)`.

**DFS a partir de `(3,2)`:**

```
P=[(3,2)]
tira (3,2): empilha (2,2), (3,3)
tira (3,3): empilha (2,3)
tira (2,3): empilha (1,3)
tira (1,3): empilha (1,2), (1,4)
tira (1,4): nada
tira (1,2): nada
tira (2,2): fim
```

Ordem: `(3,2), (3,3), (2,3), (1,3), (1,4), (1,2), (2,2)`.

**Segunda mancha:** flood fill só alcança a **componente conexa** do pixel inicial; uma mancha separada, mesmo com a mesma cor, não tem aresta ligando à primeira.

---

## Questão 6 — Conceitual

1. A BFS explora por **camadas**; a primeira vez que descobre `t` é pelo caminho com o menor número de arestas. A DFS pode chegar por um caminho mais longo (ex.: `1-4-5` em vez de `1-5`).
2. Lista: `O(n+m)` para as duas. Matriz: `O(n²)`.
3. Porque uma reta fina de 45° “vazaria” pela diagonal, pintando do outro lado da reta; com 4 vizinhos isso não acontece.
4. Porque `G^R` inverte as arestas: uma SCC **fonte** de `G` vira **sorvedouro** em `G^R`; a DFS a partir do maior `post` não consegue sair dela, então cada árvore é uma SCC.
