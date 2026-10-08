# Árvore AVL — passo a passo

**Como funciona:** insere como BST; subindo do nó inserido, calcula o **FB** dos nós; o primeiro com **|FB| > 1** é o desbalanceado; resolve com **rotação simples** (mesmo sinal) ou **dupla** (sinais trocados).

**Fórmulas importantes:**
- **FB(nó) = Hd − He** (altura direita menos esquerda) — convenção dos exemplos do material
- AVL: **FB ∈ {−1, 0, +1}** em todo nó; se algum nó sair disso, a árvore **não é AVL**
- **FB positivo → rotações à ESQUERDA; FB negativo → rotações à DIREITA**
- **Caso 1 (simples):** nó com FB = ±2 e o filho **na direção da inserção** com FB de **mesmo sinal** → **1 rotação**
- **Caso 2 (dupla):** sinais **trocados** → rotaciona **o filho** na direção apropriada e depois **o nó** na direção oposta
- As rotações **preservam o percurso em ordem** (a árvore continua BST)

---

## Exemplo 1 (do professor — CASO 1): `[8, 4, 10, 9, 15, 12]`

> Caso 1 do slide: raiz com FB = 2 e filho com FB = 1 (mesmo sinal) → **rotação à esquerda**.

```
Após inserir 8, 4, 10, 9, 15 (ainda balanceada):

        8(FB=1)
      /        \
  4(FB=0)     10(FB=0)
             /        \
          9(FB=0)   15(FB=0)

Insere 12:
        8(FB=2)          <- DESBALANCEOU
      /        \
  4(FB=0)     10(FB=1)   <- mesmo sinal (+2, +1) -> CASO 1
             /        \
          9(FB=0)   15(FB=-1)
                    /
                 12(FB=0)

CASO 1 -> ROTAÇÃO À ESQUERDA no nó 8 (raiz)
(código: q=10; temp=q->esq=9; q->esq=8; 8->dir=9; raiz=10)

        10(FB=0)
      /         \
  8(FB=0)      15(FB=-1)
  /    \       /
4     9     12

FIM: árvore balanceada (FB de todos em -1, 0 ou +1)
```

## Exemplo 2 (do professor — CASO 2): `[8, 4, 10, 2, 6, 5]`

> Caso 2 do slide: raiz com FB = −2 e filho com FB = +1 (sinais trocados) → **rotação dupla**: **esquerda no 4**, depois **direita no 8**.

```
Após inserir 8, 4, 10, 2, 6 (ainda balanceada):

        8(FB=-1)
      /         \
  4(FB=0)      10(FB=0)
  /    \
2      6

Insere 5:
        8(FB=-2)          <- DESBALANCEOU
      /         \
  4(FB=+1)     10(FB=0)   <- sinais TROCADOS (-2, +1) -> CASO 2
  /    \
2      6(FB=-1)
      /
     5

CASO 2 -> 1ª rotação: À ESQUERDA no nó 4  (o filho)
          2ª rotação: À DIREITA  no nó 8  (a raiz)

        6(FB=0)
      /        \
  4(FB=0)     8(FB=1)
  /    \          \
2      5         10

FIM: balanceada
```

## Exemplo 3 (espelhado — CASO 1): `[30, 20, 40, 10, 25, 5]`

> Mesmo sinal, mas pesado à **esquerda** → **rotação à direita**.

```
Após inserir 30, 20, 40, 10, 25 (ainda balanceada):

       30(FB=-1)
     /          \
 20(FB=0)     40(FB=0)
 /    \
10   25

Insere 5:
       30(FB=-2)          <- DESBALANCEOU
     /          \
 20(FB=-1)    40(FB=0)    <- mesmo sinal (-2, -1) -> CASO 1
 /    \
10(FB=-1) 25
 /
5

CASO 1 -> ROTAÇÃO À DIREITA no nó 30

       20(FB=0)
     /          \
 10(FB=-1)    30(FB=0)
 /            /    \
5           25     40

FIM: balanceada
```

> **Como traçar na prova:** a cada inserção, anote as **alturas** He/Hd de quem muda, marque o **primeiro nó** com |FB| > 1, compare o **sinal do FB do filho** com o do nó e escreva o caso + a rotação. Redesenhe a árvore após a rotação e confira o FB de todos.
