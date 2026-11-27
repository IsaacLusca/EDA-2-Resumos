# Grafos fortemente conectados (SCC) — passo a passo

> **Origem deste traço:** o exemplo completo (a–h, tempos `1/6 … 13/14`, segunda DFS e SCCs) é do **slide** "Example: computing SCC" (PDF pp. 114–116). **A Aula 08 não traça SCC/Kosaraju**: ela cobre conectividade forte e a construção de `G^R`. A aula 07 não está no pacote de vídeos. O traço abaixo é fiel ao **slide**, não a uma resolução em vídeo.

**Como funciona:** uma **SCC** é um conjunto maximal de vértices que são **mutuamente alcançáveis** (de qualquer um chega-se a qualquer outro). O algoritmo de **Kosaraju** acha todas as SCCs com **duas DFS**:
1. DFS em `G` para calcular o tempo de término `post[v]` (ou `f[v]`);
2. inverter todas as arestas, obtendo `G^R`;
3. DFS em `G^R` na ordem **decrescente de `post`**;
4. **cada árvore** dessa segunda DFS é uma SCC.

**Fórmulas importantes:**
- **`pre(v)`/`d[v]`:** tempo de descoberta; **`post(v)`/`f[v]`:** tempo de término.
- **Ordem da segunda DFS:** `post` **decrescente** (o que terminou por último é visitado primeiro).
- **`G^R`:** para cada aresta `u → v` de `G`, crie `v → u`.
- **Cada árvore da 2ª DFS = uma SCC.**
- **Custo:** `O(n + m)` (duas DFS + inversão das arestas).
- **Grafo das SCCs (`G~`):** contraia cada SCC; `G~` é um **DAG**. SCC **fonte** não tem aresta entrando; SCC **sorvedouro** não tem aresta saindo.
- **Teste de conectividade forte:** escolha um `s`; faça DFS em `G` a partir de `s` e DFS em `G^R` a partir de `s`. Se as duas alcançam todos os vértices, `G` é fortemente conectado (`O(n + m)`).

**Convenção do traço:** `P` é a pilha da DFS; `d/f` são tempos. Arestas de árvore são `u-v`; as demais são classificadas como retorno (para ancestral), forward (para descendente já finalizado) ou cross (para outra subárvore).

### Teste de conectividade forte (o exemplo que a Aula 08 resolve)

A aula de conectividade usa **dois grafos de 5 nós** com a mesma forma:

- **Esquerda ("strongly connected"):** `A→B`, `C→A`, `A→D`, `B→D`, `B→E`, `E→D`, `D→C`.
- **Direita ("not strongly connected"):** igual, mas `C→A` vira **`A→C`**.

Com `s = A`:

| Busca | Grafo da esquerda | Grafo da direita |
|---|---|---|
| `BFS` em `G` | `L0={A}`, `L1={B,D}`, `L2={E,C}` → **5/5** | `L0={A}`, `L1={B,C,D}`, `L2={E}` → **5/5** |
| `BFS` em `G^R` | `L0={A}`, `L1={C}`, `L2={D}`, `L3={B,E}` → **5/5** | `L0={A}` e para → **1/5** |
| Veredito | **fortemente conectado** | **não** fortemente conectado |

> O grafo da direita engana: a BFS em `G` alcança todos, mas a BFS em `G^R` fica presa em `A`. É por isso que o teste exige **as duas buscas**.

---

## Montando `G^R` à mão (como o professor faz na Aula 08)

> O grafo `a–h` usado nesta seção está detalhado logo abaixo, em "Grafo do exemplo de SCC (a–h) — slide".

O professor mostra uma animação de **14 minutos** para construir `G^R` sem percorrer listas procurando posição:

1. Laço `i = n−1` até `0` (de baixo para cima: `h, g, f, e, d, c, b, a`).
2. Para cada `v` em `Adj(i)`, crie a aresta reversa `v → i`.
3. Insira `i` **na cabeça** de `Adj^R(v)` — `O(1)` com acesso por índice/hash.
4. Não mude a ordem das listas; ao final elas ficam em ordem alfabética.

**Traço da animação (12 arestas; sem `c→c` e sem `f→e`):**

