# Flood fill — passo a passo

> **Questões de prova:** [`6-simulado-grafos.md`](6-simulado-grafos.md) (5 questões de traço + 1 conceitual).
> **Versão enxuta:** [`6.1-grafos-enxuto.md`](6.1-grafos-enxuto.md).
> **Teoria:** [`10-Grafos.md`](../../10-Grafos.md).

## A ideia em uma frase

**Flood fill = BFS/DFS nos pixels.** Cada pixel é um nó; os vizinhos são cima, baixo, esquerda e direita (4, não 8). Pinte a componente conexa da cor alvo.

## Exercício (grade do professor)

**Enunciado:** faça o flood fill na grade abaixo. Use **BFS** a partir de `(1,3)` e **DFS** a partir de `(3,2)`, com vizinhos na ordem **cima, baixo, esquerda, direita**. Mostre a fila/chamadas, a ordem de pintura e a grade final.

```
7 colunas (0..6), 5 linhas (0..4)

linha 0:  # # # # # # #
linha 1:  # # . . . # #
linha 2:  # # . . # # #
linha 3:  # # . . # # #
linha 4:  # # # # # # #
```

![Grade 7×5 do slide, com a mancha verde original](../../img/grafos/flood-fill-grade-verde.png)

- `#` = outra cor/fora da mancha; `.` = cor alvo; `B` = já pintado.
- **Pixels da mancha:** `(1,2), (1,3), (1,4), (2,2), (2,3), (3,2), (3,3)`.
- **Vizinhos:** cima, baixo, esquerda, direita.

## Receita

1. Se o pixel inicial **não** tem a cor alvo, pare.
2. Marque/pinte o pixel ao entrar.
3. **BFS:** `Q = [início]`; retire do início; para cada vizinho na ordem, se estiver dentro da grade, tiver a cor alvo e não foi visitado, marque e enfileire.
4. **DFS:** `FloodFill(r,c)`; pinte; para cada vizinho na mesma ordem, se estiver dentro, tiver a cor alvo e não foi visitado, chame `FloodFill`.
5. A ordem dos vizinhos muda a **ordem de visita**, não o conjunto pintado.

> **Marque ao enfileirar/chamar**, não ao retirar. Assim o pixel não entra várias vezes.

## Traço (BFS)

| passo | `u` | `Adj[u]` | entra | `Q` depois | ordem |
|---|---|---|---|---|---|
| 1 | (1,3) | (0,3)#, (2,3)., (1,2)., (1,4). | (2,3), (1,2), (1,4) | `[(2,3),(1,2),(1,4)]` | (1,3) |
| 2 | (2,3) | (1,3)B, (3,3)., (2,2)., (2,4)# | (3,3), (2,2) | `[(1,2),(1,4),(3,3),(2,2)]` | (1,3),(2,3) |
| 3 | (1,2) | (0,2)#, (2,2) já na fila, (1,1)#, (1,3)B | — | `[(1,4),(3,3),(2,2)]` | (1,3),(2,3),(1,2) |
| 4 | (1,4) | (0,4)#, (2,4)#, (1,3)B, (1,5)# | — | `[(3,3),(2,2)]` | (1,3),(2,3),(1,2),(1,4) |
| 5 | (3,3) | (2,3)B, (4,3)#, (3,2)., (3,4)# | (3,2) | `[(2,2),(3,2)]` | (1,3),(2,3),(1,2),(1,4),(3,3) |
| 6 | (2,2) | (1,2)B, (3,2) já na fila, (2,1)#, (2,3)B | — | `[(3,2)]` | (1,3),(2,3),(1,2),(1,4),(3,3),(2,2) |
| 7 | (3,2) | (2,2)B, (4,2)#, (3,1)#, (3,3)B | — | `[]` | (1,3),(2,3),(1,2),(1,4),(3,3),(2,2),(3,2) |

**Ordem BFS:** `(1,3), (2,3), (1,2), (1,4), (3,3), (2,2), (3,2)`.

## Traço (DFS)

> **Como ler:** `↓` = chamada (entra na pilha); `↑` = retorno (fecha a chamada). A DFS é recursiva; os pixels fora da mancha ou já visitados não geram chamada.

