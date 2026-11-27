# Ordenação topológica — passo a passo

**Como funciona:** em um **DAG** (grafo dirigido sem ciclo), a ordenação topológica coloca os vértices em uma ordem em que toda aresta `u → v` tem `u` **antes** de `v` ("todas as arestas apontam para a direita, nenhuma na contramão"). A ideia é **apagar** repetidamente um vértice **sem setas chegando** (contador 0) e atualizar os contadores dos vizinhos.

**Fórmulas importantes:**
- **`count[v]` = "grau" de `v`** = número de **setas que chegam** em `v` (indegree), não o grau total.
- **Candidato:** vértice com `count[v] = 0` (ninguém precisa vir antes dele).
- **Passo:** escolha um candidato `u`, coloque na ordem, **apague `u`** e faça `count[v]--` para cada vizinho `v` de `u`.
- **Se `count[v]` virar 0:** `v` entra no conjunto de **candidatos**.
- **Detecção de ciclo:** se em algum passo o **menor `count`** for **maior que 0**, não há candidato → **há ciclo** → não é DAG.
- **Complexidade:**
  - vetor de contadores + varrer o menor: `O(n² + m)`;
  - heap: `O(n log n + m log n)`;
  - vetor + conjunto `S` de candidatos: `O(n + m)`.
- **Não é única:** um DAG pode ter várias ordens topológicas válidas; qualquer uma que respeite todas as arestas serve.

**Convenção do traço:** `count` é o vetor de contadores **restantes**; `S` é o conjunto de **candidatos** (`count = 0`); a ordem é escrita da esquerda para a direita. Na aula o professor **não usa "fila" nem "Q"**: ele fala "vetor de contadores", "conjunto S/candidatos" e "apagar o nó". Uma fila de zeros é apenas outra forma de implementar o mesmo conjunto.

---

## DAG do professor (v1–v7)

![DAG do exemplo de ordenação topológica](../../img/grafos/grafo-topologico.png)

```
V = {v1, v2, v3, v4, v5, v6, v7}

E:
v1 → v4, v5, v7
v2 → v3, v5, v6
v3 → v4, v5
v4 → v5
v5 → v6, v7
v6 → v7
v7 → —

Adj:
v1: [v4, v5, v7]
v2: [v3, v5, v6]
v3: [v4, v5]
v4: [v5]
v5: [v6, v7]
v6: [v7]
v7: []
```

**Contadores iniciais (como o professor narra em 23:07–23:26):**

```
"no v1 e no v2 não chegam setas; no v3 chega uma; no v4, duas;
 no v5, quatro; no v6, duas; no v7, três."

count = [v1:0, v2:0, v3:1, v4:2, v5:4, v6:2, v7:3]
```

> **Atenção:** `v4` **só** aponta para `v5`; **não existe** `v4 → v7`. O `v7` recebe de `v1`, `v5` e `v6` (3 setas). A figura do PDF confirma isso.

---

## As três visões do professor

| Trecho | Versão | Como escolhe o próximo |
|---|---|---|
| **15:11–17:42** | **indução**, sem contadores | olha o desenho e apaga um nó **sem setas chegando**; repete |
| **22:16–27:50** | **vetor de contadores**, varrendo o menor | varre `count` e pega o **menor**; se o menor é 0, é o próximo; se > 0, ciclo |
| **34:23–38:56** | **vetor + conjunto `S` de candidatos** | mantém `S` com os `count = 0`; pega **o primeiro de `S`**; quando um vizinho zera, entra em `S` |

A terceira é a versão `O(n+m)`; a segunda é `O(n²+m)` e serve para explicar por que o conjunto `S` melhora. O resultado é o mesmo.

### Visão 1 — indução (15:11–17:42)

Sem contadores: o professor olha o desenho e **apaga um nó sem setas chegando**, coloca-o na ordem e repete. No DAG v1–v7:

```
sem setas: v1, v2 -> apaga v1 (ordem: v1)
sem setas: v2 -> apaga v2 (ordem: v1,v2)
sem setas: v3 -> apaga v3 (ordem: v1..v3)
sem setas: v4 -> apaga v4 (ordem: v1..v4)
sem setas: v5 -> apaga v5 (ordem: v1..v5)
sem setas: v6 -> apaga v6 (ordem: v1..v6)
sem setas: v7 -> apaga v7 (ordem: v1..v7)
```

É a versão da **indução** (Lema 3): o caso base é o último nó sozinho; é a forma como ele **introduz** o exemplo antes de mostrar os contadores.

