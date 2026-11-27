# DFS — passo a passo

**Como funciona:** a DFS mergulha o máximo possível em cada caminho: ao entrar em `v`, marca `v`, visita um vizinho não visitado e **abre uma chamada `DFS-Visit`** nele; quando não há mais vizinho novo, **fecha a chamada** e volta para quem chamou (**backtracking**). As chamadas abertas formam o **caminho atual** (a pilha de recursão).

**Fórmulas importantes:**
- **Chamadas abertas (`P`):** a chamada recursiva **abre**; o retorno **fecha**. O professor chama de "abrir/fechar a chamada"; o anel interno no nó indica que a chamada está aberta.
- **Aresta utilizada (vermelha):** aresta que descobre um nó novo ("insira aresta `(v,w)` na árvore").
- **Aresta não utilizada (creme):** vizinho já visitado; o professor diz "marca a aresta como **não utilizada**". No grafo **não dirigido**, ela é tecnicamente uma **aresta de retorno** (liga a um ancestral).
- **Tempo (`d/f`):** `d[v]` = descoberta; `f[v]` = término. **A aula do professor não usa `d/f`**; é uma numeração extra, usada depois em SCC. O traço principal abaixo é o da aula; a tabela `d/f` fica como bloco opcional.
- **Teorema:** se `T` é a árvore DFS e `vw` é aresta, com `v` visitado antes de `w`, então `v` é **ancestral** de `w` em `T`. Por isso toda aresta descartada é "vertical".
- **Componentes:** o `DFS(G)` externo reinicia em cada vértice não visitado; cada árvore da floresta é uma **componente conectada** (no não dirigido).
- **Complexidade:** lista `O(n + m)`; matriz `O(n²)`.

**Convenção do traço:** `P` = **chamadas abertas** (não é uma pilha desenhada na aula; é a leitura do anel interno). `d/f` são tempos (não são distâncias). Arestas de árvore são indicadas por `u-v`.

### Três assinaturas da busca (Aula 04)

| Versão | O que faz |
|---|---|
| `DFS(G)` | percorre o grafo inteiro; cada reinício gera uma nova árvore → **floresta** (uma árvore por componente) |
| `DFS(G, s)` | parte de `s` e **não reinicia**; visita só a componente de `s` |
| `DFS(G, s, t)` | parte de `s` e **para quando encontra `t`** (o alvo) |

> O mesmo vale para a BFS. Na prova, veja qual assinatura o enunciado pede: floresta completa, componente de `s` ou caminho até `t`.

**Legenda das cores da videoaula** (Aula 03):

| Elemento | Significado |
|---|---|
| **verde** | nó ainda não visitado |
| **bege** | nó visitado |
| **anel interno** | chamada `DFS-Visit` **aberta** (está no caminho atual) |
| **vermelho** | aresta **utilizada** (inserida na árvore) |
| **creme** | aresta examinada e **não utilizada** (descartada) |
| **caixinha amarela** | chamada corrente, ex.: `DFS-Visit(G, 4)`, ou linha do pseudocódigo em execução |

---

## Grafo dos slides

![Grafo do exemplo de DFS](../../img/grafos/grafo-bfs-dfs.png)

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

> **Não existe ordem entre os vizinhos:** o professor escolhe "quem ele achar primeiro na lista de adjacência". A ordem acima é a usada nos slides; outra ordem muda a árvore, mas não o conjunto de componentes.

---

## Exemplo 1 (do professor, 03:57–13:10): DFS a partir de `1`

### Passo a passo (no vocabulário da aula)