```
FloodFill(3,2)      pinta (3,2)
  ↓ FloodFill(2,2)      pinta (2,2)
    ↓ FloodFill(1,2)      pinta (1,2)
      ↓ FloodFill(1,3)      pinta (1,3)
        ↓ FloodFill(2,3)      pinta (2,3)
          ↓ FloodFill(3,3)      pinta (3,3)
          ↑ volta de (3,3)
        ↑ volta de (2,3)
        ↓ FloodFill(1,4)      pinta (1,4)
        ↑ volta de (1,4)
      ↑ volta de (1,3)
    ↑ volta de (1,2)
  ↑ volta de (2,2)
↑ volta de (3,2)
```

**Ordem DFS:** `(3,2), (2,2), (1,2), (1,3), (2,3), (3,3), (1,4)`.

## Resposta

- **Pintados:** os 7 pixels da mancha.
- **Ordem BFS:** `(1,3), (2,3), (1,2), (1,4), (3,3), (2,2), (3,2)`.
- **Ordem DFS:** `(3,2), (2,2), (1,2), (1,3), (2,3), (3,3), (1,4)`.
- **Grade final:**

```
# # # # # # #
# # B B B # #
# # B B # # #
# # B B # # #
# # # # # # #
```

![A mesma grade depois do flood fill (azul)](../../img/grafos/flood-fill-grade.png)

- **BFS × DFS:** pintam a **mesma** componente; muda só a ordem. A BFS cresce em camadas; a DFS mergulha e volta.

## Se pedir

- **4 ou 8 vizinhos:** a prova deve dizer. 8 inclui diagonais e pode “vazar” por quinas; 4 é o padrão.
- **DFS iterativa:** se a prova pedir pilha explícita, a ordem pode mudar; o conjunto pintado é o mesmo. A versão acima é recursiva, para comparar com o [`2-dfs.md`](2-dfs.md).
- **Complexidade:** `O(P)`, onde `P` é o número de pixels da mancha; memória `O(P)`.
- **Pixel inicial com outra cor:** não pinta nada.
- **Outra mancha separada:** não é pintada; flood fill só alcança a componente do início.
- **Por que não varrer por linhas:** o “olho” da figura engana a varredura; BFS/DFS contornam o obstáculo.

---

## Outra forma: fila desenhada (sem tabela)

**Enunciado:** faça o flood fill na grade abaixo com **BFS** a partir de `(1,3)`, usando vizinhos cima, baixo, esquerda, direita. Mostre a fila e a ordem de pintura.

![Grade 7×5 do slide, com a mancha verde original](../../img/grafos/flood-fill-grade-verde.png)

```
7 colunas (0..6), 5 linhas (0..4)

linha 0:  # # # # # # #
linha 1:  # # . . . # #
linha 2:  # # . . # # #
linha 3:  # # . . # # #
linha 4:  # # # # # # #
```

- **Pixels da mancha:** `(1,2), (1,3), (1,4), (2,2), (2,3), (3,2), (3,3)`.
- **Vizinhos:** cima, baixo, esquerda, direita.

A mesma **BFS** do traço acima, só escrevendo a fila a cada passo:

```
Q = [(1,3)]                              L0
tira (1,3); entram (2,3), (1,2), (1,4)   L1
Q = [(2,3), (1,2), (1,4)]

tira (2,3); entram (3,3), (2,2)          L2
Q = [(1,2), (1,4), (3,3), (2,2)]

tira (1,2); nenhum novo
Q = [(1,4), (3,3), (2,2)]

tira (1,4); nenhum novo
Q = [(3,3), (2,2)]

tira (3,3); entra (3,2)                  L3
Q = [(2,2), (3,2)]

tira (2,2); nenhum novo
Q = [(3,2)]

tira (3,2); nenhum novo
Q = []
```

**Leitura:**

- `Q` é a fila; o **primeiro** elemento é o próximo a sair.
- `tira u` = processa `u`; `entram v` = vizinhos novos (cor alvo, dentro da grade e não visitados) vão para o **fim**.
- `entram` = arestas de árvore; `nenhum novo` = arestas não utilizadas (vizinhos já na fila/visitados, outra cor ou fora da grade).
- As camadas são a distância em pixels de `(1,3)`: `L0={(1,3)}`, `L1={(2,3),(1,2),(1,4)}`, `L2={(3,3),(2,2)}`, `L3={(3,2)}`.
- No fim, os 7 pixels foram pintados; a grade final é a mesma da seção **Resposta**.
