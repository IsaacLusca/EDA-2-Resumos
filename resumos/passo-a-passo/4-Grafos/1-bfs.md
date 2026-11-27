# BFS — passo a passo

**Como funciona:** a BFS explora o grafo em **camadas**: primeiro o vértice inicial (`L0`), depois todos os vizinhos (`L1`), depois os vizinhos dos vizinhos (`L2`), e assim por diante. A fila garante a ordem "primeiro quem foi descoberto primeiro".

**Fórmulas importantes:**
- **Fila (FIFO):** `Enqueue(S, v)` no **fim**; `Dequeue(S)` tira do **início**. No slide a fila se chama **`S`**; neste resumo usamos `Q` para não confundir com o vértice inicial `s`.
- **Início:** `Q = [s]`; `visitado[s] = verdadeiro`.
- **Descoberta:** ao retirar `u` da fila, para cada `v` em `Adj[u]`:
  - se `v` **não** foi visitado → `visitado[v] = verdadeiro`, `Q += [v]`, **aresta de árvore** `(v,u)` no slide (aqui escrevemos `u-v`), `camada[v] = camada[u] + 1`;
  - se `v` já foi visitado → **não** faz nada (o professor pinta a aresta de **amarelo** como "descartada").
- **Marcar visitado ao enfileirar** (não ao desenfileirar) evita que o mesmo vértice entre várias vezes na fila.
- **Camadas:** `L0 = {s}`; `Li+1` = vértices descobertos a partir de `Li`.
- **Propriedade:** se `(x,y)` é aresta, `|camada[x] − camada[y]| ≤ 1`.
- **Complexidade:** lista de adjacência `O(n + m)`; matriz `O(n²)`.
- **Grafo desconexo:** quando a fila esvazia, o `for` externo reinicia no próximo vértice não visitado; cada reinício gera uma nova árvore da floresta BFS.

**Convenção do traço:** `Q` é a fila; os números dentro de `Q` são **vértices**. A árvore é indicada por `u-v` (aresta de árvore).

> **O pseudocódigo do slide não guarda `camada[v]`.** O vetor de camadas abaixo é a **leitura do traço** (a BFS garante as camadas), não uma linha do algoritmo.

**Legenda das cores da videoaula** (o professor não enuncia, mas usa):

| Cor | Significado |
|---|---|
| **verde** | nó/aresta ainda não explorado |
| **bege** | nó já visitado |
| **vermelho** | aresta de **árvore** (usada para descobrir o nó) |
| **amarelo** | aresta **descartada** (o `else` didático que ele inventa; **não** está no pseudocódigo) |

### Três assinaturas da busca (Aula 04)

O professor separa três versões do mesmo algoritmo:

| Versão | O que faz |
|---|---|
| `BFS(G)` | percorre o grafo inteiro; quando a fila esvazia, reinicia no próximo não visitado → **floresta** (uma árvore por componente) |
| `BFS(G, s)` | parte de `s` e **não reinicia**; visita só a componente de `s` |
| `BFS(G, s, t)` | parte de `s` e **para quando descobre `t`** (o alvo) |

> O mesmo vale para a DFS. Na prova, veja qual assinatura o enunciado pede: floresta completa, componente de `s` ou caminho até `t`.
>
> **Detalhe de implementação:** em `BFS(G,s,t)`, o professor para quando **alcança/descobre** `t`. Se a parada fosse só ao **desenfileirar** `t`, com fila FIFO o `2` poderia ser expandido antes do `3` e a árvore teria também `2-4` e `2-5`; o desenho dele mostra só `1 -> 2,3`, coerente com a parada na descoberta.

---

## Grafo dos slides

![Grafo do exemplo de BFS/DFS](../../img/grafos/grafo-bfs-dfs.png)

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

> A ordem de `Adj` é a usada nos slides do professor. Se a prova der outra ordem, a árvore BFS muda; o **conjunto de camadas** não muda.

---

## Exemplo 1 (do professor): BFS a partir de `1`

### Passo a passo

