# Árvore AVL — passo a passo

**Como funciona:** insere como BST; subindo do nó inserido, calcula o **FB** dos nós; o primeiro com **|FB| > 1** é o desbalanceado; resolve com **rotação simples** (mesmo sinal) ou **dupla** (sinais trocados).

**Fórmulas importantes:**
- **FB(nó) = Hd − He** (altura direita menos esquerda) — convenção dos exemplos do material
- AVL: **FB ∈ {−1, 0, +1}** em todo nó; se algum nó sair disso, a árvore **não é AVL**
- **FB positivo → rotações à ESQUERDA; FB negativo → rotações à DIREITA**
- **Caso 1 (simples):** nó com FB = ±2 e o filho **na direção da inserção** com FB de **mesmo sinal** → **1 rotação**
- **Caso 2 (dupla):** sinais **trocados** → rotaciona **o filho** na direção apropriada e depois **o nó** na direção oposta — ideia do professor: **"tratar o meio"** (o nó do meio **sobe**, "encurta" o ramo interno e **joga o peso para fora**), e depois rotaciona
- As rotações **preservam o percurso em ordem** (a árvore continua BST)

**Como decidir entre SIMPLES e DUPLA (receita):**
1. Subindo do nó inserido, ache o **primeiro nó com |FB| > 1** (o desbalanceado);
2. Olhe o **filho na direção do peso** (FB = +2 → filho **direito**; FB = −2 → filho **esquerdo**) e compare os **sinais do FB**:
   - **mesmo sinal** → **SIMPLES** (rotação na direção oposta ao peso: +2 → esquerda; −2 → direita);
   - **sinais trocados** → **DUPLA** ("tratar o meio": rotaciona o filho para levantar o meio, depois o nó);
3. **Atalho pelo desenho:** desça pelo **lado pesado** e olhe o formato do caminho:
   - **reto** (**dir-dir** ou **esq-esq**) → **simples**;
   - **zigue-zague** (**dir-esq** ou **esq-dir**) → **dupla**.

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

POR QUE AQUI BASTA UMA SIMPLES?
  - o nó 8 ficou pesado à DIREITA (FB = +2);
  - o filho NA DIREÇÃO DO PESO (o 10) TAMBÉM está pesado à direita: FB(10) = +1
    -> MESMO sinal;
  - o caminho do excesso é RETO (8 -dir-> 10 -dir-> 15): uma rotação (na direção
    oposta ao peso, ou seja, à esquerda) sobe o 10 e equilibra de uma vez.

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

POR QUE AQUI PRECISA DE DUPLA?
  - o nó 8 está pesado à ESQUERDA (FB = -2), mas o filho 4 está pesado à DIREITA
    (FB = +1) -> sinais TROCADOS;
  - o caminho do excesso é um ZIGUE-ZAGUE (8 -esq-> 4 -dir-> 6);
  - uma rotação simples só "transferiria" o peso de lado; a dupla sobe o nó do
    MEIO (o 6) -> é o "tratar o meio".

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

## Exemplo 4 (do professor — rotação simples que NÃO resolveu: era CASO 2)

> Aqui com a notação que o professor usou: cada nó anotado com as **alturas das subárvores** `(He|Hd)` **e o fator de balanceamento** (`FB = Hd − He`).

Árvore desbalanceada (inserções `52, 18, 85, 61, 120, 74`):

```
                        52(1|3) FB=+2       <- DESBALANCEOU
                      /            \
        18(0|0) FB=0               85(2|1) FB=-1    <- sinais TROCADOS -> CASO 2
                                  /            \
                       61(0|1) FB=+1          120(0|0) FB=0
                            \
                             74(0|0) FB=0
```

**O professor fez uma ROTAÇÃO SIMPLES à esquerda no 52** — e ela **não resolveu** (na aula, ele mostrou essa tentativa errada e **apagou**; aqui fica registrada, e a forma certa vem abaixo):

```
                        85(3|1) FB=-2       <- não resolveu (o peso mudou de lado)
                      /            \
        52(1|2) FB=+1               120(0|0) FB=0
        /          \
 18(0|0) FB=0     61(0|1) FB=+1
                       \
                        74(0|0) FB=0
```

> **Por quê?** Como o **filho (85) tem FB de sinal TROCADO** (−1 contra o +2 do 52), o caso era **CASO 2** — rotação **simples** não resolve: o peso apenas "muda de lado" (foi do 52 para o 85).

