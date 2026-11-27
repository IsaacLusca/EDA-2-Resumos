# Flood Fill — passo a passo

**Como funciona:** flood fill é uma BFS/DFS no **grafo dos pixels**. Cada pixel é um nó; dois pixels vizinhos (em geral 4: cima, baixo, esquerda, direita) têm aresta. A "mancha" é a **componente conexa** de pixels que têm a **cor alvo**. O algoritmo pinta todos os pixels dessa componente com a **cor nova**.

> **Origem destes traços:** a videoaula do professor **não resolve** um exemplo numérico de flood fill; ela apresenta o problema e descreve o comportamento. Os dois traços abaixo (BFS em `(1,3)` e DFS em `(3,2)`) são **construção nossa sobre a grade do slide**, para treinar o formato da prova.

**Fórmulas importantes:**
- **Vizinhos (4):** `(r−1,c)`, `(r+1,c)`, `(r,c−1)`, `(r,c+1)`.
- **Vizinhos (8):** os 4 anteriores + `(r±1,c±1)`.
- **Condição para entrar:** estar **dentro da grade**, ter a **cor alvo** e **não** ter sido visitado.
- **Marcar ao enfileirar/empilhar** (não ao retirar) evita pintar/visitar o mesmo pixel várias vezes.
- **Início:** se o pixel inicial **não** tem a cor alvo, o algoritmo **não faz nada**.
- **Complexidade:** `O(P)`, onde `P` é o número de pixels da mancha (cada um é visitado uma vez); memória `O(P)` no pior caso.
- **BFS x DFS:** os dois pintam a **mesma** componente; muda apenas a **ordem** em que os pixels são pintados.

**Convenção do traço:**
- Grade do professor: **5 linhas × 7 colunas**.
- Coordenada `(linha, coluna)`, começando em `0`.
- Símbolos: `#` = outra cor/fora da mancha; `.` = cor alvo ainda não pintada; `B` = já pintado; `?` = na fila/pilha.

---

## Como o professor apresenta (Aula 05)

O slide é **estático** (a página 58 do PDF); ele não desenha nem traça passos. Os pontos que ele enfatiza:

1. **Algoritmo ingênuo por linhas:** pintar a linha até achar outra cor, voltar, descer uma linha, repetir; depois fazer para cima. **Problema do "olho":** a linha bate no olho e parece ter acabado, mas há pixels acessíveis do outro lado; a varredura por linha se atrapalha em formas côncavas. É isso que motiva usar BFS/DFS.
2. **Não existe grafo pronto:** a imagem é uma **matriz de pixels**; é preciso **inferir** o grafo (nó = pixel, aresta = vizinho).
3. **4 vizinhos, não 8:** cima, baixo, esquerda, direita. A diagonal é rejeitada porque uma reta fina de 45° "vazaria" a cor para o outro lado. (Na prova, se o enunciado permitir 8, a ideia é a mesma; só muda a lista de vizinhos.)
4. **Controle de bordas:** não sair da matriz; no fim de uma linha, o "próximo" na memória é o começo da linha seguinte; cantos e primeira/última linha têm menos vizinhos.
5. **Vizinho só se mesma cor:** o Paint exige **RGB exato**; o Magic Wand/Photoshop aceita **tolerância**. A aresta existe se a cor é (suficientemente) igual.
6. **Não precisa materializar o grafo:** dá para percorrer direto a matriz, checando os vizinhos em tempo real.
7. **BFS × DFS visual:** a BFS cresce como uma **mancha/bola** em volta do ponto; a DFS pinta de forma **"maluca, desordenada"**, com **backtracking**.
8. **Componentes conectados:** se a BFS retornar `k` árvores, há `k` componentes; flood fill é BFS/DFS trocando a cor.

> **Terminologia:** nesta aula o professor **não** usa as palavras "fila" e "pilha"; ele fala em "busca em largura" e "busca em profundidade". A fila (BFS) e a pilha (DFS) são a **estrutura implícita** da busca que usamos no traço.

---

## Grade do slide

![Grade 7×5 do slide, com a mancha verde original](../../img/grafos/flood-fill-grade-verde.png)

![A mesma grade depois do flood fill (azul)](../../img/grafos/flood-fill-grade.png)

```
7 colunas (0..6), 5 linhas (0..4)

linha 0:  # # # # # # #
linha 1:  # # . . . # #
linha 2:  # # . . # # #
linha 3:  # # . . # # #
linha 4:  # # # # # # #
```

