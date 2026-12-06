# Prova 2 — Grafos (simulado)

> **Versão enxuta:** [`6.1-grafos-enxuto.md`](6.1-grafos-enxuto.md) — receita + traço mínimo de cada algoritmo, sem excesso de figuras.

> **Formato:** 5 questões de traço à mão + 1 conceitual, no estilo da prova (sem código). O **gabarito** está no fim.
>
> **Convenções:** `Q` = fila da BFS; `↓`/`↑` = chamada/retorno da DFS; `d/f` = tempos de descoberta/término; `post` = `f`.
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

![Grafo do BFS/DFS](../../img/grafos/grafo-bfs-dfs.png)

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
1. as chamadas abertas (setas `↓`/`↑`);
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

![DAG do exemplo](../../img/grafos/grafo-topologico.png)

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

![Grafo dirigido do exemplo de SCC](../../img/grafos/grafo-scc.png)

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

![Grade 7×5 do flood fill](../../img/grafos/flood-fill-grade.png)

1. Faça o flood fill com **BFS** a partir de `(1,3)`, usando vizinhos **cima, baixo, esquerda, direita**. Mostre a fila e a ordem dos pixels pintados.
2. Faça com **DFS** a partir de `(3,2)`. Mostre as chamadas (pilha) e a ordem.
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

| passo | `u` | `Adj[u]` | entra | `Q` depois | ordem |
|---|---|---|---|---|---|
| 1 | 4 | 1,5,2 | 1,5,2 | `[1,5,2]` | 4 |
| 2 | 1 | 4,5,2 | — | `[5,2]` | 4,1 |
| 3 | 5 | 1,4 | — | `[2]` | 4,1,5 |
| 4 | 2 | 1,4,6 | 6 | `[6]` | 4,1,5,2 |
| 5 | 6 | 2 | — | `[]` | 4,1,5,2,6 |
| 6 | 3 | 7 | 7 | `[7]` | 4,1,5,2,6,3 |
| 7 | 7 | 3 | — | `[]` | 4,1,5,2,6,3,7 |

**Resposta:**

- **Ordem:** `4, 1, 5, 2, 6, 3, 7`.
- **Camadas:** `L0={4}`, `L1={1,5,2}`, `L2={6}`; segunda componente `L0={3}`, `L1={7}`.
- **Árvore:** `4-1, 4-5, 4-2, 2-6, 3-7`.
- **Não-árvore:** `1-5, 1-2` (ligam vértices da mesma camada).
- **Distâncias de 4:** `d(4)=0`, `d(1)=d(5)=d(2)=1`, `d(6)=2`; `3` e `7` são de outra componente.

---

## Questão 2 — DFS a partir de 2

```
DFS(G)
  ↓ DFS.Visit(G,2)      visita 2; Adj[2]=[1,4,6]
    ↓ DFS.Visit(G,1)      visita 1; Adj[1]=[4,5,2]
      ↓ DFS.Visit(G,4)      visita 4; Adj[4]=[1,5,2]
        ↓ DFS.Visit(G,5)      visita 5; Adj[5]=[1,4] -> 1,4 já visitados
        ↑ volta de 5
      ↑ volta de 4
    ↑ volta de 1
    ↓ DFS.Visit(G,6)      visita 6; Adj[6]=[2] -> visitado
    ↑ volta de 6
  ↑ volta de 2

  (for externo) 3
  ↓ DFS.Visit(G,3)      visita 3; Adj[3]=[7]
    ↓ DFS.Visit(G,7)      visita 7; Adj[7]=[3] -> visitado
    ↑ volta de 7
  ↑ volta de 3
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

- **Árvore:** `2-1, 1-4, 4-5, 2-6, 3-7`.
- **Não utilizadas:** `1-5` e `2-4`.
- **Componentes:** `{1,2,4,5,6}` e `{3,7}`.
- **Ordem:** `2, 1, 4, 5, 6, 3, 7`.
- **Pilha:** `[2] → [2,1] → [2,1,4] → [2,1,4,5] → [2,1,4] → [2,1] → [2] → [2,6] → [2] → [] → [3] → [3,7] → [3] → []`.

---

## Questão 3 — Ordenação topológica

**`count` inicial:**

| v1 | v2 | v3 | v4 | v5 | v6 | v7 |
|---|---|---|---|---|---|---|
| 0 | 0 | 1 | 2 | 4 | 2 | 3 |

| passo | `S` antes | escolhe | atualiza | `S` depois | ordem |
|---|---|---|---|---|---|
| 1 | v1,v2 | v1 | v4:2→1, v5:4→3, v7:3→2 | v2 | v1 |
| 2 | v2 | v2 | v3:1→0, v5:3→2, v6:2→1 | v3 | v1,v2 |
| 3 | v3 | v3 | v4:1→0, v5:2→1 | v4 | v1,v2,v3 |
| 4 | v4 | v4 | v5:1→0 | v5 | v1,v2,v3,v4 |
| 5 | v5 | v5 | v6:1→0, v7:2→1 | v6 | v1,v2,v3,v4,v5 |
| 6 | v6 | v6 | v7:1→0 | v7 | v1,v2,v3,v4,v5,v6 |
| 7 | v7 | v7 | — | — | v1,v2,v3,v4,v5,v6,v7 |

**Ordem:** `v1, v2, v3, v4, v5, v6, v7`.

**Com `v7 → v1`:** `count[v1]` vira `1`, e `S={v2}`. Depois de remover `v2` e `v3`, `S` fica vazio e ainda sobram vértices com `count > 0` (`v1:1, v4:1, v5:2, v6:1, v7:3`) → **há ciclo** (`v1 → v4 → v5 → v7 → v1`).

---

## Questão 4 — SCC

**1ª DFS em `G`:**

```
a(1) → b(2) → e(3) → b: retorno
fecha e(4), b(5), a(6)