| # | Nó | Aresta de `G` | Vira em `G^R` | Lista depois |
|---|---|---|---|---|
| 1 | h | h→f | f→h | f: [h] |
| 2 | g | g→d | d→g | d: [g] |
| 3 | f | f→g | g→f | g: [f] |
| 4 | f | f→h | h→f | h: [f] |
| 5 | e | e→b | b→e | b: [e] |
| 6 | d | d→b | b→d | b: [d, e] |
| 7 | d | d→c | c→d | c: [d] |
| 8 | d | d→e | e→d | e: [d] |
| 9 | d | d→f | f→d | f: [d, h] |
| 10 | c | c→b | b→c | b: [c, d, e] |
| 11 | b | b→e | e→b | e: [b, d] |
| 12 | a | a→b | b→a | b: [a, c, d, e] |

> **Atenção:** a animação usa **12 arestas** (sem o auto-laço `c→c` e sem `f→e`). O slide do SCC usa **14 arestas**; por isso o `G^R` da animação tem `c: [d]` e `e: [b,d]`, enquanto o do slide tem `c: [c,d]` e `e: [b,d,f]`. O algoritmo é o mesmo; só o grafo de exemplo muda.

---

## Grafo do exemplo de SCC (a–h) — slide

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

---

## 1ª DFS em `G` (calcula `post`)

O `for` externo percorre `a, b, c, d, e, f, g, h`; quando um vértice já foi visitado, pula.

```
Entra a (d=1)  P=[a]
  a → b (árvore)
    Entra b (d=2)  P=[a,b]
      b → e (árvore)
        Entra e (d=3)  P=[a,b,e]
          e → b: b está na pilha -> RETORNO
          Sai e (f=4)  P=[a,b]
      Sai b (f=5)  P=[a]
  Sai a (f=6)  P=[]

Próximo não visitado: c
Entra c (d=7)  P=[c]
  c → c: auto-laço -> RETORNO
  c → b: b já finalizado -> CROSS
  Sai c (f=8)  P=[]

Próximo não visitado: d
Entra d (d=9)  P=[d]
  d → b: b já finalizado -> CROSS
  d → c: c já finalizado -> CROSS
  d → e: e já finalizado -> CROSS
  d → f (árvore)
    Entra f (d=10)  P=[d,f]
      f → g (árvore)
        Entra g (d=11)  P=[d,f,g]
          g → d: d está na pilha -> RETORNO
          Sai g (f=12)  P=[d,f]
      f → h (árvore)
        Entra h (d=13)  P=[d,f,h]
          h → f: f está na pilha -> RETORNO
          Sai h (f=14)  P=[d,f]
      f → e: e já finalizado -> CROSS
      Sai f (f=15)  P=[d]
  Sai d (f=16)  P=[]

e, f, g, h já foram visitados; fim.
```

### Tempos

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

**Arestas de árvore:** `a-b`, `b-e`, `d-f`, `f-g`, `f-h`.
**Retorno:** `e-b`, `c-c`, `g-d`, `h-f`.
**Cross:** `c-b`, `d-b`, `d-c`, `d-e`, `f-e`.

> O slide 108 mostra **outra** floresta DFS para o mesmo grafo (`a 1/16, b 2/15, e 3/14, f 4/13, h 5/6, g 7/12, d 8/11, c 9/10`) porque a ordem de `Adj` é outra. O método é o mesmo: o que importa é calcular `post` corretamente para a ordem usada.

### `post` em ordem decrescente

```
d (16), f (15), h (14), g (12), c (8), a (6), b (5), e (4)
```

---

## 2ª DFS em `G^R` (na ordem decrescente de `post`)

**Invertendo as arestas:**

```
G^R:
a: []
b: [a, e, c, d]
c: [c, d]
d: [g]
e: [b, d, f]
f: [d, h]
g: [f]
h: [f]
```

Agora a DFS em `G^R` segue a ordem `d, f, h, g, c, a, b, e`, pulando quem já foi visitado.