```
DFS(G): 1 não visitado -> ABRE DFS-Visit(1)          P=[1]
  marca 1 como visitado (bege)
  Adj[1] = [4, 5, 2]
  4 não visitado -> aresta 1-4 UTILIZADA (vermelha)
    ABRE DFS-Visit(4)                                  P=[1,4]
      marca 4 como visitado
      Adj[4] = [1, 5, 2]
      1 já visitado (a aresta 1-4 já é de árvore)
      5 não visitado -> aresta 4-5 UTILIZADA (vermelha)
        ABRE DFS-Visit(5)                              P=[1,4,5]
          marca 5 como visitado
          Adj[5] = [1, 4]
          1 já visitado -> DESCARTA 1-5 (não utilizada, creme)
          4 já visitado (é o pai)
          FECHA DFS-Visit(5) -> volta para 4           P=[1,4]
      2 não visitado -> aresta 4-2 UTILIZADA (vermelha)
        ABRE DFS-Visit(2)                              P=[1,4,2]
          marca 2 como visitado
          Adj[2] = [1, 4, 6]
          1 já visitado -> DESCARTA 1-2 (creme)
          4 já visitado (é o pai)
          6 não visitado -> aresta 2-6 UTILIZADA (vermelha)
            ABRE DFS-Visit(6)                          P=[1,4,2,6]
              marca 6 como visitado
              Adj[6] = [2] -> 2 já visitado (pai)
              FECHA DFS-Visit(6) -> volta para 2       P=[1,4,2]
          FECHA DFS-Visit(2) -> volta para 4           P=[1,4]
      FECHA DFS-Visit(4) -> volta para 1               P=[1]
  5 já visitado (1-5 já está creme)
  2 já visitado (1-2 já está creme)
  FECHA DFS-Visit(1) -> volta para DFS(G)              P=[]

DFS(G): próximo não visitado: 3
  ABRE DFS-Visit(3)                                    P=[3]
    marca 3 como visitado
    Adj[3] = [7]
    7 não visitado -> aresta 3-7 UTILIZADA (vermelha)
      ABRE DFS-Visit(7)                                P=[3,7]
        marca 7 como visitado
        Adj[7] = [3] -> 3 já visitado (pai)
        FECHA DFS-Visit(7) -> volta para 3             P=[3]
    FECHA DFS-Visit(3) -> volta para DFS(G)            P=[]
```

### Resultado (como o professor lê)

```
Árvore (vermelha): 1-4, 4-5, 4-2, 2-6  |  3-7
Arestas não utilizadas (creme): 1-5, 1-2

Leitura hierárquica:
  1 é raiz; 4 é filho do 1;
  5 e 2 são filhos do 4; 6 é filho do 2.
  A segunda árvore tem raiz 3 e filho 7.

Sequência de visita: 1, 4, 5, 2, 6, 3, 7
Floresta: T1 (raiz 1) e T2 (raiz 3)
Componentes: {1,2,4,5,6} e {3,7}
```

### Numeração de tempo `d/f` (opcional — não aparece na aula)

A aula **não** usa tempos; o slide `DFS-Visit` não tem `tempo++`. Esta tabela é a numeração que aparece depois, na parte de **SCC**:

| vértice | d | f |
|---|---|---|
| 1 | 1 | 10 |
| 4 | 2 | 9 |
| 5 | 3 | 4 |
| 2 | 5 | 8 |
| 6 | 6 | 7 |
| 3 | 11 | 14 |
| 7 | 12 | 13 |

> Se a prova seguir o **slide da aula**, mostre só árvore/descartes/ordem. Se seguir o **PDF/Cormen** ou pedir SCC, mostre `d/f`.

---

## Exemplo 2 (variação/tarefa — **não** resolvido na aula): DFS a partir de `2`

O professor só faz o exemplo a partir de `1`; no fim, ele sugere "tente outra ordem". Este segundo traço é a variação do resumo.

