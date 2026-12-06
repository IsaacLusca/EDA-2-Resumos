# Grafos — resumo completo (BFS, DFS, flood fill, SCC e ordenação topológica)

> Base: `material-base/4-Grafos/graphs.pdf` (124 slides, capítulo 3 + SCC + Dijkstra). Este resumo cobre **apenas os tópicos de grafos da próxima prova**: BFS, DFS, flood fill, grafos fortemente conectados e ordenação topológica. **AVL** e **rubro-negra** estão em `8-Arvore AVL.md` e `9-Árvore Vermelho e Preto.md`.
>
> O PDF também tem **bipartição** (3.4) e **Dijkstra** (4.4), mas esses tópicos **não estão na lista da prova**; por isso ficaram de fora.

**Convenções deste resumo:**
- `n = |V|` (vértices) e `m = |E|` (arestas).
- Nos traços, `Q` é a **fila** (BFS) e `P` é a **pilha** (DFS).
- `d[v]` = tempo de descoberta; `f[v]` = tempo de término (DFS).
- Aresta **de árvore** = aresta por onde o vértice foi descoberto; as demais são **não-árvore** (na DFS não dirigida, todas são de **retorno**; na BFS, ligam camadas iguais ou adjacentes).

> Todos os traços deste material foram conferidos por **simulação em Python** antes de serem escritos (filas, pilhas, tempos `d/f`, ordem topológica e SCCs).

**Mapa dos tópicos da próxima prova:**

| Tópico | Onde estudar |
|---|---|
| **AVL** | [`8-Arvore AVL.md`](8-Arvore%20AVL.md) + [`passo-a-passo/3-Árvores/1-arvore-avl.md`](passo-a-passo/3-Árvores/1-arvore-avl.md) |
| **V&P (rubro-negra)** | [`9-Árvore Vermelho e Preto.md`](9-Árvore%20Vermelho%20e%20Preto.md) + [`3-Árvores/2-arvore-rubro-negra.md`](passo-a-passo/3-Árvores/2-arvore-rubro-negra.md) e [`2.1`](passo-a-passo/3-Árvores/2.1-arvore-rubro-negra.md) |
| **BFS** | §2 deste resumo + [`4-Grafos/1-bfs.md`](passo-a-passo/4-Grafos/1-bfs.md) |
| **DFS** | §3 deste resumo + [`4-Grafos/2-dfs.md`](passo-a-passo/4-Grafos/2-dfs.md) |
| **Flood fill** | §4 deste resumo + [`4-Grafos/3-flood-fill.md`](passo-a-passo/4-Grafos/3-flood-fill.md) |
| **Grafos fortemente conectados** | §5 deste resumo + [`4-Grafos/5-grafos-fortemente-conectados.md`](passo-a-passo/4-Grafos/5-grafos-fortemente-conectados.md) |
| **Ordenação topológica** | §6 deste resumo + [`4-Grafos/4-ordenacao-topologica.md`](passo-a-passo/4-Grafos/4-ordenacao-topologica.md) |

**O que os vídeos confirmaram (Aulas 01–09):**

| Aula | Exemplo resolvido? | Mesmo exemplo do resumo? | O que foi ajustado |
|---|---|---|---|
| **01 — Fundamentos** | não ao vivo; exemplos orais | sim (grafo de 8 nós) | graus, matriz `A[2][4]=A[4][2]=1`, lista completa, `k>3`, 7 ciclos |
| **02 — BFS** | **sim, 16:20–29:00** | **sim, idêntico** | cores, `S`×`Q`, descartes passo a passo, camadas do CLRS |
| **03 — DFS** | **sim, 03:57–13:10** | **sim, idêntico** | "abre/fecha DFS-Visit", "não utilizada", `d/f` opcional |
| **04 — Tipos de busca** | não traça; narra | exemplo diferente (13 nós) | três assinaturas (`G`, `G,s`, `G,s,t`) |
| **05 — Flood fill** | **não** (conceitual) | grade idêntica; traços **nossos** | origem dos traços, problema do olho, 4 vizinhos, cor/tolerância |
| **06 — Componentes** | não traça; exemplo de maximalidade | grafo diferente (13 nós) | seção de componentes conectados |
| **08 — Conectividade** | sim, teste com 5 nós + `G^R` | SCC não é desta aula | teste de conectividade, construção de `G^R`, nota de origem |
| **09 — Topológica** | **sim, 3 versões** | **mesmo DAG** | corrigido `v4→v5` (não `v4→v7`), indução + contadores + candidatos |
| **07** | **ausente no zip** | — | provável aula de SCC/Kosaraju |

> **Resumo:** BFS, DFS e topológica têm exemplo do professor **igual ao nosso** (só mudou a notação). Flood fill e componentes são **conceituais** — os traços numéricos são construção nossa, marcados como tal. SCC/Kosaraju está no **PDF**, não em vídeo; a Aula 07 não veio no pacote.

> **Simulado com gabarito:** [`passo-a-passo/4-Grafos/6-simulado-grafos.md`](passo-a-passo/4-Grafos/6-simulado-grafos.md) — 5 questões de traço (BFS, DFS, topológica, SCC, flood fill) + 1 conceitual, no formato da prova.
>
> **Versão enxuta:** [`passo-a-passo/4-Grafos/6.1-grafos-enxuto.md`](passo-a-passo/4-Grafos/6.1-grafos-enxuto.md) — receita + traço mínimo de cada algoritmo.

