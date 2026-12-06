# BFS — passo a passo

> **Questões de prova:** [`6-simulado-grafos.md`](6-simulado-grafos.md) (5 questões de traço + 1 conceitual).
> **Versão enxuta:** [`6.1-grafos-enxuto.md`](6.1-grafos-enxuto.md).
> **Teoria:** [`10-Grafos.md`](../../10-Grafos.md).

## A ideia em uma frase

**BFS = fila.** Você tira o **primeiro** da fila, olha os vizinhos dele e coloca os vizinhos **novos** no **fim**. A ordem de saída da fila é a ordem de visita; a distância até a origem é a camada.

## Exercício 1 (o do professor)

**Enunciado:** no grafo abaixo, faça a BFS a partir de `1`. Mostre a fila `Q` passo a passo, a ordem de visita, as camadas, a árvore BFS, as arestas não utilizadas, as distâncias e a floresta.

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

![Grafo do exemplo de BFS/DFS](../../img/grafos/grafo-bfs-dfs.png)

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

| passo | `u` | `d[u]` | `Adj[u]` | entra (`d`) | `Q` depois | ordem |
|---|---|---|---|---|---|---|
| 1 | 1 | 0 | 4,5,2 | 4(1), 5(1), 2(1) | `[4,5,2]` | 1 |
| 2 | 4 | 1 | 1,5,2 | — | `[5,2]` | 1,4 |
| 3 | 5 | 1 | 1,4 | — | `[2]` | 1,4,5 |
| 4 | 2 | 1 | 1,4,6 | 6(2) | `[6]` | 1,4,5,2 |
| 5 | 6 | 2 | 2 | — | `[]` | 1,4,5,2,6 |
| 6 | 3 | 0 | 7 | 7(1) | `[7]` | 1,4,5,2,6,3 |
| 7 | 7 | 1 | 3 | — | `[]` | 1,4,5,2,6,3,7 |

## Esquema

![Esquema da BFS: componente do 1 e componente do 3, com camadas, árvore, não utilizadas e distâncias](../../img/grafos/bfs-esquema.svg)

**Como ler a tabela:**

- **Camada (`L`):** `d[u]` é a camada de `u`. Quando `u` descobre `v`, `d[v] = d[u]+1`. No passo 1, 1 tem `d=0` e descobre 4,5,2 com `d=1` → `L1`. No passo 4, 2 tem `d=1` e descobre 6 com `d=2` → `L2`.
- **Árvore:** cada vértice que **entra** pela primeira vez gera uma aresta de árvore `u-v`. Passo 1: `1-4, 1-5, 1-2`; passo 4: `2-6`; passo 6: `3-7`.
- **Não utilizadas:** quando `u` olha um vizinho que **já foi visitado** e não é a aresta que o descobriu, a aresta é descartada. Passo 2: 4 vê 5 e 2 já visitados → `4-5, 4-2`. Passo 3: 5 vê 4 (mesma aresta `4-5`). As únicas novas são `4-5` e `4-2`.
- **Distância:** é a camada: `d(1)=0`, `d(4)=d(5)=d(2)=1`, `d(6)=2`. Para o caminho, siga `pai`: `6 ← 2 ← 1` → `1-2-6`.
- **Floresta:** quando `Q` esvazia e ainda há vértice não visitado, o `for` externo reinicia: 3 é raiz da segunda árvore e descobre 7. Floresta = 2 árvores (raízes 1 e 3).
- **`entra` × `Q`:** `entra` preenchido = descobriu pelo menos um vértice novo; `Q` preenchido = ainda há vértices para processar (da mesma camada ou da próxima). `Q` vazio e `entra` vazio = a árvore atual terminou (**todos os alcançáveis a partir da raiz já foram visitados**); se sobrar vértice, ele é de outra componente e o `for` externo começa outra árvore.

> No segundo componente, o `d` é relativo à nova raiz `3` (a BFS reiniciou). Se a pergunta for “distância a partir de 1”, `3` e `7` são inalcançáveis.

## Resposta

- **Ordem:** `1, 4, 5, 2, 6, 3, 7`
- **Camadas:** `L0={1}`, `L1={4,5,2}`, `L2={6}`; depois `L0={3}`, `L1={7}`
- **Árvore:** `1-4, 1-5, 1-2, 2-6, 3-7`
- **Não utilizadas:** `4-5, 4-2` (ligam vértices da mesma camada)
- **Distâncias de 1:** `d(1)=0`, `d(4)=d(5)=d(2)=1`, `d(6)=2`; `3` e `7` estão em outra componente.
- **Floresta:** 2 árvores (raízes `1` e `3`).

### Exemplo do CLRS (camadas)

![Árvore BFS em camadas: grafo original, árvore e níveis L0..L3](../../img/grafos/bfs-camadas.png)

`L0={1}`, `L1={2,3}`, `L2={4,5,7,8}`, `L3={6}`; árvore `1-2, 1-3, 2-4, 2-5, 3-7, 3-8, 5-6`; não usadas `2-3, 3-5`.

## Exercício 2 (variação: início 4)

