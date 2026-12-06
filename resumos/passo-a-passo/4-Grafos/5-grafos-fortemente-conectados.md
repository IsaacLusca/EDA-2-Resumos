# SCC (Kosaraju) — passo a passo

> **Questões de prova:** [`6-simulado-grafos.md`](6-simulado-grafos.md) (5 questões de traço + 1 conceitual).
> **Versão enxuta:** [`6.1-grafos-enxuto.md`](6.1-grafos-enxuto.md).
> **Teoria:** [`10-Grafos.md`](../../10-Grafos.md).
>
> **Origem:** o exemplo `a–h` é do slide “Example: computing SCC”. A Aula 08 **não traça** Kosaraju; ela cobre conectividade forte e a construção de `G^R`.

## A ideia em uma frase

**SCC = duas DFS.** A primeira calcula o tempo de término `post`; a segunda, no grafo **reverso** e na ordem **decrescente** de `post`, encontra uma SCC por árvore.

## Exercício (grafo `a–h` do slide)

**Enunciado:** no grafo abaixo, faça a 1ª DFS e mostre `d/f`, a ordem decrescente de `post`, o grafo reverso `G^R`, a 2ª DFS e as SCCs. Se pedirem, desenhe o grafo das SCCs.

```
V = {a, b, c, d, e, f, g, h}

E:
a → b
b → e
e → b
c → c
c → b
d → b, c, e, f
f → g, h, e
g → d
h → f

Adj:
a: [b]
b: [e]
c: [c, b]
d: [b, c, e, f]
e: [b]
f: [g, h, e]
g: [d]
h: [f]
```

![Grafo dirigido do exemplo de SCC](../../img/grafos/grafo-scc.png)

## Receita

1. Faça a **1ª DFS** em `G` e anote `d[v]` e `f[v]`.
2. Ordene os vértices por `f` (ou `post`) **decrescente**.
3. Inverta as arestas: para cada `u → v`, crie `v → u` em `G^R`.
4. Faça a **2ª DFS** em `G^R`, começando na ordem do passo 2.
5. **Cada árvore** da 2ª DFS é uma **SCC**.

## Traço

### 1ª DFS em `G`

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

| vértice | d | f |
|---|---|---|
| a | 1 | 6 |
| b | 2 | 5 |
| e | 3 | 4 |
| c | 7 | 8 |
| d | 9 | 16 |
| f | 10 | 15 |
| g | 11 | 12 |
| h | 13 | 14 |

![Tempos de descoberta e término no exemplo de SCC](../../img/grafos/grafo-scc-tempos.png)

- **Árvore:** `a-b, b-e, d-f, f-g, f-h`.
- **Retorno:** `e-b, c-c, g-d, h-f`.
- **Cross:** `c-b, d-b, d-c, d-e, f-e`.

**`post` decrescente:** `d(16), f(15), h(14), g(12), c(8), a(6), b(5), e(4)`.

### `G^R`

```
a: []
b: [a, e, c, d]
c: [c, d]
d: [g]
e: [b, d, f]
f: [d, h]
g: [f]
h: [f]
```

### 2ª DFS em `G^R`

```
d → g → f → h   -> {d,g,f,h}
c               -> {c}
a               -> {a}
b → e           -> {b, e}
```

## Resposta

- **SCCs:** `{d,g,f,h}`, `{c}`, `{a}`, `{b,e}`.
- **Grafo das SCCs (`G~`):**

```
{a}       → {b,e}
{c}       → {b,e}
{d,g,f,h} → {b,e}, {c}
```

- **Fontes:** `{a}` e `{d,g,f,h}` (ninguém entra nelas).
- **Sorvedouro:** `{b,e}` (ninguém sai dela).
- `G~` é um **DAG**.

## Se pedir

- **Teste de conectividade forte:** escolha `s`; faça BFS/DFS em `G` e em `G^R` a partir de `s`. Se as duas alcançam todos, o grafo é fortemente conectado.

  Exemplo da aula (5 nós): no grafo “conexo”, as duas buscas dão `5/5`; no grafo que “engana” (`A→C` no lugar de `C→A`), a busca em `G` dá `5/5`, mas a busca em `G^R` para em `A` (`1/5`) → **não** é fortemente conectado.

- **Erros comuns:** usar `post` crescente; esquecer de inverter as arestas; achar que a ordem das SCCs é única; confundir SCC com componente conexa do grafo não dirigido.

---

## Outra forma: DFS com setas (sem tabela)

**Enunciado:** no grafo abaixo, faça a 1ª DFS e mostre `d/f`, a ordem decrescente de `post`, o grafo reverso `G^R`, a 2ª DFS e as SCCs.

![Grafo dirigido do exemplo de SCC](../../img/grafos/grafo-scc.png)

```
V = {a, b, c, d, e, f, g, h}

E:
a → b
b → e
e → b
c → c
c → b
d → b, c, e, f
f → g, h, e
g → d
h → f

Adj:
a: [b]
b: [e]
c: [c, b]
d: [b, c, e, f]
e: [b]
f: [g, h, e]
g: [d]
h: [f]
```

A mesma SCC, com os tempos `d/f` anotados direto nas chamadas:

```
1ª DFS em G

↓ a (d=1)
  ↓ b (d=2)
    ↓ e (d=3)
      e→b: retorno
    ↑ e (f=4)
  ↑ b (f=5)
↑ a (f=6)

↓ c (d=7)
  c→c: retorno
  c→b: cross
↑ c (f=8)

↓ d (d=9)
  d→b,c,e: cross
  ↓ f (d=10)
    ↓ g (d=11)
      g→d: retorno
    ↑ g (f=12)
    ↓ h (d=13)
      h→f: retorno
    ↑ h (f=14)
    f→e: cross
  ↑ f (f=15)
↑ d (f=16)

post decrescente: d(16), f(15), h(14), g(12), c(8), a(6), b(5), e(4)
```

```
G^R:
a: []
b: [a,e,c,d]
c: [c,d]
d: [g]
e: [b,d,f]
f: [d,h]
g: [f]
h: [f]
```

```
2ª DFS em G^R

↓ d
  ↓ g
    ↓ f
      f→d: visitado
      ↓ h
        h→f: visitado
      ↑ h
    ↑ f
  ↑ g
↑ d          -> {d,g,f,h}

↓ c
  c→c,d: visitados
↑ c          -> {c}

↓ a
  a: sem saídas
↑ a          -> {a}

↓ b
  b→a: visitado
  ↓ e
    e→b: retorno
    e→d,f: visitados
  ↑ e
↑ b          -> {b,e}
```

**SCCs:** `{d,g,f,h}`, `{c}`, `{a}`, `{b,e}`.