```
1) Começa em d:
   P=[d]
   d → g
     P=[d,g]
     g → f
       P=[d,g,f]
       f → d: d já visitado -> ignora
       f → h
         P=[d,g,f,h]
         h → f: f já visitado -> ignora
         Sai h
       Sai f
     Sai g
   Sai d                 -> árvore {d, g, f, h}

2) Próximo não visitado na ordem: c
   P=[c]
   c → c: já visitado -> ignora
   c → d: d já visitado -> ignora
   Sai c                 -> árvore {c}

3) Próximo não visitado: a
   P=[a]
   a não tem saídas
   Sai a                 -> árvore {a}

4) Próximo não visitado: b
   P=[b]
   b → a: a já visitado -> ignora
   b → e
     P=[b,e]
     e → b: b está na pilha -> RETORNO
     e → d: d já visitado -> ignora
     e → f: f já visitado -> ignora
     Sai e
   Sai b                 -> árvore {b, e}

f, h, g, e já visitados; fim.
```

### SCCs encontradas

```
{d, f, g, h}
{c}
{a}
{b, e}
```

**Conferindo na mão:**
- `{b,e}`: `b → e` e `e → b` ✓.
- `{d,f,g,h}`: `d → f → g → d` e `f → h → f` ✓.
- `{a}` e `{c}`: não têm caminho de volta ✓.
- `a → b` e `c → b`: são arestas **entre** SCCs, não dentro.

> A **ordem** em que as SCCs aparecem pode variar se a ordem de `Adj` ou a ordem inicial mudar. O conjunto de SCCs é o mesmo.

### Grafo das SCCs (`G~`)

```
{a}       → {b,e}
{c}       → {b,e}
{d,f,g,h} → {b,e}, {c}
```

- **Fontes:** `{a}` e `{d,f,g,h}` (ninguém entra nelas).
- **Sorvedouro:** `{b,e}` (ninguém sai dela).
- `G~` é um **DAG**; se houvesse ciclo entre SCCs, elas seriam uma SCC só.

---

## Exemplo 2: duas SCCs simples

Grafo:

```
1 → 2
2 → 3
3 → 1
3 → 4
4 → 5
5 → 6
6 → 4
```

### 1ª DFS em `G` (a partir de 1)

```
1 (d=1) → 2 (d=2) → 3 (d=3)
  3 → 1: retorno
  3 → 4 (d=4) → 5 (d=5) → 6 (d=6)
    6 → 4: retorno
    f[6]=7; f[5]=8; f[4]=9
  f[3]=10; f[2]=11; f[1]=12
```

**Tempos:**

| vértice | d | f |
|---|---|---|
| 1 | 1 | 12 |
| 2 | 2 | 11 |
| 3 | 3 | 10 |
| 4 | 4 | 9 |
| 5 | 5 | 8 |
| 6 | 6 | 7 |

**`post` decrescente:** `1 (12), 2 (11), 3 (10), 4 (9), 5 (8), 6 (7)`.

**`G^R`:**

```
1: [3]
2: [1]
3: [2]
4: [3, 6]
5: [4]
6: [5]
```

### 2ª DFS em `G^R`

```
Começa em 1: 1 → 3 → 2 → 1  -> árvore {1,2,3}
Começa em 4: 4 → 6 → 5 → 4  -> árvore {4,5,6}
```

**SCCs:** `{1,2,3}` e `{4,5,6}`.

**Grafo das SCCs:** `{1,2,3} → {4,5,6}` (uma aresta de `3` para `4`).

---

## Como cai na prova

1. **Primeira DFS:** mostre `d/f` e as arestas de árvore/retorno/cross.
2. **Liste `post` decrescente.**
3. **Inverta as arestas** e mostre `G^R`.
4. **Segunda DFS** na ordem decrescente; cada árvore é uma SCC.
5. Se pedirem, desenhe o **grafo das SCCs** e identifique fontes/sorvedouros.

**Erros comuns:**
- usar `post` **crescente**;
- esquecer de inverter as arestas;
- achar que a **ordem** das SCCs na resposta é única;
- confundir SCC com componente conexa do grafo não dirigido;
- classificar errado uma aresta cross como retorno (retorno vai para um **ancestral na pilha**; cross vai para outra subárvore já finalizada).

---

## Resumo do formato para a prova

```
SCC(G):
1. DFS(G) -> d[v], f[v]
2. ordene os vértices por f decrescente
3. construa G^R
4. para cada v na ordem:
     se não visitado: DFS(G^R, v) -> árvore = SCC
5. opcional: contrair as SCCs e desenhar G~
```