---

## 1. Fundamentos

### Grafo não dirigido

Um grafo não dirigido é `G = (V, E)`:
- `V` = vértices (nós), não vazio;
- `E` = arestas, pares não ordenados de vértices.

Exemplo do material:

```
V = {1, 2, 3, 4, 5, 6, 7, 8}
E = {1-2, 1-3, 2-3, 2-4, 2-5, 3-5, 3-7, 3-8, 4-5, 5-6, 7-8}
n = 8
m = 11
```

> O desenho do slide tem a aresta **7-8**; a lista escrita omite, mas `m = 11` e a soma dos graus (`22`) confirmam que ela existe.

- `u` e `v` são **adjacentes (vizinhos)** se existe aresta entre eles.
- **Grau** `d(u)` = número de vizinhos de `u`.
- **Propriedade da soma dos graus:** em todo grafo, `Σ d(u) = 2m` (cada aresta contribui 1 para cada ponta).

No exemplo: `d(3) = 5`, `d(5) = 4`, `d(4) = 2`, e a soma de todos os graus é `22 = 2 × 11`.

**Graus completos do grafo de 8 nós:**

```
d(1)=2  d(2)=4  d(3)=5  d(4)=2
d(5)=4  d(6)=1  d(7)=2  d(8)=2
soma = 22 = 2 × 11
```

> O professor também usa `d(5)=4` e `d(7)=2`; o slide só escreve `d(3)=5` e `d(4)=2`.

### Caminhos, ciclos, distância e árvores

- **Caminho** `v1, v2, ..., vk`: cada par consecutivo é ligado por aresta.
- **Caminho simples:** todos os vértices são distintos.
- **Conectado:** existe caminho entre todo par de vértices.
- **Ciclo:** caminho `v1, ..., vk` com `v1 = vk`, `k > 3` e os `k-1` primeiros vértices distintos.
  - **Por que `k > 3`:** `1-2-1` tem `k=3` e é só "ir ao vizinho e voltar"; não é um círculo com **3 vértices distintos** + retorno. O menor ciclo "de verdade" é um triângulo (`1-2-3-1`, com `k=4`).
- **Distância** entre `s` e `t`: número de arestas do **caminho mais curto** entre eles.
  - Exemplo do professor: `dist(1,3)=1`; `dist(1,5)=2` (dois caminhos mínimos: `1-2-5` e `1-3-5`); `dist(1,6)=3`.
- **Árvore:** grafo conectado e sem ciclo.
- **Teorema:** para um grafo com `n` vértices, **quaisquer duas** destas afirmações implicam a terceira:
  1. é conectado;
  2. não tem ciclo;
  3. tem `n - 1` arestas.
- **Árvore enraizada:** escolhe-se uma raiz `r` e orientam-se as arestas para longe dela; aparece a relação **pai/filho**.

### Representações

| Representação | Espaço | Verificar se `(u,v)` é aresta | Listar todas as arestas |
|---|---|---|---|
| **Matriz de adjacência** `n × n` | `Θ(n²)` | `Θ(1)` | `Θ(n²)` |
| **Lista de adjacência** (array de listas) | `Θ(n + m)` | `O(deg(u))` | `Θ(n + m)` |

- Na **matriz**, `A[u][v] = 1` se `(u,v)` é aresta; cada aresta aparece **duas vezes** (simétrica).
- Na **lista**, cada aresta aparece **duas vezes** (uma em cada ponta); o grau de `u` é o tamanho de `Adj[u]`.
- A escolha importa: a matriz é boa para **verificar aresta rápida**; a lista é boa para **percorrer o grafo** e ocupa menos quando `m` não é próximo de `n²`.
- **Exemplo concreto (aresta 4-2):**
  - matriz: `A[2][4] = A[4][2] = 1`; e `A[1][4] = 0` (não existe aresta 1-4);
  - lista: `2 → 4` e `4 → 2` (a mesma aresta nas duas pontas).
- **Não dirigido × dirigido:** no não dirigido a matriz é **simétrica** e a aresta é anotada duas vezes (Orkut/Facebook: "se A é amigo de B, B é amigo de A"); no dirigido (Twitter: "A segue B" não implica "B segue A") a aresta é anotada **uma vez**.
- **Por que a matriz guarda zeros:** ela ocupa `n²` mesmo quando há poucas arestas. O professor cita o caso Facebook (750 milhões de nós, ~130 amigos por pessoa, ~50 bilhões de arestas, ~550 PB) para justificar a **lista**.

**Lista de adjacência completa do grafo de 8 nós** (a ordem não importa):

```
1: 2, 3
2: 1, 3, 4, 5
3: 1, 2, 5, 7, 8
4: 2, 5
5: 2, 3, 4, 6
6: 5
7: 3, 8
8: 3, 7
```

### Exercício para fixar

Para o grafo de 8 vértices do material (`V = {1..8}`, `E = {1-2, 1-3, 2-3, 2-4, 2-5, 3-5, 3-7, 3-8, 4-5, 5-6, 7-8}`), calcule todos os graus, confira `Σ d(u) = 2m` e desenhe a matriz e a lista de adjacência. Desafio do professor (40:37): **quantos ciclos** o grafo tem? (Resposta: **7** — 4 triângulos, 2 losangos e 1 trapézio.) A ideia e o caminho da pasta estão em `resumos/codigo/exercicio-24-grafos/`.

