# Ordenação topológica — passo a passo

> **Questões de prova:** [`6-simulado-grafos.md`](6-simulado-grafos.md) (5 questões de traço + 1 conceitual).
> **Versão enxuta:** [`6.1-grafos-enxuto.md`](6.1-grafos-enxuto.md).
> **Teoria:** [`10-Grafos.md`](../../10-Grafos.md).

## A ideia em uma frase

**Topológica = escolher quem tem `count = 0`.** `count[v]` é o número de setas que **chegam** em `v`. Apague o nó, diminua o `count` dos vizinhos e repita.

## Exercício (DAG do professor)

**Enunciado:** calcule os indegrees do DAG abaixo e faça a ordenação topológica usando o conjunto `S` de candidatos. Mostre `count`, `S`, a ordem final e confira as arestas.

```
V = {v1, v2, v3, v4, v5, v6, v7}

v1 → v4, v5, v7
v2 → v3, v5, v6
v3 → v4, v5
v4 → v5
v5 → v6, v7
v6 → v7
```

![DAG do exemplo de ordenação topológica](../../img/grafos/grafo-topologico.png)

`count` inicial:

| v1 | v2 | v3 | v4 | v5 | v6 | v7 |
|---|---|---|---|---|---|---|
| 0 | 0 | 1 | 2 | 4 | 2 | 3 |

> **Atenção:** `v4` só aponta para `v5`; **não existe** `v4 → v7`. O `v7` recebe de `v1`, `v5` e `v6`.

## Receita

1. Calcule `count[v]` = número de setas que **chegam** em `v`.
2. `S` = vértices com `count = 0`.
3. Escolha um `u` de `S`, coloque na ordem e **apague** `u`: para cada vizinho `v`, `count[v]--`; se virar 0, coloque `v` em `S`.
4. Repita até `S` esvaziar.
5. Se ainda sobrar vértice, há **ciclo** (não é DAG).

## Traço

| passo | `S` antes | escolhe | atualiza | `S` depois | ordem |
|---|---|---|---|---|---|
| 1 | v1,v2 | v1 | v4:2→1, v5:4→3, v7:3→2 | v2 | v1 |
| 2 | v2 | v2 | v3:1→0, v5:3→2, v6:2→1 | v3 | v1,v2 |
| 3 | v3 | v3 | v4:1→0, v5:2→1 | v4 | v1,v2,v3 |
| 4 | v4 | v4 | v5:1→0 | v5 | v1,v2,v3,v4 |
| 5 | v5 | v5 | v6:1→0, v7:2→1 | v6 | v1,v2,v3,v4,v5 |
| 6 | v6 | v6 | v7:1→0 | v7 | v1,v2,v3,v4,v5,v6 |
| 7 | v7 | v7 | — | — | v1,v2,v3,v4,v5,v6,v7 |

## Resposta

- **Ordem:** `v1, v2, v3, v4, v5, v6, v7`.
- **Conferência:** toda aresta aponta “para a direita”:
  - `v1` antes de `v4, v5, v7` ✓
  - `v2` antes de `v3, v5, v6` ✓
  - `v3` antes de `v4, v5` ✓
  - `v4` antes de `v5` ✓
  - `v5` antes de `v6, v7` ✓
  - `v6` antes de `v7` ✓

![Ordem topológica final e o mesmo DAG](../../img/grafos/grafo-topologico-final.png)

> **A ordem não é única.** Se você escolher `v2` antes de `v1`, uma ordem válida é `v2, v1, v3, v4, v5, v6, v7`.

## Se pedir

- **Ciclo:** acrescente `v7 → v1`. Agora `count[v1]=1`; `S={v2}`. Depois de `v2` e `v3`, `S` fica vazio e ainda sobram vértices com `count > 0` → **há ciclo**.
- **Versão com vetor:** em vez de `S`, varra `count` e pegue o **menor**. Se o menor for `> 0`, pare (ciclo). Custo `O(n²+m)`.
- **Versão com `S`:** pegue o primeiro de `S`; custo `O(n+m)`.
- **Vocabulário do professor:** “vetor de contadores”, “grau” (= setas que chegam), “conjunto `S`/candidatos”, “apagar o nó”.