### Por que contar `count`? (motivação do grafo reverso — 18:09–19:35)

No **grafo reverso** (`G^R`), quem não tem setas chegando em `G` tem **lista de adjacência vazia**. Em vez de construir `G^R`, o professor preenche um **vetor de contadores**: para cada aresta `u → v`, incrementa `count[v]`. Assim, `count[v]` é exatamente o número de setas que chegam em `v`.

---

## Exemplo 1 (do professor, 22:16–27:50): vetor de contadores

Regra: em cada passo, **varra o vetor**, ache o **menor**; se o menor é `0`, ele é o próximo; se o menor é `> 0`, **há ciclo**.

```
Início:
  count = [v1:0, v2:0, v3:1, v4:2, v5:4, v6:2, v7:3]
  ordem = []
```

### Passo 1 — escolhe `v1`

```
menor = 0 -> v1
  v1 → v4: count[v4] 2 -> 1
  v1 → v5: count[v5] 4 -> 3
  v1 → v7: count[v7] 3 -> 2
count = [0, 0, 1, 1, 3, 2, 2]; ordem = [v1]
```

### Passo 2 — escolhe `v2`

```
menor = 0 -> v2
  v2 → v3: count[v3] 1 -> 0  -> v3 vira candidato
  v2 → v5: count[v5] 3 -> 2
  v2 → v6: count[v6] 2 -> 1
count = [0, 0, 0, 1, 2, 1, 2]; ordem = [v1, v2]
```

### Passo 3 — escolhe `v3`

```
menor = 0 -> v3
  v3 → v4: count[v4] 1 -> 0  -> v4 vira candidato
  v3 → v5: count[v5] 2 -> 1
count = [0, 0, 0, 0, 1, 1, 2]; ordem = [v1, v2, v3]
```

### Passo 4 — escolhe `v4`

```
menor = 0 -> v4
  v4 → v5: count[v5] 1 -> 0  -> v5 vira candidato
  (v4 NÃO tem aresta para v7; v7 continua 2)
count = [0, 0, 0, 0, 0, 1, 2]; ordem = [v1, v2, v3, v4]
```

### Passo 5 — escolhe `v5`

```
menor = 0 -> v5
  v5 → v6: count[v6] 1 -> 0  -> v6 vira candidato
  v5 → v7: count[v7] 2 -> 1
count = [0, 0, 0, 0, 0, 0, 1]; ordem = [v1, v2, v3, v4, v5]
```

### Passo 6 — escolhe `v6`

```
menor = 0 -> v6
  v6 → v7: count[v7] 1 -> 0  -> v7 vira candidato
count = [0, 0, 0, 0, 0, 0, 0]; ordem = [v1, v2, v3, v4, v5, v6]
```

### Passo 7 — escolhe `v7`

```
menor = 0 -> v7
  v7 não tem saídas (caso base da indução)
ordem = [v1, v2, v3, v4, v5, v6, v7]
```

### Resultado

```
Ordem topológica: v1, v2, v3, v4, v5, v6, v7

Conferindo as arestas:
  v1 antes de v4, v5, v7  ✓
  v2 antes de v3, v5, v6  ✓
  v3 antes de v4, v5      ✓
  v4 antes de v5          ✓
  v5 antes de v6, v7      ✓
  v6 antes de v7          ✓
```

![Ordem topológica final e o mesmo DAG](../../img/grafos/grafo-topologico-final.png)

---

## Exemplo 2 (do professor, 34:23–38:56): conjunto `S` de candidatos

Agora ele mantém o **vetor** e um **conjunto `S`** com os `count = 0`. Pega sempre **o primeiro de `S`**; quando um contador zera, o nó **entra em `S`**. É `O(n+m)`.

```
Início:
  count = [v1:0, v2:0, v3:1, v4:2, v5:4, v6:2, v7:3]
  S = {v1, v2}
  ordem = []

1) tira v1 de S
   v4 2->1; v5 4->3; v7 3->2
   count = [0,0,1,1,3,2,2]; S = {v2}; ordem = [v1]

2) tira v2 de S
   v3 1->0 (entra em S); v5 3->2; v6 2->1
   count = [0,0,0,1,2,1,2]; S = {v3}; ordem = [v1,v2]

3) tira v3 de S
   v4 1->0 (entra em S); v5 2->1
   count = [0,0,0,0,1,1,2]; S = {v4}; ordem = [v1,v2,v3]

4) tira v4 de S
   v5 1->0 (entra em S)
   count = [0,0,0,0,0,1,2]; S = {v5}; ordem = [v1..v4]

5) tira v5 de S
   v6 1->0 (entra em S); v7 2->1
   count = [0,0,0,0,0,0,1]; S = {v6}; ordem = [v1..v5]

6) tira v6 de S
   v7 1->0 (entra em S)
   count = [0,0,0,0,0,0,0]; S = {v7}; ordem = [v1..v6]

7) tira v7 de S
   S = {}; ordem = [v1,v2,v3,v4,v5,v6,v7]
```