**Pixels da mancha (7):**

```
(1,2), (1,3), (1,4), (2,2), (2,3), (3,2), (3,3)
```

Arestas da mancha (vizinhos 4):

```
(1,2) - (1,3) - (1,4)
  |       |
(2,2) - (2,3)
  |       |
(3,2) - (3,3)
```

> A figura do slide desenha as bolinhas e as linhas exatamente para mostrar que a mancha é um **grafo conexo** de pixels.

---

## Exemplo 1 (traço construído): BFS a partir de `(1,3)`

> O professor não fixa esse nó inicial; ele só aponta "um nó inicial" na mancha. Este é um traço nosso para treinar fila/ordem de pintura.

Ordem dos vizinhos: **cima, baixo, esquerda, direita** (N, S, W, E). A fila é FIFO.

### Passo a passo

```
Início: Q=[(1,3)]; pintados={(1,3)}

tira (1,3); Q=[]
  cima    (0,3): # -> ignora
  baixo   (2,3): . e não visitado -> Q=[(2,3)]
  esquerda(1,2): . e não visitado -> Q=[(2,3),(1,2)]
  direita (1,4): . e não visitado -> Q=[(2,3),(1,2),(1,4)]

tira (2,3); Q=[(1,2),(1,4)]
  cima    (1,3): B -> ignora
  baixo   (3,3): . -> Q=[(1,2),(1,4),(3,3)]
  esquerda(2,2): . -> Q=[(1,2),(1,4),(3,3),(2,2)]
  direita (2,4): # -> ignora

tira (1,2); Q=[(1,4),(3,3),(2,2)]
  cima    (0,2): # -> ignora
  baixo   (2,2): já está na fila -> ignora
  esquerda(1,1): # -> ignora
  direita (1,3): B -> ignora

tira (1,4); Q=[(3,3),(2,2)]
  cima    (0,4): # -> ignora
  baixo   (2,4): # -> ignora
  esquerda(1,3): B -> ignora
  direita (1,5): # -> ignora

tira (3,3); Q=[(2,2)]
  cima    (2,3): B -> ignora
  baixo   (4,3): # -> ignora
  esquerda(3,2): . -> Q=[(2,2),(3,2)]
  direita (3,4): # -> ignora

tira (2,2); Q=[(3,2)]
  cima    (1,2): B -> ignora
  baixo   (3,2): já está na fila -> ignora
  esquerda(2,1): # -> ignora
  direita (2,3): B -> ignora

tira (3,2); Q=[]
  cima    (2,2): B -> ignora
  baixo   (4,2): # -> ignora
  esquerda(3,1): # -> ignora
  direita (3,3): B -> ignora

Fim: 7 pixels pintados.
```

**Ordem de pintura (BFS):**

```
(1,3), (2,3), (1,2), (1,4), (3,3), (2,2), (3,2)
```

### Estados da grade

```
Início (só o pixel inicial):     Depois de (2,3):
# # # # # # #                    # # # # # # #
# # . B . # #                    # # . B . # #
# # . . # # #                    # # . B # # #
# # . . # # #                    # # . . # # #
# # # # # # #                    # # # # # # #

Depois de (1,2):                 Depois de (1,4):
# # # # # # #                    # # # # # # #
# # B B . # #                    # # B B B # #
# # . B # # #                    # # . B # # #
# # . . # # #                    # # . . # # #
# # # # # # #                    # # # # # # #

Depois de (3,3):                 Depois de (2,2):
# # # # # # #                    # # # # # # #
# # B B B # #                    # # B B B # #
# # . B # # #                    # # B B # # #
# # . B # # #                    # # . B # # #
# # # # # # #                    # # # # # # #

Final (depois de (3,2)):
# # # # # # #
# # B B B # #
# # B B # # #
# # B B # # #
# # # # # # #
```

---

## Exemplo 2 (traço construído): DFS a partir de `(3,2)`

> Também é um traço nosso: o professor descreve a DFS com **backtracking**, mas não fixa um pixel nem mostra a pilha.

Ordem dos vizinhos: **cima, baixo, esquerda, direita**. A pilha é LIFO: o último vizinho empilhado é o primeiro a ser explorado.

### Passo a passo