```
Início
  Q = [1]
  visitados = {1}
  árvore = ∅
  camada[1] = 0

Passo 1: u = 1; Q = []
  Adj[1] = [4, 5, 2]
    4 não visitado -> visitados = {1,4}; Q = [4];   árvore += 1-4; camada[4] = 1
    5 não visitado -> visitados = {1,4,5}; Q = [4,5]; árvore += 1-5; camada[5] = 1
    2 não visitado -> visitados = {1,4,5,2}; Q = [4,5,2]; árvore += 1-2; camada[2] = 1

Passo 2: u = 4; Q = [5, 2]
  Adj[4] = [1, 5, 2]
    1 já era a aresta de árvore 1-4 -> nada
    5 visitado -> aresta 4-5 AMARELA (descartada)
    2 visitado -> aresta 4-2 AMARELA (descartada)

Passo 3: u = 5; Q = [2]
  Adj[5] = [1, 4]
    1 visitado (aresta 1-5 é de árvore) -> nada
    4 visitado (aresta 4-5 já está amarela) -> nada

Passo 4: u = 2; Q = []
  Adj[2] = [1, 4, 6]
    1 visitado (aresta 1-2 é de árvore) -> nada
    4 visitado (aresta 4-2 já está amarela) -> nada
    6 não visitado -> visitados = {1,2,4,5,6}; Q = [6]; árvore += 2-6; camada[6] = 2

Passo 5: u = 6; Q = []
  Adj[6] = [2]
    2 visitado (aresta 2-6 é de árvore) -> nada

Fim da componente; Q vazia.
```

O slide mostra a fila após cada clique; a sequência `[1] → [] → [4] → [4,5] → [4,5,2] → [5,2] → [2] → [] → [6] → []` é exatamente a acima.

### Segunda componente (o `for` externo reinicia)

```
Próximo não visitado: 3
  Q = [3]; visitados += 3; camada[3] = 0

Passo 6: u = 3; Q = []
  Adj[3] = [7]
    7 não visitado -> visitados += 7; Q = [7]; árvore += 3-7; camada[7] = 1

Passo 7: u = 7; Q = []
  Adj[7] = [3]
    3 visitado (aresta 3-7 é de árvore) -> nada

Fim; Q vazia.
```

### Resultado

```
Ordem de visita: 1, 4, 5, 2, 6, 3, 7

Camadas:
  componente {1,2,4,5,6}:  L0 = {1}
                            L1 = {4, 5, 2}
                            L2 = {6}
  componente {3,7}:        L0 = {3}
                            L1 = {7}

Árvore BFS: 1-4, 1-5, 1-2, 2-6, 3-7
Arestas que NÃO são de árvore: 4-5, 4-2 (pintadas de AMARELO = descartadas)
  (ligam vértices da mesma camada; a BFS não as usa para descobrir ninguém)

Floresta BFS: 2 árvores (raiz 1 e raiz 3)
  árvore 1: 1 -> 4, 5, 2;  2 -> 6
  árvore 2: 3 -> 7

Distâncias a partir de 1:
  d(1)=0; d(4)=d(5)=d(2)=1; d(6)=2
  3 e 7: não alcançáveis a partir de 1 (outra componente)
```

O professor fecha dizendo que o resultado é uma **floresta de 2 árvores**.

---

## Camadas e distância (figura do CLRS — 36:23 a 38:05)

![Árvore BFS em camadas: grafo original, árvore e níveis L0..L3](../../img/grafos/bfs-camadas.png)

Nesse outro exemplo (8 nós), a BFS a partir de `1` dá:

```
L0 = {1}
L1 = {2, 3}
L2 = {4, 5, 7, 8}
L3 = {6}

Árvore: 1-2, 1-3, 2-4, 2-5, 3-7, 3-8, 5-6
Arestas não usadas (tracejadas): 2-3, 3-5
```

- **Propriedade:** se `(x,y)` é aresta, os níveis diferem no máximo 1. É o caso de `2-3` (mesmo nível) e `3-5` (níveis 1 e 2); elas não viram arestas de árvore porque o outro nó **já foi descoberto** antes.
- **Macete da distância:** para achar a distância de `1` a `5`, **suba na árvore** de `5` até `1` e conte as arestas: `5 → 2 → 1` = **2**. Vale para qualquer nó: a distância é a profundidade na árvore BFS.
- O professor reforça que essa é **uma** árvore possível; com outra ordem de `Adj`, as arestas descartadas mudam, mas as camadas não.

---