**A forma de "acabar" (como o professor explicou): tratar o MEIO — encurtar e jogar o peso para fora, e depois rotacionar.** O "meio" aqui é o **61**: ele **sobe** e passa a ser a raiz da região — isso "encurta" o ramo interno (61–74) e joga o excesso para fora (120), permitindo a segunda rotação.

```
PASSO 1: rotação à DIREITA no 85 -> o meio (61) sobe:

                        52(1|3) FB=+2
                      /            \
        18(0|0) FB=0               61(0|2) FB=+2
                                       \
                                       85(1|1) FB=0
                                      /            \
                             74(0|0) FB=0        120(0|0) FB=0

PASSO 2: rotação à ESQUERDA no 52 -> o 61 vira a raiz:

                        61(2|2) FB=0       <- BALANCEADA!
                      /            \
        52(1|0) FB=-1               85(1|1) FB=0
        /                          /            \
 18(0|0) FB=0             74(0|0) FB=0        120(0|0) FB=0
```

FIM: todos com FB em {−1, 0, +1}. Isso é a **ROTAÇÃO DUPLA** (direita no filho, esquerda no nó) — o "tratar o meio".

## Exemplo 5 — exemplo completo do professor: inserir `7, 31, 14, 8, 13, 21`; remover `14`, `8`; inserir `23, 58, 24`; inserir em bloco `5, 8, 17, 22`; remover `31`, `24`; mostrar em ordem

> Notação da aula: `nó(He|Hd) FB=x` em cada nó; nas rotações ele escreve só **`rEsq→`** / **`rDir→`** e a árvore resultante vem na linha seguinte.
> **Convenção das remoções:** usamos o **predecessor** (maior da subárvore esquerda). No `rem 14`, o predecessor é o `13`.