> **Aula 01:** não há traço ao vivo; o professor narra os exemplos sobre o slide parado (as anotações vermelhas já estão no PDF). Os exemplos são: `V/E/n/m`, graus, soma `22`, matriz (`A[2][4]=A[4][2]=1`), lista, `O(n+m)`, caminhos, conectividade, `k>3`, ciclo `1-2-4-5-3-1`, 7 ciclos, distâncias e árvore enraizada.

---

## 2. Busca em largura (BFS)

**Ideia:** explorar em **camadas** a partir de `s`:
- `L0 = {s}`;
- `L1 =` vizinhos de `L0`;
- `Li+1 =` vértices ainda não visitados que têm aresta para algum vértice de `Li`.

**Teorema:** `Li` contém exatamente os vértices a **distância `i`** de `s`. Existe caminho de `s` até `t` se, e somente se, `t` aparece em alguma camada.

### Árvore BFS

A BFS induz uma **árvore**:
- a raiz é o início da busca;
- `u` é pai de `v` se `v` foi descoberto pela primeira vez ao percorrer `Adj[u]`.

**Propriedade:** se `(x,y)` é aresta do grafo, os níveis de `x` e `y` diferem no máximo 1.

**Observação:** o mesmo grafo pode gerar **árvores BFS diferentes**; depende do vértice inicial e da ordem em que `Adj[u]` é percorrida.

### Algoritmo (forma dos slides)

```
BFS(G)
1  for every vertex s of G not explored yet
2     do Enqueue(Q, s)
3        mark vertex s as visited
4     while Q is not empty do
5        u ← Dequeue(Q)
6        For each v in Adj[u] then
7           if v is unexplored then
8              mark edge (v,u) as tree edge
9              mark vertex v as visited
10             Enqueue(Q, v)
```

> Nos slides a fila se chama `S`; aqui usamos `Q` para não confundir com o vértice de partida.

**Detalhe que decide a prova:** marque `v` como visitado **ao enfileirar**, não ao desenfileirar. Se marcar só ao desenfileirar, o mesmo vértice entra várias vezes na fila.

### Exemplo do professor

![Grafo usado na BFS e na DFS](img/grafos/grafo-bfs-dfs.png)

Grafo (não dirigido):

```
V = {1,2,3,4,5,6,7}
E = {1-4, 1-5, 1-2, 4-2, 4-5, 2-6, 3-7}
```

Ordem usada nos slides: `Adj[1] = [4,5,2]`, `Adj[4] = [1,5,2]`, `Adj[2] = [1,4,6]`.

**BFS a partir de 1:**

```
Q=[1]
u=1: Q=[]; enfileira 4, 5, 2 -> Q=[4,5,2]; árvore: 1-4, 1-5, 1-2
u=4: Q=[5,2]; vizinhos 1,5,2 já visitados
u=5: Q=[2]; vizinhos 1,4 já visitados
u=2: Q=[]; enfileira 6 -> Q=[6]; árvore: 2-6
u=6: Q=[]; vizinho 2 já visitado
```

- **Camadas:** `L0={1}`, `L1={4,5,2}`, `L2={6}`.
- **Árvore BFS:** `1-4, 1-5, 1-2, 2-6`.
- **Distâncias a partir de 1:** `d(1)=0`, `d(4)=d(5)=d(2)=1`, `d(6)=2`.
- **Outra componente:** o algoritmo reinicia em `3` → `Q=[3]`, descobre `7` (`3-7`); camadas `L0={3}`, `L1={7}`.

> **Na videoaula (16:20–29:00):** o professor resolve **exatamente** esse exemplo, marcando na tela: **verde** = não explorado, **bege** = visitado, **vermelho** = aresta de árvore, **amarelo** = aresta descartada (um `else` didático que **não** está no pseudocódigo). Ele também mostra a figura do CLRS com `L0…L3` e o macete de **subir na árvore** para achar a distância (`d(1,5)=2`). Detalhes em [`passo-a-passo/4-Grafos/1-bfs.md`](passo-a-passo/4-Grafos/1-bfs.md).

O traço completo está em [`passo-a-passo/4-Grafos/1-bfs.md`](passo-a-passo/4-Grafos/1-bfs.md).

### Complexidade

- **Lista de adjacência:** `O(n + m)`.
- **Matriz de adjacência:** `O(n²)` (percorrer a matriz).
- Memória: `O(n)` para fila/visitados (lista).

> Em grafo **dirigido**, a BFS segue apenas as arestas de **saída** (`Adj[u]`); a fila e o algoritmo são os mesmos. A árvore BFS passa a ser uma **floresta** que cobre só o que é alcançável a partir de cada raiz.

### Como cai na prova

1. Desenhe a fila `Q` e o conjunto de visitados.
2. Para cada `u` retirado da fila, percorra `Adj[u]` **na ordem dada**.
3. Se `v` não foi visitado: marque a aresta `(u,v)` como **de árvore**, marque `v` e enfileire.
4. Ao final, mostre **camadas**, **árvore BFS**, **distâncias** e, se o grafo for desconexo, **reinicie** no próximo vértice não visitado.

**Assinaturas (Aula 04):** `BFS(G)` percorre a floresta inteira; `BFS(G,s)` visita só a componente de `s`; `BFS(G,s,t)` para quando descobre `t`.

### Exercício para fixar