**Ordem final:** `v1, v2, v3, v4, v5, v6, v7`.

> O professor usa esse mesmo grafo nas duas passagens para comparar os custos: varrer o vetor é `O(n)` por passo; pegar o primeiro de `S` é `O(1)`. Com `n` passos + soma dos graus `m`, a versão com `S` é `O(n+m)`.

---

## Exemplo 3 (variação nossa): começando por `v2`

> **Não é da aula.** É uma variação para treinar a não unicidade; a aula só começa por `v1` (empate resolvido pelo primeiro candidato).

```
count inicial = [v1:0, v2:0, v3:1, v4:2, v5:4, v6:2, v7:3]
S = {v2, v1}

tira v2: v3 1->0 (S={v1,v3}); v5 4->3; v6 2->1
tira v1: v4 2->1; v5 3->2; v7 3->2 (S={v3})
tira v3: v4 1->0 (S={v4}); v5 2->1
tira v4: v5 1->0 (S={v5})
tira v5: v6 1->0 (S={v6}); v7 2->1
tira v6: v7 1->0 (S={v7})
tira v7: fim

Ordem: v2, v1, v3, v4, v5, v6, v7
```

Conferindo: `v2` antes de `v3,v5,v6`; `v1` antes de `v4,v5,v7`; `v3` antes de `v4,v5`; `v4` antes de `v5`; `v5` antes de `v6,v7`; `v6` antes de `v7`. ✓

---

## Detecção de ciclo (acréscimo nosso)

> A aula **não traça** exemplo com ciclo; ela só avisa: "se o menor contador for maior que 0, há ciclo". Este traço é um exercício nosso.

Acrescente a aresta `v7 → v1`. Agora `count[v1] = 1` (recebe de `v7`); o ciclo é `v1 → v4 → v5 → v7 → v1` (ou `v1 → v5 → v7 → v1`).

```
count inicial:
  v1:1  v2:0  v3:1  v4:2  v5:4  v6:2  v7:3
  S = {v2}

tira v2: v3 1->0 (S={v3}); v5 4->3; v6 2->1
tira v3: v4 2->1; v5 3->2
  S = {}

Contadores restantes:
  v1:1  v4:1  v5:2  v6:1  v7:3
O menor é 1 > 0 -> nenhum candidato -> HÁ CICLO (não é DAG).
```

**Regra prática:** se em algum momento o menor `count` é `> 0` e ainda sobram vértices, **há ciclo**. A ordem obtida é só parcial.

---

## Como cai na prova

1. Liste as arestas e calcule `count[v]` = número de setas que **chegam** em `v`.
2. Repita:
   - escolha um `count = 0` (o primeiro do conjunto `S` ou o menor do vetor);
   - escreva o nó na ordem;
   - **apague** o nó e decremente `count` dos vizinhos;
   - se algum vizinho zerar, coloque-o em `S`.
3. Se em algum passo **nenhum** `count` for 0, **há ciclo**.
4. Ao final, confira todas as arestas: toda seta deve apontar "para a direita".

**Vocabulário do professor:** "vetor de contadores", "grau" (= setas que chegam), "conjunto `S`/candidatos", "apagar o nó", "atualizar os contadores dos vizinhos", "na contramão". "Fila" e "Q" são apenas outra forma de implementar o conjunto de candidatos.

---

## Resumo do formato para a prova

```
1. count[v] = número de arestas que entram em v.
2. S = { v | count[v] = 0 }.
3. Enquanto S não vazio:
     u = retira(S)
     ordem += u
     para cada v em Adj[u]:
       count[v]--
       se count[v] == 0: S += v
4. Se |ordem| < n: há ciclo (não é DAG).
5. Mostre a ordem final e confira as arestas.
```

> **Versão do slide com vetor:** em vez de `S`, varra `count` e escolha o **menor**; se o menor for `> 0`, pare (ciclo). Custo `O(n²+m)`.
