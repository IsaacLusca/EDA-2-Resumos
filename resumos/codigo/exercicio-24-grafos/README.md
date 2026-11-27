# Exercício 24 — Grafos (traço à mão)

**Objetivo:** treinar o formato da prova: **sem codar**, mostrar o fluxo completo dos algoritmos de grafos.

## Parte 1 — BFS e DFS

Use o grafo do material (`material-base/4-Grafos/graphs.pdf`, slides 24–51):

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

1. Faça a BFS a partir de `1`: mostre fila, visitados, camadas e árvore.
2. Faça a DFS a partir de `1`: mostre pilha, `d/f`, árvore e arestas de retorno.
3. Repita os dois começando em `4` e em `2` e compare as árvores.

## Parte 2 — Flood fill

Grade `5 × 7` (5 linhas, 7 colunas), mancha:

```
(1,2), (1,3), (1,4), (2,2), (2,3), (3,2), (3,3)
```

1. Pinte a mancha com BFS a partir de `(1,3)`, mostrando a fila e a ordem dos pixels.
2. Pinte com DFS a partir de `(3,2)`, mostrando a pilha.
3. Desenhe uma segunda mancha separada e explique por que ela não é pintada.

## Parte 3 — SCC

Use o grafo a–h do PDF (slides 100–116):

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

1. Faça a 1ª DFS e mostre `d/f`.
2. Ordene por `post` decrescente.
3. Construa `G^R` e faça a 2ª DFS; mostre as SCCs.
4. Desenhe o grafo das SCCs e identifique fontes e sorvedouros.

## Parte 4 — Ordenação topológica

Use o DAG v1–v7 do PDF (slides 87–99):

```
v1 → v4, v5, v7
v2 → v3, v5, v6
v3 → v4, v5
v4 → v5
v5 → v6, v7
v6 → v7
```

1. Calcule os indegrees e faça a ordenação topológica com fila.
2. Repita começando a fila por `v2` e mostre outra ordem válida.
3. Acrescente `v7 → v1` e mostre em que ponto o algoritmo detecta o ciclo.

> **Não implemente código aqui.** O foco é o traço à mão, como na prova.