No grafo acima, refaça a BFS começando em **4** e compare a árvore com a BFS começando em **1**. A ideia e o caminho da pasta estão em `resumos/codigo/exercicio-24-grafos/`.

---

## 3. Busca em profundidade (DFS)

**Ideia:** a partir de `v`, visite um vizinho, e **mergulhe** nele antes de voltar; quando não há mais vizinho não visitado, **feche a chamada** e volte para quem chamou (**backtracking**). As chamadas abertas formam o caminho atual.

### Algoritmo (forma dos slides)

```
DFS(G)
1  Para todo v em G
2     Se v não visitado então
3        DFS-Visit(G, v)

DFS-Visit(G, v)
1  Marque v como visitado
2  Para todo w em Adj(v)
3     Se w não visitado então
4        Insira aresta (v,w) na árvore
5        DFS-Visit(G, w)
```

### Tempos e arestas

- **Na videoaula (03:57–13:10)**, o professor **não usa `d/f`**: ele mostra **chamadas abertas/fechadas** (anel interno) e chama as arestas de **utilizadas** (vermelhas) e **não utilizadas** (creme). O termo "aresta de retorno" não é dito na aula.
- `pre(v)` (ou `d[v]`): "tempo" em que `v` é **descoberto**.
- `post(v)` (ou `f[v]`): "tempo" em que `DFS-Visit(v)` **termina**.
- Aresta **de árvore**: usada para descobrir um vértice novo.
- No grafo **não dirigido**, toda aresta que não é de árvore é **de retorno**: liga um vértice a um **ancestral** na árvore DFS. É a mesma aresta que o professor chama de **"não utilizada"**.

> **Para a prova:** se o enunciado seguir o slide da aula, mostre árvore, descartes e ordem. Se pedir SCC ou seguir o PDF/Cormen, mostre também `d/f`.

**Teorema (slides):** se `T` é a árvore produzida por uma DFS em `G` e `vw` é aresta de `G`, e `v` é visitado antes de `w`, então **`v` é ancestral de `w`** em `T`.

**Componentes conexas:** a DFS `DFS(G)` percorre todos os vértices; cada nova chamada de `DFS-Visit` a partir de um vértice não visitado gera uma **nova árvore** da floresta = uma **componente conexa** (no grafo não dirigido).

### Exemplo do professor

Mesmo grafo da BFS (figura acima).

**DFS a partir de 1**, com `Adj[1]=[4,5,2]`, `Adj[4]=[1,5,2]`, `Adj[2]=[1,4,6]`:

> O bloco abaixo é o **mesmo traço** da aula, escrito com `d/f` e pilha. Na tela, o professor escreve **"abre/fecha DFS-Visit"** e pinta as arestas de vermelho (utilizada) ou creme (não utilizada).

```
entra 1 (d=1)          pilha=[1]
  1 -> 4 (árvore)      entra 4 (d=2)      pilha=[1,4]
    4 -> 5 (árvore)    entra 5 (d=3)      pilha=[1,4,5]
      5 -> 1 (descarta; não utilizada) ; 5 -> 4 (pai)
    sai 5 (f=4)        pilha=[1,4]
    4 -> 2 (árvore)    entra 2 (d=5)      pilha=[1,4,2]
      2 -> 1 (descarta; não utilizada) ; 2 -> 4 (pai)
      2 -> 6 (árvore)  entra 6 (d=6)      pilha=[1,4,2,6]
        6 -> 2 (pai)
      sai 6 (f=7)      pilha=[1,4,2]
    sai 2 (f=8)        pilha=[1,4]
  sai 4 (f=9)          pilha=[1]
  1 -> 5, 1 -> 2 já visitados (arestas não utilizadas)
sai 1 (f=10)           pilha=[]
nova raiz 3: entra 3 (d=11); 3 -> 7 (árvore); entra 7 (d=12);
  7 -> 3 (pai); sai 7 (f=13); sai 3 (f=14)
```

**Resultado:**

| vértice | d | f |
|---|---|---|
| 1 | 1 | 10 |
| 4 | 2 | 9 |
| 5 | 3 | 4 |
| 2 | 5 | 8 |
| 6 | 6 | 7 |
| 3 | 11 | 14 |
| 7 | 12 | 13 |

- **Árvore DFS:** `1-4, 4-5, 4-2, 2-6, 3-7`.
- **Arestas não utilizadas (tecnicamente de retorno):** `1-5` e `1-2` (além das arestas de árvore).
- **Ordem de visita:** `1, 4, 5, 2, 6, 3, 7`.
- **Componentes:** `{1,2,4,5,6}` e `{3,7}`.
- **Hierarquia:** `1` é raiz; `4` é filho de `1`; `5` e `2` são filhos de `4`; `6` é filho de `2`; a segunda árvore tem raiz `3` e filho `7`.
- **DFS não dá menor caminho:** até `5`, a árvore dá `1-4-5` (2 arestas), mas existe `1-5` (1 aresta).

O traço completo, no grafo da aula e no exemplo do quadro, está em [`passo-a-passo/4-Grafos/2-dfs.md`](passo-a-passo/4-Grafos/2-dfs.md).

### Complexidade

- **Lista de adjacência:** `O(n + m)`.
- **Matriz:** `O(n²)`.
- Memória: `O(n)` para visitados/tempos + pilha de recursão (pior caso `O(n)`).
- **Versão iterativa:** é a BFS trocando a **fila por uma pilha**; cuidado com o **estouro da pilha** em grafos muito profundos.

