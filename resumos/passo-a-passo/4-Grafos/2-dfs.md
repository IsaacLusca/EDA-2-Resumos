# DFS — passo a passo

> **Questões de prova:** [`6-simulado-grafos.md`](6-simulado-grafos.md) (5 questões de traço + 1 conceitual).
> **Versão enxuta:** [`6.1-grafos-enxuto.md`](6.1-grafos-enxuto.md).
> **Teoria:** [`10-Grafos.md`](../../10-Grafos.md).

## A ideia em uma frase

**DFS = pilha.** Você entra em um vértice, vai o mais fundo que puder, e só volta (**backtracking**) quando não tem mais vizinho novo. No traço, `↓` é a chamada que entra e `↑` é o retorno que fecha.

## Exercício 1 (o da aula)

**Enunciado:** no grafo abaixo, faça a DFS a partir de `1`. Mostre as chamadas (pilha/lista de acesso), a ordem de visita, a árvore DFS, as arestas não utilizadas e a floresta.

> **Fonte:** slide `EDA2/grafos.pdf`, página 43.

```
V = {1, 2, 3, 4, 5, 6, 7}
E = {1-4, 1-5, 1-2, 4-2, 4-5, 2-6, 3-7}

Adj[1] = [4, 5, 2]
Adj[2] = [1, 4, 6]
Adj[3] = [7]
Adj[4] = [1, 5, 2]
Adj[5] = [1, 4]
Adj[6] = [2]
Adj[7] = [3]
```

![Grafo do exemplo de DFS](../../img/grafos/grafo-bfs-dfs.png)

**DFS a partir de 1.**

## Receita

1. Escreva `Adj`.
2. `DFS(G)` percorre os vértices; se não visitado, chama `DFS.Visit(G,u)` (o `DFS-Visit` do PDF/Cormen).
3. `DFS.Visit(G,u)`: visita `u`; para cada `v` em `Adj[u]` ainda não visitado, chama `DFS.Visit(G,v)`. Quando a chamada de `v` **volta** (**backtracking**), você continua no próximo vizinho de `u`.
4. A **ordem** é a ordem de visita; a **árvore** é a aresta de quem chamou para quem foi chamado.
5. O que não é árvore é **não utilizada** (no não dirigido, aresta de retorno).
6. O `for` externo reinicia em **qualquer** vértice não visitado (o professor diz “aleatoriamente”): cada reinício é uma nova árvore.

## Traço

```
DFS(G)
  ↓ DFS.Visit(G,1)      visita 1; Adj[1]=[4,5,2]
    ↓ DFS.Visit(G,4)      visita 4; Adj[4]=[1,5,2]
      ↓ DFS.Visit(G,5)      visita 5; Adj[5]=[1,4] -> 1,4 já visitados
      ↑ volta de 5
      ↓ DFS.Visit(G,2)      visita 2; Adj[2]=[1,4,6]
        ↓ DFS.Visit(G,6)      visita 6; Adj[6]=[2] -> visitado
        ↑ volta de 6
      ↑ volta de 2
    ↑ volta de 4
  ↑ volta de 1

  (for externo) 3
  ↓ DFS.Visit(G,3)      visita 3; Adj[3]=[7]
    ↓ DFS.Visit(G,7)      visita 7; Adj[7]=[3] -> visitado
    ↑ volta de 7
  ↑ volta de 3
```

## Resposta

- **Ordem:** `1, 4, 5, 2, 6, 3, 7`
- **Árvore:** `1-4, 4-5, 4-2, 2-6, 3-7`
- **Não utilizadas:** `1-5, 1-2`
- **Floresta:** `{1,4,5,2,6}`, `{3,7}`
- **Pilha (sequência de chamadas / lista de acesso):** `[1] → [1,4] → [1,4,5] → [1,4] → [1,4,2] → [1,4,2,6] → [1,4,2] → [1,4] → [1] → [] → [3] → [3,7] → [3] → []`

## Exercício 2 (o do quadro)

**Enunciado:** no grafo dirigido do quadro, faça a DFS a partir de `1`. Mostre as chamadas, a ordem, a árvore e as arestas não utilizadas.

Grafo **dirigido**:

```
1 → 4
2 → 6
3 → (nada)
4 → 5 → 2
5 → (nada)
6 → (nada)
7 → 3
```

![Grafo do quadro: 1→4, 4→5, 4→2, 2→6, 7→3](../../img/grafos/grafo-dfs-quadro.svg)

**DFS a partir de 1.**

## Traço

```
DFS(G)
  ↓ DFS.Visit(G,1)      visita 1; Adj[1]=[4]
    ↓ DFS.Visit(G,4)      visita 4; Adj[4]=[5,2]
      ↓ DFS.Visit(G,5)      visita 5; Adj[5]=[]
      ↑ volta de 5
      ↓ DFS.Visit(G,2)      visita 2; Adj[2]=[6]
        ↓ DFS.Visit(G,6)      visita 6; Adj[6]=[]
        ↑ volta de 6
      ↑ volta de 2
    ↑ volta de 4
  ↑ volta de 1

  (for externo) 3
  ↓ DFS.Visit(G,3)      visita 3; Adj[3]=[]
  ↑ volta de 3

  (for externo) 7
  ↓ DFS.Visit(G,7)      visita 7; Adj[7]=[3] (já visitado)
  ↑ volta de 7
```

## Resposta

- **Ordem:** `1, 4, 5, 2, 6, 3, 7`
- **Árvore:** `1-4, 4-5, 4-2, 2-6`; `3` e `7` são raízes separadas
- **Não utilizada:** `7-3` (o `3` já tinha sido visitado)
- **Floresta:** `{1,4,5,2,6}`, `{3}`, `{7}`
- **Pilha (sequência de chamadas / lista de acesso):** `[1] → [1,4] → [1,4,5] → [1,4] → [1,4,2] → [1,4,2,6] → [1,4,2] → [1,4] → [1] → [] → [3] → [] → [7] → []`

## Se pedir

- **O que a prova pode pedir:** a sequência de chamadas/pilha (`P`), a árvore DFS, a lista de adjacência, a ordem de visita e as arestas não utilizadas.
- **Arestas descartadas:** todas são **verticais** (ligam a um ancestral). Um vértice visitado antes **não** é necessariamente ancestral; pode estar em outro ramo.
- **Complexidade:** o tamanho da lista de um nó é o **grau** dele; somando, são `2m` entradas no não dirigido. Lista `O(n+m)`; matriz `O(n²)`.
- **Uso prático:** um robô explorando um terreno desconhecido: mergulha, marca o caminho e volta (backtracking) quando não há saída.

**Se pedir `d/f`:** para o grafo do Exercício 1:

| vértice | d | f |
|---|---|---|
| 1 | 1 | 10 |
| 4 | 2 | 9 |
| 5 | 3 | 4 |
| 2 | 5 | 8 |
| 6 | 6 | 7 |
| 3 | 11 | 14 |
| 7 | 12 | 13 |

> Use `d/f` só se o enunciado pedir (SCC/CLRS). No slide da aula, mostre só ordem/árvore/arestas não utilizadas.