**Enunciado:** repita a BFS a partir de `4`. Mostre a fila, a ordem, as camadas, a árvore, as arestas não utilizadas e as distâncias.

## Traço

| passo | `u` | `d[u]` | `Adj[u]` | entra (`d`) | `Q` depois | ordem |
|---|---|---|---|---|---|---|
| 1 | 4 | 0 | 1,5,2 | 1(1), 5(1), 2(1) | `[1,5,2]` | 4 |
| 2 | 1 | 1 | 4,5,2 | — | `[5,2]` | 4,1 |
| 3 | 5 | 1 | 1,4 | — | `[2]` | 4,1,5 |
| 4 | 2 | 1 | 1,4,6 | 6(2) | `[6]` | 4,1,5,2 |
| 5 | 6 | 2 | 2 | — | `[]` | 4,1,5,2,6 |
| 6 | 3 | 0 | 7 | 7(1) | `[7]` | 4,1,5,2,6,3 |
| 7 | 7 | 1 | 3 | — | `[]` | 4,1,5,2,6,3,7 |

## Resposta

- **Ordem:** `4, 1, 5, 2, 6, 3, 7`
- **Camadas:** `L0={4}`, `L1={1,5,2}`, `L2={6}`
- **Árvore:** `4-1, 4-5, 4-2, 2-6, 3-7`
- **Não utilizadas:** `1-5, 1-2`

## Se pedir

- **`BFS(G)` × `BFS(G,s)` × `BFS(G,s,t)`:** a primeira reinicia e gera a floresta; a segunda para na componente de `s`; a terceira para quando **descobre** `t`.
- **Complexidade:** lista `O(V+E)`; matriz `O(V²)`.
- **Cores da aula:** verde = não explorado; bege = visitado; vermelho = aresta de árvore; amarelo = aresta descartada.
- **Outra ordem de `Adj`:** muda a árvore, não as camadas.

---

## A BFS no estilo do DFS (fila)

O DFS usa `↓`/`↑` porque a **pilha** abre e fecha chamadas. A BFS não tem chamadas: ela usa uma **fila**. O equivalente é `→` (entra no fim) e `←` (sai do início). A indentação é a **camada** (`d`), não uma pilha.

```
BFS(G)
  → 1      d=0   Q=[1]
  ← 1            Q=[]
    → 4    d=1   Q=[4]
    → 5    d=1   Q=[4,5]
    → 2    d=1   Q=[4,5,2]
  ← 4            Q=[5,2]
  ← 5            Q=[2]
  ← 2            Q=[]
    → 6    d=2   Q=[6]
  ← 6            Q=[]

  (segunda componente)
  → 3      d=0   Q=[3]
    → 7    d=1   Q=[3,7]
  ← 3            Q=[7]
  ← 7            Q=[]
```

**Leitura:**

- `→ v` = `v` entrou no **fim** da fila (foi descoberto).
- `← u` = `u` saiu do **início** da fila (foi processado).
- `← 1` vem antes de `→ 4,5,2` porque a BFS tira o 1 da fila e **só então** olha os vizinhos dele. É diferente do DFS, que desce para o filho antes de voltar.
- A indentação é a **camada**: 1 e 3 estão em `d=0`; 4, 5, 2 e 7 em `d=1`; 6 em `d=2`.
- A coluna `Q` mostra a fila depois de cada operação; o primeiro elemento é a **frente**.

---

## Outra forma: fila desenhada (sem tabela)

**Enunciado:** no grafo abaixo, faça a BFS a partir de `1`. Mostre a fila `Q` passo a passo, a ordem, as camadas, a árvore, as arestas não utilizadas, as distâncias e a floresta.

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

A mesma BFS, só escrevendo a fila a cada passo:

```
Q = [1]                         L0
tira 1; entram 4, 5, 2          L1
Q = [4, 5, 2]

tira 4; nenhum novo
Q = [5, 2]

tira 5; nenhum novo
Q = [2]

tira 2; entra 6                 L2
Q = [6]

tira 6; nenhum novo
Q = []

(segunda componente)
Q = [3]                         L0
tira 3; entra 7                 L1
Q = [7]

tira 7; nenhum novo
Q = []
```

**Leitura:**

- `Q` é a fila; o **primeiro** elemento é o próximo a sair.
- `tira u` = processa `u`; `entram v` = vizinhos novos vão para o **fim**.
- `entram` = arestas de árvore; `nenhum novo` = arestas não utilizadas (os vizinhos já estavam na fila ou já foram visitados).
- A camada (`L0`, `L1`, `L2`) é a distância até a origem: 1/3 = 0; 4/5/2/7 = 1; 6 = 2.
- Quando `Q=[]` e ainda há vértice não visitado, começa outra componente: 3 é a nova raiz e descobre 7.

**Resultado:** ordem `1, 4, 5, 2, 6, 3, 7`; árvore `1-4, 1-5, 1-2, 2-6, 3-7`; não usadas `4-5, 4-2`; camadas `{1} / {4,5,2} / {6}`; floresta de 2 árvores (raízes `1` e `3`).