```
ABRE DFS-Visit(2)                                      P=[2]
  marca 2
  Adj[2] = [1,4,6]
  1 não visitado -> aresta 2-1 UTILIZADA
    ABRE DFS-Visit(1)                                  P=[2,1]
      marca 1
      Adj[1] = [4,5,2]
      4 não visitado -> aresta 1-4 UTILIZADA
        ABRE DFS-Visit(4)                              P=[2,1,4]
          marca 4
          Adj[4] = [1,5,2]
          1 é o pai
          5 não visitado -> aresta 4-5 UTILIZADA
            ABRE DFS-Visit(5)                          P=[2,1,4,5]
              marca 5
              Adj[5] = [1,4]
              1 já visitado -> DESCARTA 1-5 (creme)
              4 é o pai
              FECHA DFS-Visit(5) -> volta para 4       P=[2,1,4]
          2 já visitado -> DESCARTA 2-4 (creme)
          FECHA DFS-Visit(4) -> volta para 1           P=[2,1]
      5 já visitado; 2 é o pai
      FECHA DFS-Visit(1) -> volta para 2               P=[2]
  4 já visitado (2-4 já está creme)
  6 não visitado -> aresta 2-6 UTILIZADA
    ABRE DFS-Visit(6)                                  P=[2,6]
      marca 6; Adj[6]=[2] -> pai
      FECHA DFS-Visit(6) -> volta para 2               P=[2]
  FECHA DFS-Visit(2) -> DFS(G)                         P=[]

DFS(G): próximo não visitado: 3 -> 3-7 (igual ao Exemplo 1)
```

**Resultado:**

```
Árvore: 2-1, 1-4, 4-5, 2-6  |  3-7
Descartadas: 1-5, 2-4
Visita: 2, 1, 4, 5, 6, 3, 7
```

| Início | Árvore DFS | d/f de 1 | d/f de 2 |
|---|---|---|---|
| 1 | `1-4, 4-5, 4-2, 2-6, 3-7` | 1/10 | 5/8 |
| 2 | `2-1, 1-4, 4-5, 2-6, 3-7` | 2/7 | 1/10 |

---

## O que o professor destaca depois do traço

### A DFS não dá o menor caminho

No exemplo, o caminho até `5` pela árvore é `1 → 4 → 5` (2 arestas), mas existe `1 → 5` (1 aresta). A BFS daria o menor caminho; a **DFS não**. Isso é uma diferença central entre as duas buscas.

### Versão iterativa = BFS com pilha

A DFS pode ser implementada com uma **pilha** no lugar da fila da BFS. O risco é **estourar a pilha** do sistema se a recursão for muito profunda.

### Teorema e "Nota" (caminho ≠ ancestralidade)

- **Teorema:** se `vw` é aresta e `v` é visitado antes de `w`, então `v` é **ancestral** de `w` na árvore DFS. É por isso que toda aresta descartada é "vertical" (liga um nó a um ancestral).
- **Nota:** existir **caminho** entre `v` e `w` **não** significa que um é ancestral do outro. Na árvore, eles podem estar em **ramos diferentes**; o teorema vale para **arestas**, não para caminhos quaisquer.

---

## Variações de decisão

1. **Ordem de `Adj` diferente:** em `1`, se `Adj[1] = [2,5,4]`, a DFS desce primeiro para `2` e a árvore muda.
2. **Início diferente:** como no Exemplo 2; a floresta DFS pode ter outra raiz.
3. **Grafo desconexo:** cada reinício do `for` externo cria uma nova árvore (componente).
4. **Grafo dirigido:** além das arestas de árvore e de retorno, podem aparecer arestas **forward** (para descendente já finalizado) e **cross** (para outra subárvore). No não dirigido, toda não-árvore é de retorno.
5. **Recursão x pilha explícita:** o resultado (árvore/ordem) é o mesmo se a pilha for simulada corretamente; o importante é **mergulhar** antes de voltar.

---

## Resumo do formato para a prova

```
DFS(G):
  para todo v:
    se v não visitado: abre DFS-Visit(v)

DFS-Visit(v):
  marca v como visitado
  para cada w em Adj[v]:
    se w não visitado:
      aresta v-w UTILIZADA (vermelha)
      abre DFS-Visit(w)
    senão:
      aresta v-w NÃO UTILIZADA (creme)
  fecha DFS-Visit(v) -> volta para quem chamou
```

Ao final: **árvore/floresta**, **arestas não utilizadas**, **ordem de visita** e **componentes**. Se pedirem SCC/tempos, acrescente `d/f`.