> **Teorema x Nota:** o teorema vale para **arestas** (se `v` é visitado antes de `w`, `v` é ancestral de `w`). Já existir **caminho** entre `v` e `w` **não** implica que um seja ancestral do outro — eles podem estar em ramos diferentes.

### Como cai na prova

1. Escolha a ordem dos vértices e a ordem de `Adj[v]` (a prova costuma dar; "não existe ordem entre vizinhos").
2. Ao entrar em `v`, marque `v` como visitado e **abra `DFS-Visit(v)`**.
3. Para cada vizinho não visitado, marque a aresta de **utilizada** e **chame recursivamente**; se já foi visitado, marque a aresta de **não utilizada** (creme).
4. Ao esgotar os vizinhos, **feche a chamada** e volte para quem chamou.
5. No fim, mostre a **árvore/floresta**, as **arestas não utilizadas** e a ordem; `d/f` só se pedirem SCC/tempos.

**Assinaturas (Aula 04):** `DFS(G)` percorre a floresta inteira; `DFS(G,s)` visita só a componente de `s`; `DFS(G,s,t)` para quando encontra `t`.

### Exercício para fixar

Refaça a DFS começando em **2** e compare a árvore com a DFS começando em **1**. A ideia e o caminho da pasta estão em `resumos/codigo/exercicio-24-grafos/`.

### Componentes conectados (Aula 06)

A aula de componentes conectados é **conceitual**: o professor não traça BFS/DFS; ele verifica a definição no grafo de 13 nós do slide.

**Definições (como no slide):**
- **Conjunto conectado:** `S` é conectado se, para **todo par** `u,v ∈ S`, `u` alcança `v` **e** `v` alcança `u`.
- **Componente conectado:** `S` é componente se:
  1. `S` é um conjunto conectado;
  2. para **todo** `u ∈ V − S`, `S ∪ {u}` **não** é conectado.
  
  Ou seja, componente é um conjunto conectado **maximal**: não dá para acrescentar mais nenhum vértice sem perder a conexidade. ("Componente conexa" é sinônimo; o professor diz "conectado".)

**Grafo do exemplo (13 nós):**

![Grafo de 13 nós com as três componentes](img/grafos/grafo-13-componentes.png)

```
V = {1, ..., 13}
E = {1-2, 1-3, 2-3, 2-4, 2-5, 3-5, 3-7, 3-8, 4-5, 5-6, 7-8, 9-10, 11-12, 12-13}
m = 14

Componentes: {1,2,3,4,5,6,7,8}, {9,10}, {11,12,13}
```

**O contraexemplo que ele mais insiste:**
- `S = {1,2,3}` é **conjunto conectado** (1-2, 1-3, 2-3).
- Mas **não** é componente: `5 ∈ V − S` e `S ∪ {5}` continua conectado (5 liga a 2 e a 3). Então é preciso **ampliar** até `{1..8}`; aí qualquer união com `9..13` é desconexa.

**Como achar um componente:**
- **Busca com fonte única** (`BFS(G,1)` ou `DFS(G,1)`, sem o `for` externo): visita só o alcançável a partir de `1` → devolve **o componente de 1**.
- **Busca geral** (`BFS(G)`/`DFS(G)`, com o `for` externo): devolve uma **floresta**; **cada árvore é um componente conectado**.
- Se a busca geral retornar `k` árvores, o grafo tem `k` componentes.

**Como cai na prova:** liste as componentes e justifique a **maximalidade**: para cada conjunto candidato, mostre que ele é conectado, mas que existe um `u ∈ V−S` com `S ∪ {u}` ainda conectado (então não é componente); amplie até não poder mais.

> Na Aula 06 não há fila/pilha desenhada nem ordem de visita; o exemplo é de **maximalidade**. O traço de BFS/DFS continua sendo o dos exemplos do grafo de 7 nós.

---

## 4. Flood fill

**Problema:** dado um pixel de uma imagem, mudar a cor de **toda a mancha (blob)** de pixels vizinhos que têm a mesma cor.

**Modelagem como grafo:**
- **nó** = pixel;
- **aresta** = dois pixels vizinhos (em geral, 4 vizinhos: cima, baixo, esquerda, direita);
- **blob** = **componente conexa** de pixels da cor alvo.

**Algoritmo:** é uma BFS ou DFS no grafo dos pixels:
1. Se o pixel inicial não tem a cor alvo, **não faça nada**.
2. Marque o pixel inicial como visitado e pinte com a cor nova.
3. Para cada vizinho dentro da imagem, com a cor alvo e não visitado: marque, pinte e enfileire/empilhe.
4. Repita até a fila/pilha esvaziar.

> **Na videoaula (Aula 05):** o professor **não resolve** um exemplo numérico; ele apresenta o problema, o algoritmo ingênuo por linhas e o **"problema do olho"**, justifica **4 vizinhos** (a diagonal vazaria numa reta de 45°), explica bordas/memória, cor exata (Paint) × tolerância (Magic Wand) e diz que **não precisa montar o grafo** — percorre-se a matriz. BFS cresce como **mancha/bola**; DFS pinta de forma **desordenada**, com backtracking. Os traços numéricos deste resumo são **construção nossa sobre a grade do slide**.

![Grade 7×5 do exemplo de flood fill (estado final, azul)](img/grafos/flood-fill-grade.png)

> O slide do professor mostra a mancha **verde**; a versão **azul** é o resultado que ele descreve (a p. 59 do PDF, que ele não chega a exibir).