```
insere 7:
    7(0|0) FB=0

insere 31:
    7(0|1) FB=+1
      \
       31(0|0) FB=0

insere 14:  (zigue-zague: 7 -dir-> 31 -esq-> 14)
        7(0|2) FB=+2       <- DESBALANCEOU
          \
           31(1|0) FB=-1  <- filho com sinal TROCADO -> DUPLA
          /
        14(0|0) FB=0

    rDir(31) -> rEsq(7)
        14(1|1) FB=0
       /         \
    7(0|0) FB=0   31(0|0) FB=0

insere 8:  (balanceada)
        14(2|1) FB=-1
       /         \
    7(0|1) FB=+1  31(0|0) FB=0
       \
        8(0|0) FB=0

insere 13:
        14(3|1) FB=-2
       /         \
    7(0|2) FB=+2   31(0|0) FB=0   <- DESBALANCEOU (primeiro nó subindo do 13)
       \
        8(0|1) FB=+1              <- filho com MESMO sinal -> SIMPLES
           \
            13(0|0) FB=0

    rEsq(7)
        14(2|1) FB=-1
       /         \
    8(1|1) FB=0   31(0|0) FB=0
    /     \
 7(0|0)  13(0|0) FB=0

insere 21:  (balanceada)
        14(2|2) FB=0
       /         \
    8(1|1) FB=0   31(1|0) FB=-1
    /     \       /
 7(0|0)  13(0|0) 21(0|0) FB=0

========================================================
REMOVER O 14:  (tem 2 filhos -> usa o PREDECESSOR)
  predecessor = maior da subárvore esquerda = 13
  -> copia o 13 no lugar do 14 e remove o nó 13 (que é folha)

        13(2|2) FB=0
       /         \
    8(1|0) FB=-1  31(1|0) FB=-1
    /             /
 7(0|0) FB=0    21(0|0) FB=0

REMOVER O 8:  (tem 1 filho -> substitui pelo filho, o 7)

        13(1|2) FB=+1
       /         \
    7(0|0) FB=0   31(1|0) FB=-1
                  /
               21(0|0) FB=0

insere 23:  (23 > 13 -> 31 -> 21; vira filho direito do 21)
        13(1|2) FB=+1
       /         \
    7(0|0) FB=0   31(1|0) FB=-1
                  /
               21(0|1) FB=+1
                  \
                  23(0|0) FB=0

    (subindo do 23: o primeiro |FB| > 1 é o 31 com FB=-2; filho 21 com FB=+1 -> sinais TROCADOS -> DUPLA)
    rEsq(21) -> rDir(31)
        13(1|2) FB=+1
       /         \
    7(0|0) FB=0   23(1|1) FB=0
                  /        \
               21(0|0)   31(0|0) FB=0

insere 58:  (58 > 13 -> 23 -> 31 -> direita do 31)
        13(1|3) FB=+2
       /         \
    7(0|0) FB=0   23(1|2) FB=+1
                  /        \
               21(0|0)   31(0|1) FB=+1
                            \
                            58(0|0) FB=0

    (subindo do 58: o 13 fica com FB=+2; filho 23 com FB=+1 -> MESMO sinal -> SIMPLES)
    rEsq(13)
        23(2|2) FB=0
       /         \
    13(1|1) FB=0  31(0|1) FB=+1
    /     \         \
 7(0|0)  21(0|0)    58(0|0) FB=0

insere 24:  (24 > 23 -> 31 -> esquerda do 31)
        23(2|2) FB=0
       /         \
    13(1|1) FB=0  31(1|1) FB=0
    /     \       /        \
 7(0|0)  21(0|0) 24(0|0)  58(0|0) FB=0

========================================================
INSERÇÕES EM BLOCO (do professor): `5, 8, 17, 22` de uma vez
  (na aula ele não fez uma a uma; traçando uma a uma:)

insere 5:  (5 < 23 -> 13 -> 7 -> esquerda do 7)
        23(3|2) FB=-1
       /         \
    13(2|1) FB=-1 31(1|1) FB=0
    /     \       /        \
 7(1|0)  21(0|0) 24(0|0)  58(0|0) FB=0
 /
5(0|0) FB=0

insere 8:  (8 < 23 -> 13 -> 7 -> direita do 7)
        23(3|2) FB=-1
       /         \
    13(2|1) FB=-1 31(1|1) FB=0
    /     \       /        \
 7(1|1)  21(0|0) 24(0|0)  58(0|0) FB=0
 /     \
5(0|0) 8(0|0) FB=0

insere 17:  (17 < 23 -> 13 -> 21 -> esquerda do 21)
        23(3|2) FB=-1
       /         \
    13(2|2) FB=0  31(1|1) FB=0
    /     \       /        \
 7(1|1)  21(1|0) FB=-1 24(0|0) 58(0|0) FB=0
 /     \  /
5(0|0) 8 17(0|0) FB=0

insere 22:  (22 < 23 -> 13 -> 21 -> direita do 21)
        23(3|2) FB=-1
       /         \
    13(2|2) FB=0  31(1|1) FB=0
    /     \       /        \
 7(1|1)  21(1|1) FB=0 24(0|0) 58(0|0) FB=0
 /     \  /     \
5(0|0) 8 17(0|0) 22(0|0) FB=0

========================================================
REMOVER O 31:  (tem 2 filhos -> PREDECESSOR = 24)
  predecessor = maior da subárvore esquerda = 24
  -> copia o 24 no lugar do 31 e remove o nó 24 (que é folha)

        23(3|2) FB=-1
       /         \
    13(2|2) FB=0  24(0|1) FB=+1
    /     \       /        \
 7(1|1)  21(1|1) FB=0 nil  58(0|0) FB=0
 /     \  /     \
5(0|0) 8 17(0|0) 22(0|0)

REMOVER O 24:  (tem 1 filho -> sobe o 58)
        23(3|2) FB=-1
       /         \
    13(2|2) FB=0  58(0|0) FB=0
    /     \
 7(1|1)  21(1|1) FB=0
 /     \  /     \
5(0|0) 8 17(0|0) 22(0|0)

    (subindo do 24 removido: o 23 fica com FB=-2; filho 13 com FB=0 -> MESMO sinal -> SIMPLES)
    rDir(23)
        13(2|3) FB=+1
       /         \
    7(1|1) FB=0   23(2|1) FB=-1
    /     \       /        \
 5(0|0)  8(0|0) 21(1|1) FB=0 58(0|0) FB=0
                 /     \
              17(0|0) 22(0|0) FB=0

FIM: todos os FB em {−1, 0, +1}.
EM ORDEM: 5, 7, 8, 13, 17, 21, 22, 23, 58
```

> **Como traçar na prova:** a cada inserção, anote as **alturas** He/Hd de quem muda, marque o **primeiro nó** com |FB| > 1, compare o **sinal do FB do filho** com o do nó e escreva o caso + a rotação. Redesenhe a árvore após a rotação e confira o FB de todos.
