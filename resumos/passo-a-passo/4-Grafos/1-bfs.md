# BFS — passo a passo

> **Questões de prova:** [`6-simulado-grafos.md`](6-simulado-grafos.md) (5 questões de traço + 1 conceitual).
> **Versão enxuta:** [`6.1-grafos-enxuto.md`](6.1-grafos-enxuto.md).
> **Teoria:** [`10-Grafos.md`](../../10-Grafos.md).

## A ideia em uma frase

**BFS = fila.** Você tira o **primeiro** da fila, olha os vizinhos dele e coloca os vizinhos **novos** no **fim**. A ordem de saída da fila é a ordem de visita; a distância até a origem é a camada.

## Exercício 1 (o do professor)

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

**BFS a partir de 1.**

## Receita

1. Escreva `Adj` (rascunho).
2. `Q = [1]`, `visitado = {1}`, `d[1] = 0`, `pai[1] = nil`.
3. Enquanto `Q` não estiver vazia:
   - retire `u` do **início** e anote `u` na ordem;
   - para cada `v` em `Adj[u]`: se `v` não foi visitado, marque, `pai[v] = u`, `d[v] = d[u]+1`, coloque `v` no **fim** da fila.
4. Se ainda houver vértice não visitado, reinicie nele (floresta).

> **Marque ao enfileirar**, não ao retirar. Assim o vértice não entra duas vezes na fila.

## Traço

| passo | `u` | `Adj[u]` | entra | `Q` depois | ordem |
|---|---|---|---|---|---|
| 1 | 1 | 4,5,2 | 4,5,2 | `[4,5,2]` | 1 |
| 2 | 4 | 1,5,2 | — | `[5,2]` | 1,4 |
| 3 | 5 | 1,4 | — | `[2]` | 1,4,5 |
| 4 | 2 | 1,4,6 | 6 | `[6]` | 1,4,5,2 |
| 5 | 6 | 2 | — | `[]` | 1,4,5,2,6 |
| 6 | 3 | 7 | 7 | `[7]` | 1,4,5,2,6,3 |
| 7 | 7 | 3 | — | `[]` | 1,4,5,2,6,3,7 |

## Resposta

- **Ordem:** `1, 4, 5, 2, 6, 3, 7`
- **Camadas:** `L0={1}`, `L1={4,5,2}`, `L2={6}`; depois `L0={3}`, `L1={7}`
- **Árvore:** `1-4, 1-5, 1-2, 2-6, 3-7`
- **Não utilizadas:** `4-5, 4-2` (ligam vértices da mesma camada)
- **Distâncias de 1:** `d(1)=0`, `d(4)=d(5)=d(2)=1`, `d(6)=2`; `3` e `7` estão em outra componente.
- **Floresta:** 2 árvores (raízes `1` e `3`).

## Exercício 2 (variação: início 4)

**BFS a partir de 4.**

## Traço

| passo | `u` | `Adj[u]` | entra | `Q` depois | ordem |
|---|---|---|---|---|---|
| 1 | 4 | 1,5,2 | 1,5,2 | `[1,5,2]` | 4 |
| 2 | 1 | 4,5,2 | — | `[5,2]` | 4,1 |
| 3 | 5 | 1,4 | — | `[2]` | 4,1,5 |
| 4 | 2 | 1,4,6 | 6 | `[6]` | 4,1,5,2 |
| 5 | 6 | 2 | — | `[]` | 4,1,5,2,6 |
| 6 | 3 | 7 | 7 | `[7]` | 4,1,5,2,6,3 |
| 7 | 7 | 3 | — | `[]` | 4,1,5,2,6,3,7 |

## Resposta

- **Ordem:** `4, 1, 5, 2, 6, 3, 7`
- **Camadas:** `L0={4}`, `L1={1,5,2}`, `L2={6}`
- **Árvore:** `4-1, 4-5, 4-2, 2-6, 3-7`
- **Não utilizadas:** `1-5, 1-2`

## Se pedir

- **`BFS(G)` × `BFS(G,s)` × `BFS(G,s,t)`:** a primeira reinicia e gera a floresta; a segunda para na componente de `s`; a terceira para quando **descobre** `t`.
- **Complexidade:** lista `O(V+E)`; matriz `O(V²)`.
- **Cores da aula:** vértice visitado = bege; aresta de árvore = vermelha; aresta descartada = amarela.
- **Outra ordem de `Adj`:** muda a árvore, não as camadas.
