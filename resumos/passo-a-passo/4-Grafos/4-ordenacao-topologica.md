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

---

## Outra forma: fila de zeros (sem tabela)

**Enunciado:** calcule os indegrees do DAG abaixo e faça a ordenação topológica usando o conjunto `S`. Mostre `count`, `S`, a ordem final e confira as arestas.

![DAG do exemplo de ordenação topológica](../../img/grafos/grafo-topologico.png)

```
V = {v1, v2, v3, v4, v5, v6, v7}

v1 → v4, v5, v7
v2 → v3, v5, v6
v3 → v4, v5
v4 → v5
v5 → v6, v7
v6 → v7
```

`count` inicial: `v1:0, v2:0, v3:1, v4:2, v5:4, v6:2, v7:3`

A mesma ordenação, só escrevendo a fila de zeros (`S`) a cada passo:

```
S = [v1, v2]                 count: v1:0 v2:0 v3:1 v4:2 v5:4 v6:2 v7:3

tira v1 -> v4:2→1, v5:4→3, v7:3→2
S = [v2]

tira v2 -> v3:1→0, v5:3→2, v6:2→1
S = [v3]

tira v3 -> v4:1→0, v5:2→1
S = [v4]

tira v4 -> v5:1→0
S = [v5]

tira v5 -> v6:1→0, v7:2→1
S = [v6]

tira v6 -> v7:1→0
S = [v7]

tira v7 -> fim
S = []

ordem: v1, v2, v3, v4, v5, v6, v7
```

**Leitura:**

- `S` é a fila dos vértices com `count = 0` (o professor chama de conjunto de candidatos).
- `tira u` = coloca `u` na ordem e apaga `u`; para cada vizinho, `count--`.
- Quando um `count` vira 0, o vértice entra no **fim** de `S`.
- Se `S` esvaziar e ainda sobrar vértice, há **ciclo**.

---

## Outra forma: DFS + término

**Enunciado:** faça uma DFS no DAG abaixo e use os tempos de término para obter a ordem topológica. Mostre `d/f`, a ordem de término e a ordem final.

![DAG do exemplo de ordenação topológica](../../img/grafos/grafo-topologico.png)

```
V = {v1, v2, v3, v4, v5, v6, v7}

v1 → v4, v5, v7
v2 → v3, v5, v6
v3 → v4, v5
v4 → v5
v5 → v6, v7
v6 → v7
```

```
DFS(G):

↓ v1 (d=1)
  ↓ v4 (d=2)
    ↓ v5 (d=3)
      ↓ v6 (d=4)
        ↓ v7 (d=5)
        ↑ v7 (f=6)
      ↑ v6 (f=7)
    ↑ v5 (f=8)
  ↑ v4 (f=9)
↑ v1 (f=10)

↓ v2 (d=11)
  ↓ v3 (d=12)
  ↑ v3 (f=13)
↑ v2 (f=14)
```

**Ordem de término (`f`):** `v7(6), v6(7), v5(8), v4(9), v1(10), v3(13), v2(14)`.

Empilhando no término:

```
pilha: v7, v6, v5, v4, v1, v3, v2
```

Desempilhando:

```
v2, v3, v1, v4, v5, v6, v7
```

**Ordem topológica:** `v2, v3, v1, v4, v5, v6, v7`.

**Conferência:** `v2` antes de `v3,v5,v6`; `v3` antes de `v4,v5`; `v1` antes de `v4,v5,v7`; `v4` antes de `v5`; `v5` antes de `v6,v7`; `v6` antes de `v7`. ✓

**Leitura:**

- Faça a DFS; quando um vértice **termina**, empilhe ele (ou anote `f`).
- No fim, desempilhe (ou ordene por `f` decrescente). Essa é a ordem topológica.
- Se a DFS encontrar um vizinho **cinza** (aresta de retorno), há **ciclo** e não existe ordem topológica.
- A ordem não é única; outra DFS pode gerar outra ordem válida, como `v1, v2, v3, ...`.
- Custo: `O(V+E)`.