**Exemplo do professor:** grade `7 × 5` (7 colunas, 5 linhas). A mancha (verde no slide; azul depois) tem 7 pixels:

```
(linha, coluna) = (1,2), (1,3), (1,4), (2,2), (2,3), (3,2), (3,3)
linha 0:  . . . . . . .
linha 1:  . . X X X . .
linha 2:  . . X X . . .
linha 3:  . . X X . . .
linha 4:  . . . . . . .
```

- **BFS** a partir de `(1,3)` preenche na ordem `(1,3), (2,3), (1,2), (1,4), (3,3), (2,2), (3,2)`.
- **DFS** a partir de `(3,2)` preenche na ordem `(3,2), (3,3), (2,3), (1,3), (1,4), (1,2), (2,2)`.
- Nos dois casos, os **7** pixels da mancha são pintados; pixels de outra cor (ou outra mancha separada) **não** são atingidos.

O traço completo (BFS e DFS) está em [`passo-a-passo/4-Grafos/3-flood-fill.md`](passo-a-passo/4-Grafos/3-flood-fill.md).

### Complexidade

- `O(P)`, onde `P` é o número de pixels da mancha (cada pixel é visitado uma vez), com memória `O(P)` no pior caso.
- Com 8 vizinhos (incluindo diagonais), a ideia é a mesma; só muda a lista de vizinhos.

### Como cai na prova

1. Desenhe a grade e marque a **cor alvo** e a **cor nova**.
2. Escolha o pixel inicial; se ele não tem a cor alvo, o resultado é "nada muda".
3. Mostre a **fila/pilha** e a grade sendo pintada.
4. Deixe claro que só a **componente conexa** do pixel inicial é pintada; outra mancha da mesma cor, mas separada, fica intacta.

### Exercício para fixar

Desenhe uma grade `5 × 5` com **duas manchas** da mesma cor e mostre que o flood fill a partir de uma delas não pinta a outra. A ideia e o caminho da pasta estão em `resumos/codigo/exercicio-24-grafos/`.

---

## 5. Grafos dirigidos e componentes fortemente conectadas (SCC)

> **Origem:** o conteúdo de **SCC/Kosaraju** é do **PDF** (pp. 100–118). A **Aula 08** não dá SCC: ela cobre **conectividade forte** e a construção de `G^R`; a **Aula 07 não está no pacote** de vídeos. O exemplo `a–h` com tempos `1/6 … 13/14` é do slide "Example: computing SCC" (pp. 114–116).

### Grafo dirigido

Em um grafo dirigido, cada aresta é um par **ordenado** `(u,v)`: ela sai de `u` e entra em `v`. A direção importa: `u → v` não implica `v → u`.

- **Indegree** (grau de entrada) de `v`: número de arestas que **entram** em `v`.
- **Outdegree** (grau de saída) de `v`: número de arestas que **saem** de `v`.
- **Alcançável:** existe caminho de `u` até `v`.
- **Mutuamente alcançáveis:** existe caminho de `u` a `v` **e** de `v` a `u`.
- **Fortemente conectado:** todo par de vértices é mutuamente alcançável.

**Lema (slides):** seja `s` um vértice qualquer. `G` é fortemente conectado se, e somente se, **todo vértice é alcançável a partir de `s`** e **`s` é alcançável a partir de todo vértice**.

Isso dá um teste simples com **duas buscas**:
1. DFS/BFS a partir de `s` em `G` (alcança todos?);
2. DFS/BFS a partir de `s` em `G^R` (o grafo com as arestas invertidas).
Se as duas alcançarem todos os vértices, `G` é fortemente conectado. Custo `O(n + m)`.

> **Exemplo da Aula 08:** dois grafos de 5 nós (`A..E`). No "strongly connected", as duas BFS alcançam 5/5; no "not", a BFS em `G` alcança 5/5, mas a BFS em `G^R` para em `A` (1/5). O detalhe está no traço de SCC.

### Componente fortemente conectada (SCC)

Uma **SCC** é um conjunto **maximal** de vértices mutuamente alcançáveis. Todo grafo dirigido se particiona em SCCs.

**Grafo das SCCs (`G~`):** cada SCC vira um nó; existe aresta `C1 → C2` se algum vértice de `C1` tem aresta para algum de `C2`. O grafo `G~` é um **DAG** (não tem ciclo).
- **SCC fonte:** não tem aresta entrando.
- **SCC sorvedouro (sink):** não tem aresta saindo.

### Algoritmo de Kosaraju (dois DFS)

**Ideia:** computar o grafo das SCCs com **duas DFS**, uma em `G` e outra em `G^R`, visitando os vértices em ordem inversa.

```
SCC(G)
1. DFS(G) para calcular post[v] (ou f[v]), para todo v ∈ V
2. Calcular G^R (inverter todas as arestas)
3. DFS(G^R) na ordem decrescente de post[v]
4. Cada árvore da floresta DFS é uma SCC
```

> **`pre/post` × `d/f`:** o slide usa `pre(v)`/`post(v)`; aqui também escrevemos `d[v]`/`f[v]`. É a mesma numeração.
>
> **Montando `G^R` à mão (Aula 08):** percorra `i = n−1 … 0`; para cada `v` em `Adj(i)`, insira `i` na **cabeça** de `Adj^R(v)` (acesso por índice/hash). Custo `O(n+m)` e as listas ficam em ordem alfabética. A animação usa 12 arestas (sem `c→c` e `f→e`); o slide do SCC usa 14.