c(7) → c: retorno; c→b: cross
fecha c(8)

d(9) → b,c,e: cross; d→f(10)
  f→g(11) → d: retorno; fecha g(12)
  f→h(13) → f: retorno; fecha h(14)
  f→e: cross; fecha f(15)
fecha d(16)
```

- **Árvore:** `a-b, b-e, d-f, f-g, f-h`.
- **Retorno:** `e-b, c-c, g-d, h-f`.
- **Cross:** `c-b, d-b, d-c, d-e, f-e`.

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

- `d → g → f → h` → `{d,g,f,h}`;
- `c` → `{c}`;
- `a` → `{a}`;
- `b ↔ e` → `{b,e}`.

**SCCs:** `{d,g,f,h}`, `{c}`, `{a}`, `{b,e}`.

**Grafo das SCCs:**

```
{a} -> {b,e}
{c} -> {b,e}
{d,g,f,h} -> {b,e}, {c}
```

- Fontes: `{a}` e `{d,g,f,h}`.
- Sorvedouro: `{b,e}`.

---

## Questão 5 — Flood fill

**BFS a partir de `(1,3)`:**

| passo | `u` | `Adj[u]` | entra | `Q` depois | ordem |
|---|---|---|---|---|---|
| 1 | (1,3) | (0,3)#, (2,3)., (1,2)., (1,4). | (2,3), (1,2), (1,4) | `[(2,3),(1,2),(1,4)]` | (1,3) |
| 2 | (2,3) | (1,3)B, (3,3)., (2,2)., (2,4)# | (3,3), (2,2) | `[(1,2),(1,4),(3,3),(2,2)]` | (1,3),(2,3) |
| 3 | (1,2) | (0,2)#, (2,2) já na fila, (1,1)#, (1,3)B | — | `[(1,4),(3,3),(2,2)]` | (1,3),(2,3),(1,2) |
| 4 | (1,4) | (0,4)#, (2,4)#, (1,3)B, (1,5)# | — | `[(3,3),(2,2)]` | (1,3),(2,3),(1,2),(1,4) |
| 5 | (3,3) | (2,3)B, (4,3)#, (3,2)., (3,4)# | (3,2) | `[(2,2),(3,2)]` | (1,3),(2,3),(1,2),(1,4),(3,3) |
| 6 | (2,2) | (1,2)B, (3,2) já na fila, (2,1)#, (2,3)B | — | `[(3,2)]` | (1,3),(2,3),(1,2),(1,4),(3,3),(2,2) |
| 7 | (3,2) | (2,2)B, (4,2)#, (3,1)#, (3,3)B | — | `[]` | (1,3),(2,3),(1,2),(1,4),(3,3),(2,2),(3,2) |

**Ordem BFS:** `(1,3), (2,3), (1,2), (1,4), (3,3), (2,2), (3,2)`.

**DFS a partir de `(3,2)` (recursiva):**

```
FloodFill(3,2)      pinta (3,2)
  ↓ FloodFill(2,2)      pinta (2,2)
    ↓ FloodFill(1,2)      pinta (1,2)
      ↓ FloodFill(1,3)      pinta (1,3)
        ↓ FloodFill(2,3)      pinta (2,3)
          ↓ FloodFill(3,3)      pinta (3,3)
          ↑ volta de (3,3)
        ↑ volta de (2,3)
        ↓ FloodFill(1,4)      pinta (1,4)
        ↑ volta de (1,4)
      ↑ volta de (1,3)
    ↑ volta de (1,2)
  ↑ volta de (2,2)
↑ volta de (3,2)
```

**Ordem DFS:** `(3,2), (2,2), (1,2), (1,3), (2,3), (3,3), (1,4)`.

**Segunda mancha:** flood fill só alcança a **componente conexa** do pixel inicial; uma mancha separada, mesmo com a mesma cor, não tem aresta ligando à primeira.

---

## Questão 6 — Conceitual

1. A BFS explora por **camadas**; a primeira vez que descobre `t` é pelo caminho com o menor número de arestas. A DFS pode chegar por um caminho mais longo (ex.: `1-4-5` em vez de `1-5`).
2. Lista: `O(n+m)` para as duas. Matriz: `O(n²)`.
3. Porque uma reta fina de 45° “vazaria” pela diagonal, pintando do outro lado da reta; com 4 vizinhos isso não acontece.
4. Porque `G^R` inverte as arestas: uma SCC **fonte** de `G` vira **sorvedouro** em `G^R`; a DFS a partir do maior `post` não consegue sair dela, então cada árvore é uma SCC.