## Exemplo 2 (variação extra, **não** resolvida na aula): BFS a partir de `4`

> O vídeo só comenta que, mudando o início, a árvore muda; este segundo traço é material extra do resumo para treinar a variação.

Aqui a ordem de `Adj[4]` é `[1, 5, 2]` (a mesma do slide).

```
Início
  Q = [4]; visitados = {4}; camada[4] = 0

Passo 1: u = 4; Q = []
  Adj[4] = [1, 5, 2]
    1 -> Q = [1];   árvore += 4-1; camada[1] = 1
    5 -> Q = [1,5]; árvore += 4-5; camada[5] = 1
    2 -> Q = [1,5,2]; árvore += 4-2; camada[2] = 1

Passo 2: u = 1; Q = [5, 2]
  Adj[1] = [4, 5, 2] -> todos visitados

Passo 3: u = 5; Q = [2]
  Adj[5] = [1, 4] -> todos visitados

Passo 4: u = 2; Q = []
  Adj[2] = [1, 4, 6]
    6 -> Q = [6]; árvore += 2-6; camada[6] = 2

Passo 5: u = 6; Q = []
  Adj[6] = [2] -> visitado

Segunda componente: 3 -> 7 (igual ao exemplo 1)
```

**Resultado:**

```
Ordem de visita: 4, 1, 5, 2, 6, 3, 7

Camadas:
  L0 = {4}
  L1 = {1, 5, 2}
  L2 = {6}

Árvore BFS: 4-1, 4-5, 4-2, 2-6, 3-7
Arestas que NÃO são de árvore: 1-5, 1-2
```

### Comparação com o Exemplo 1

| Início | Árvore BFS | Camadas |
|---|---|---|
| 1 | `1-4, 1-5, 1-2, 2-6, 3-7` | `{1} / {4,5,2} / {6}` |
| 4 | `4-1, 4-5, 4-2, 2-6, 3-7` | `{4} / {1,5,2} / {6}` |

As **camadas** são as mesmas (o grafo é o mesmo e as distâncias se preservam), mas a **árvore** muda: quem é pai de quem depende de **quem começou** e da **ordem de `Adj`**.

### Exemplo narrado na Aula 04 (sem desenho passo a passo)

Na aula de "Tipos de Busca", o professor narra um exemplo maior, mas **não traça** no slide: grafo da página 3 (8 nós, 11 arestas, incluindo `7-8`) mais as componentes `9-10` e `11-12-13`, total `n=13`, `m=14`.

```
BFS(G): raízes 1, 9, 11 (uma por componente)
Ordem falada no componente do 1: 1, 2, 3, 4, 5, 7, 8, 6

Árvore:
  1 -> 2, 3
  2 -> 4, 5
  3 -> 7, 8
  5 -> 6
  9 -> 10
  11 -> 12 -> 13

Arestas descartadas: 2-3, 3-5, 4-5, 7-8
```

Ele usa esse exemplo para distinguir `BFS(G)` (floresta inteira) de `BFS(G,1)` (só a componente do 1) e de `BFS(G,1,3)` (para ao descobrir o 3). A ordem falada confere com a simulação; como não há fila desenhada, não é um traço de prova — é uma conferência conceptual.

---

## Variações de decisão

1. **Ordem de `Adj[1]` diferente** (ex.: `[2,4,5]`):
   - a árvore vira `1-2, 1-4, 1-5, 2-6, 3-7`;
   - a fila e a ordem de visita mudam, mas as camadas continuam `{1} / {4,5,2} / {6}`.
2. **Início em outro vértice** (ex.: 4): muda a raiz e a árvore, como no Exemplo 2.
3. **Grafo desconexo:** o `for` externo reinicia no próximo não visitado; a floresta BFS tem uma árvore por componente.
4. **Aresta entre camadas adjacentes:** é comum e **não** é de árvore; a BFS só usa a aresta que descobre o vértice.

---

## Resumo do formato para a prova

```
Início: Q=[s], visitados={s}

Enquanto Q não vazia:
  u = Dequeue(Q)
  para cada v em Adj[u]:
    se v não visitado:
      visitados += v
      Q += v
      árvore += u-v
      camada[v] = camada[u] + 1

Fim: mostrar ordem, camadas, árvore e distâncias.
```