**Por que funciona (ideia):** a primeira DFS dá os tempos de término; o vértice que termina **por último** está em uma SCC **fonte** de `G~` (ou, equivalentemente, em uma SCC sorvedouro de `G^R`). A DFS em `G^R` a partir dele não consegue sair da SCC; depois de removê-la, repete-se com a próxima.

**Custo:** `O(n + m)` (duas DFS + inverter arestas).

**Abordagem alternativa (slide 107):** mantenha `H = G~`; encontre uma SCC **sorvedouro** de `H`, faça uma DFS a partir de um vértice dela em `G` (as arestas não saem da SCC, então a DFS devolve exatamente `C`) e remova `C` de `H`; repita. A dificuldade é achar a sorvedouro **sem** conhecer `G~`; o truque é usar os tempos de término: o vértice que termina **primeiro** em `G` está numa SCC **sorvedouro**. (O algoritmo de duas DFS acima faz o espelho: segunda DFS em `G^R` na ordem decrescente, encontrando as **fontes** de `G`.)

### Exemplo do professor (a–h)

![Grafo dirigido do exemplo de SCC](img/grafos/grafo-scc.png)

Arestas:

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

**1ª DFS em `G`** (a partir de `a`, depois `c`, depois `d`):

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

![Tempos de descoberta e término no exemplo de SCC](img/grafos/grafo-scc-tempos.png)

**Post em ordem decrescente:** `d (16), f (15), h (14), g (12), c (8), a (6), b (5), e (4)`.

**2ª DFS em `G^R`** nessa ordem:
- a partir de `d`: `d → g → f → h` (e volta) → SCC `{d, g, f, h}`;
- a partir de `c`: `c` → SCC `{c}`;
- a partir de `a`: `a` → SCC `{a}`;
- a partir de `b`: `b ↔ e` → SCC `{b, e}`.

**SCCs:** `{d, g, f, h}`, `{c}`, `{a}`, `{b, e}`.

**Grafo das SCCs:**

```
{a} → {b,e}
{c} → {b,e}
{d,g,f,h} → {b,e}, {c}
```

- `{a}` e `{d,g,f,h}` são **fontes** (ninguém entra).
- `{b,e}` é **sorvedouro** (ninguém sai).

O traço completo, com as duas DFS passo a passo, está em [`passo-a-passo/4-Grafos/5-grafos-fortemente-conectados.md`](passo-a-passo/4-Grafos/5-grafos-fortemente-conectados.md).

### Como cai na prova

1. Faça a **primeira DFS** e anote `d/f` de cada vértice.
2. Ordene os vértices por `f` **decrescente**.
3. **Inverta** todas as arestas (`G^R`).
4. Faça a **segunda DFS** em `G^R` nessa ordem; **cada árvore** é uma SCC.
5. Se pedirem o grafo das SCCs, contraia cada SCC e desenhe as arestas entre componentes.

**Erros comuns:** usar `post` crescente; esquecer de inverter as arestas; achar que a ordem das SCCs na resposta é única (não é); confundir SCC com "componente conexa" do grafo não dirigido.

### Exercício para fixar

No grafo a–h, refaça a segunda DFS **na ordem decrescente de `post`**. Depois, tente começar por `b` (SCC `{b,e}`) e explique por que, em `G^R`, `b` alcança outras SCCs — é por isso que a ordem decrescente é essencial. A ideia e o caminho da pasta estão em `resumos/codigo/exercicio-24-grafos/`.

---

## 6. Ordenação topológica

### DAG e ordem topológica

- **DAG** (*Directed Acyclic Graph*): grafo dirigido **sem ciclo**.
- **Restrição de precedência:** aresta `(vi, vj)` significa que `vi` deve ocorrer **antes** de `vj`.
- **Ordem topológica:** ordenação dos vértices tal que, para toda aresta `(u,v)`, `u` aparece **antes** de `v`.

**Lemas (slides):**
1. Se `G` tem ordem topológica, então `G` é um **DAG**.
2. Se `G` é um DAG, então `G` tem **algum vértice sem arestas entrando** (fonte).
3. Se `G` é um DAG, então `G` tem **ordem topológica**.

**Não é única:** um DAG pode ter várias ordens topológicas válidas.

### Algoritmo (forma dos slides)

```
count[v] ← número de arestas que entram em v (indegree)
i ← 0
While i < n
   v ← nó com o menor count em G
   i++
   If count[v] > 0
      Return "G não é um DAG"
   End If
   Adicione v à ordem topológica
   Remova v de G
   Atualize count para os vizinhos de v
End
```

> O slide chama `count` de "degree"; aqui é o **grau de entrada restante** (indegree), não o grau total.

**Versão com conjunto `S` de candidatos (a que o professor usa), `O(n + m)`:**
1. Calcule `count[v]` = indegree de cada vértice.
2. Coloque em `S` todos os vértices com `count[v] = 0`.
3. Enquanto `S` não vazio:
   - retire `u` de `S`, coloque na ordem;
   - para cada `v` em `Adj[u]`: `count[v]--`; se virar `0`, coloque em `S`.
4. Se a ordem tiver menos de `n` vértices, **há ciclo** (não é DAG).