```
Início: P=[(3,2)]; pintados={(3,2)}

desempilha (3,2); P=[]
  cima    (2,2): . -> P=[(2,2)]
  baixo   (4,2): # -> ignora
  esquerda(3,1): # -> ignora
  direita (3,3): . -> P=[(2,2),(3,3)]

desempilha (3,3); P=[(2,2)]
  cima    (2,3): . -> P=[(2,2),(2,3)]
  baixo   (4,3): # -> ignora
  esquerda(3,2): B -> ignora
  direita (3,4): # -> ignora

desempilha (2,3); P=[(2,2)]
  cima    (1,3): . -> P=[(2,2),(1,3)]
  baixo   (3,3): B -> ignora
  esquerda(2,2): já está na pilha -> ignora
  direita (2,4): # -> ignora

desempilha (1,3); P=[(2,2)]
  cima    (0,3): # -> ignora
  baixo   (2,3): B -> ignora
  esquerda(1,2): . -> P=[(2,2),(1,2)]
  direita (1,4): . -> P=[(2,2),(1,2),(1,4)]

desempilha (1,4); P=[(2,2),(1,2)]
  cima    (0,4): # -> ignora
  baixo   (2,4): # -> ignora
  esquerda(1,3): B -> ignora
  direita (1,5): # -> ignora

desempilha (1,2); P=[(2,2)]
  cima    (0,2): # -> ignora
  baixo   (2,2): já está na pilha -> ignora
  esquerda(1,1): # -> ignora
  direita (1,3): B -> ignora

desempilha (2,2); P=[]
  cima    (1,2): B -> ignora
  baixo   (3,2): B -> ignora
  esquerda(2,1): # -> ignora
  direita (2,3): B -> ignora

Fim: 7 pixels pintados.
```

**Ordem de pintura (DFS):**

```
(3,2), (3,3), (2,3), (1,3), (1,4), (1,2), (2,2)
```

**Pilha ao longo do tempo:**

```
[(3,2)] -> [(2,2),(3,3)] -> [(2,2),(2,3)] -> [(2,2),(1,3)]
        -> [(2,2),(1,2),(1,4)] -> [(2,2),(1,2)] -> [(2,2)] -> []
```

A grade final é **a mesma** do Exemplo 1:

```
# # # # # # #
# # B B B # #
# # B B # # #
# # B B # # #
# # # # # # #
```

---

## Comparação BFS x DFS

| | BFS | DFS |
|---|---|---|
| Estrutura | fila (FIFO) | pilha (LIFO) |
| Ordem no exemplo | `(1,3), (2,3), (1,2), (1,4), (3,3), (2,2), (3,2)` | `(3,2), (3,3), (2,3), (1,3), (1,4), (1,2), (2,2)` |
| Resultado | pinta os 7 pixels | pinta os 7 pixels |
| Quando usar | menor caminho em nº de pixels / camadas | simples de implementar; mergulha |

---

## Cuidados e variações

1. **Pixel inicial com cor diferente da alvo:** não pinta nada.
2. **Outra mancha da mesma cor, mas separada:** **não** é pintada; flood fill só alcança a **componente conexa** do início.
3. **Bordas:** sempre testar `0 ≤ r < linhas` e `0 ≤ c < colunas` antes de acessar.
4. **4 ou 8 vizinhos:** a prova deve dizer; 8 inclui diagonais e pode "vazar" por quinas.
5. **Marcar visitado:** se marcar só ao desempilhar, o pixel pode entrar várias vezes na pilha; marque ao empilhar/enfileirar.
6. **Complexidade:** `O(P)` na mancha; se a imagem toda for da cor alvo, `P` = total de pixels.

---

## Resumo do formato para a prova

```
função flood_fill(grade, inicio, cor_alvo, cor_nova):
  se grade[inicio] != cor_alvo: retorne
  Q = [inicio]; visitado[inicio] = true
  enquanto Q não vazia:
    (r,c) = Dequeue(Q)
    grade[r][c] = cor_nova
    para cada (nr,nc) em vizinhos(r,c):
      se dentro da grade e grade[nr][nc] == cor_alvo e não visitado:
        visitado[nr][nc] = true
        Q += (nr,nc)
```

---

## Ligação com componentes conectados

O flood fill é uma BFS/DFS que **pinta** os nós visitados. Se você rodar a busca geral (com o `for` externo) numa imagem, cada **árvore** da floresta é uma **componente conectada** de pixels da mesma cor. É a mesma ideia da Aula 06: o número de árvores da BFS = número de componentes. O professor fecha a Aula 05 dizendo exatamente isso ("se a BFS retornar 12 árvores, há 12 componentes").
