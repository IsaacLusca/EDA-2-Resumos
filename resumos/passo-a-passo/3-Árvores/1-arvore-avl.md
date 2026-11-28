# Árvore AVL — passo a passo

> **Exercícios:** para treinar inserções e remoções com gabarito, veja [`1.1-arvore-avl.md`](1.1-arvore-avl.md).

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

> **Como ler as figuras:** o círculo tem só a chave. Ao lado das linhas (perto do nó) ficam as **alturas das subárvores** — esquerda e direita; acima do nó, **`Hd − He = FB`** (altura direita menos esquerda). **Vermelho** = nó desbalanceado; **laranja** = filho na direção do peso; **verde** = nova raiz local após a rotação.

### Passo 1 — `i7`

7 entra como raiz.

![i7](../../img/avl/avl-ex5-01-i7.svg)

### Passo 2 — `i31`

31 entra à direita do 7; balanceada.

![i31](../../img/avl/avl-ex5-02-i31.svg)

### Passo 3 — `i14` (dupla)

14 entra como filho esquerdo do 31 (zigue-zague). O 7 fica com **FB=+2** e o filho 31 com **FB=−1** (sinais trocados) → **dupla**.

| antes | depois |
|---|---|
| ![i14 antes](../../img/avl/avl-ex5-03-i14-antes.svg) | ![i14 depois](../../img/avl/avl-ex5-04-i14-depois.svg) |

### Passo 4 — `i8`

8 entra à direita do 7; balanceada.

![i8](../../img/avl/avl-ex5-05-i8.svg)

### Passo 5 — `i13` (simples)

13 entra à direita do 8; o 7 fica com **FB=+2** e o filho 8 com **FB=+1** (mesmo sinal) → **simples** (`rEsq(7)`).

| antes | depois |
|---|---|
| ![i13 antes](../../img/avl/avl-ex5-06-i13-antes.svg) | ![i13 depois](../../img/avl/avl-ex5-07-i13-depois.svg) |

### Passo 6 — `i21`

21 entra à esquerda do 31; balanceada.

![i21](../../img/avl/avl-ex5-08-i21.svg)

### Passo 7 — remover `14`

2 filhos → **predecessor 13**; copia o 13 e remove o nó 13 (folha). Sem rotação.

![rem14](../../img/avl/avl-ex5-09-rem14.svg)

### Passo 8 — remover `8`

8 tem 1 filho → o 7 sobe. Sem rotação.

![rem8](../../img/avl/avl-ex5-10-rem8.svg)

### Passo 9 — `i23` (dupla)

23 entra à direita do 21; o 31 fica com **FB=−2** e o filho 21 com **FB=+1** (sinais trocados) → **dupla** (`rEsq(21)` + `rDir(31)`).

| antes | depois |
|---|---|
| ![i23 antes](../../img/avl/avl-ex5-11-i23-antes.svg) | ![i23 depois](../../img/avl/avl-ex5-12-i23-depois.svg) |

### Passo 10 — `i58` (simples)

58 entra à direita do 31; o 13 fica com **FB=+2** e o filho 23 com **FB=+1** (mesmo sinal) → **simples** (`rEsq(13)`).

| antes | depois |
|---|---|
| ![i58 antes](../../img/avl/avl-ex5-13-i58-antes.svg) | ![i58 depois](../../img/avl/avl-ex5-14-i58-depois.svg) |

### Passo 11 — `i24`

24 entra à esquerda do 31; balanceada.

![i24](../../img/avl/avl-ex5-15-i24.svg)

### Passo 12 — `i5`

5 entra à esquerda do 7; balanceada.

![i5](../../img/avl/avl-ex5-16-i5.svg)

### Passo 13 — `i8` (2ª vez)

8 entra à direita do 7; balanceada.

![i8 (2ª vez)](../../img/avl/avl-ex5-17-i8b.svg)

### Passo 14 — `i17`

17 entra à esquerda do 21; balanceada.

![i17](../../img/avl/avl-ex5-18-i17.svg)

### Passo 15 — `i22`

22 entra à direita do 21; balanceada.

![i22](../../img/avl/avl-ex5-19-i22.svg)

### Passo 16 — remover `31`

2 filhos → **predecessor 24**; copia o 24 e remove o nó 24 (folha). Sem rotação.

![rem31](../../img/avl/avl-ex5-20-rem31.svg)

### Passo 17 — remover `24` (simples)

24 tem 1 filho → o 58 sobe; o 23 fica com **FB=−2** e o filho 13 com **FB=0** (mesmo sinal) → **simples** (`rDir(23)`).

| antes | depois |
|---|---|
| ![rem24 antes](../../img/avl/avl-ex5-21-rem24-antes.svg) | ![rem24 depois](../../img/avl/avl-ex5-22-rem24-depois.svg) |

### Fim

![FIM](../../img/avl/avl-ex5-23-final.svg)

**Em ordem:** `5, 7, 8, 13, 17, 21, 22, 23, 58`


> **Como traçar na prova:** a cada inserção, anote as **alturas** He/Hd de quem muda, marque o **primeiro nó** com |FB| > 1, compare o **sinal do FB do filho** com o do nó e escreva o caso + a rotação. Redesenhe a árvore após a rotação e confira o FB de todos.