**Complexidades do slide:**
- `count` em **vetor**, escolhendo o mínimo por varredura: `O(n² + m)`.
- `count` em **heap**: `O(n log n + m log n)`.
- Com **conjunto `S`** dos zeros: `O(n + m)`.

### Exemplo do professor (v1–v7)

> A aula resolve o **mesmo DAG três vezes**: (1) **indução** — apaga o nó sem setas chegando; (2) **vetor de contadores** — varre o menor; (3) **conjunto `S` de candidatos** — pega o primeiro de `S`. O bloco abaixo é a versão (3), que é `O(n+m)`; a versão (2) está no traço completo.

![DAG do exemplo de ordenação topológica](img/grafos/grafo-topologico.png)

Arestas:

```
v1 → v4, v5, v7
v2 → v3, v5, v6
v3 → v4, v5
v4 → v5
v5 → v6, v7
v6 → v7
```

> **Atenção:** `v4` só aponta para `v5`; **não existe** `v4 → v7`. O `v7` recebe de `v1`, `v5` e `v6` (3 setas).

**Contadores iniciais:**

```
count = [v1:0, v2:0, v3:1, v4:2, v5:4, v6:2, v7:3]
```

**Conjunto de candidatos inicial `S = {v1, v2}`:**

```
remove v1 -> ordem=[v1]; v4:2->1, v5:4->3, v7:3->2; S={v2}
remove v2 -> ordem=[v1,v2]; v3:1->0 (entra), v5:3->2, v6:2->1; S={v3}
remove v3 -> ordem=[v1,v2,v3]; v4:1->0 (entra), v5:2->1; S={v4}
remove v4 -> ordem=[...,v4]; v5:1->0 (entra); S={v5}
remove v5 -> ordem=[...,v5]; v6:1->0 (entra), v7:2->1; S={v6}
remove v6 -> ordem=[...,v6]; v7:1->0 (entra); S={v7}
remove v7 -> ordem=[v1,v2,v3,v4,v5,v6,v7]
```

**Ordem final:** `v1, v2, v3, v4, v5, v6, v7`.

![Ordem topológica final e o mesmo DAG](img/grafos/grafo-topologico-final.png)

**Outra ordem válida (variação nossa, não é da aula):** começando por `v2`, obtemos `v2, v1, v3, v4, v5, v6, v7`. As duas respeitam todas as arestas; a ordem não é única.

O traço completo, com a ordem e a detecção de ciclo, está em [`passo-a-passo/4-Grafos/4-ordenacao-topologica.md`](passo-a-passo/4-Grafos/4-ordenacao-topologica.md).

### Como cai na prova

1. Liste as arestas e calcule o **indegree** de cada vértice ("grau" = setas que chegam).
2. Coloque os zeros no conjunto `S` de candidatos (ou escolha o de menor `count`).
3. Remova um zero, escreva na ordem e **decremente** os vizinhos.
4. Se um vizinho virar zero, ele entra em `S`.
5. Se em algum passo **nenhum** `count` for zero, **há ciclo** (não é DAG).

### Exercício para fixar

Acrescente a aresta `v7 → v1` ao DAG e mostre em que ponto o algoritmo "trava" (nenhum `count` zero), concluindo que o grafo tem ciclo. A ideia e o caminho da pasta estão em `resumos/codigo/exercicio-24-grafos/`.

---

## 7. Resumo de complexidades e checklist

| Algoritmo | Estrutura auxiliar | Complexidade (lista) | O que mostrar na prova |
|---|---|---|---|
| **BFS** | fila | `O(n + m)` | fila, visitados, camadas, árvore |
| **DFS** | pilha/recursão | `O(n + m)` | chamadas abertas, árvore, arestas utilizadas/não utilizadas; `d/f` se pedirem SCC |
| **Flood fill** | fila ou pilha | `O(P)` pixels | grade pintada, fila/pilha, mancha |
| **SCC (Kosaraju)** | duas DFS + `G^R` | `O(n + m)` | `pre/post`, `G^R`, árvores da 2ª DFS |
| **Ordenação topológica** | conjunto `S` de candidatos | `O(n + m)` | `count`, `S`, ordem, detecção de ciclo |

**Checklist final:**
- BFS: marcar visitado **ao enfileirar**; a árvore depende da ordem de `Adj`.
- DFS: no não dirigido, toda aresta não-árvore é **de retorno** (o professor chama de **"não utilizada"**); `d/f` são tempos, não distâncias.
- Flood fill: só pinta a **componente conexa** do pixel inicial; começa só se o pixel tem a cor alvo.
- SCC: primeira DFS em `G`, segunda em `G^R` na ordem **decrescente de `post`**; cada árvore é uma SCC.
- Topológica: `count` é **indegree**; se em algum passo nenhum `count` for zero, há ciclo; a ordem **não é única**.

---

## 8. Exercício para fixar (consolidado)

**Pasta:** `resumos/codigo/exercicio-24-grafos/`

**Ideia:** dado um grafo dirigido pequeno (por exemplo, o grafo a–h deste resumo) e uma grade de pixels, resolver à mão:
1. BFS e DFS a partir de um vértice, mostrando fila/pilha, tempos e árvore;
2. flood fill na grade, mostrando a ordem dos pixels pintados;
3. SCC pelo algoritmo de Kosaraju, mostrando `post`, `G^R` e as árvores;
4. ordenação topológica de um DAG, mostrando `count`, fila e ordem final.

> **Sem código:** o objetivo é treinar o **traço à mão**, que é o formato da prova.
