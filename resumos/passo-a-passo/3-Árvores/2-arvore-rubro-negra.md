# Árvore Rubro-Negra — passo a passo

**Como funciona:** insere como BST, **sempre vermelho**; depois o **fixup** conserta as violações comparando o **tio** e aplicando **recolorações** (caso 3) e **rotações** (casos 4 e 5). No fim, a **raiz é pintada de preto**.

**Fórmulas importantes:**
- **As 5 regras (DECORAR — ordem do professor):** (1) todo nó é **vermelho ou preto**; (2) toda folha **`nil` é preta**; (3) a **raiz é preta**; (4) **vermelho não pode ter filho vermelho**; (5) todo caminho de um nó até as folhas tem o **mesmo nº de nós pretos**
- O nó novo entra **VERMELHO** → só as propriedades **3** (se for raiz) e **4** (pai vermelho) podem violar
- **Caso 1:** `z` é a **raiz** → pinta de **preto** (primeira inserção)
- **Caso 2:** o **pai é preto** → nada a fazer (a árvore já está válida)
- **Caso 3:** tio **VERMELHO** → pai e tio viram **preto**, avô vira **vermelho**, `z` **sobe para o avô**
- **Caso 4:** tio **PRETO** e `z` é **filho interno** (direito, se o pai é filho esquerdo) → **rotação no pai** → vira caso 5
- **Caso 5:** tio **PRETO** e `z` é **filho externo** → pai vira **preto**, avô vira **vermelho** → **rotação no avô** → **termina**
- Se o pai for **filho direito**, os casos 3/4/5 são **espelhados** (trocando left ↔ right)
- As rotações **preservam o percurso em ordem**
- **Numeração:** a mesma da Wikipedia (1–5). A versão compacta do Cormen chama os casos 3/4/5 de 1/2/3 (e não separa 1/2). Detalhes no resumo `9-Árvore Vermelho e Preto.md` (seções 4.2 e 4.3)
- **`N` na inserção** = o **nó recém-inserido** (o `z` do CLRS); **`N` na remoção** = o nó que ficou no lugar do removido (o `C`; muitas vezes o `nil`). O removido é `M`.
- **Remoção (Wikipedia):** se a cor que saiu é **vermelha** → nada; se o substituto (`C`) é **vermelho** → pinta de **preto**; se ambos **pretos** → marque **`N`** (o "buraco", muitas vezes o `nil`) e aplique os casos **1-rem … 6-rem**: **2-rem** = irmão `S` vermelho (troca cores + rotação em `P`); **3-rem** = `P`, `S` e filhos pretos (`S` vermelho, o problema **sobe**); **4-rem** = `P` vermelho (troca cores `S`/`P`); **5-rem** = `S` preto com `SL` vermelho → rotação em `S` vira 6-rem; **6-rem** = `S` preto com `SR` vermelho → rotação em `P`. Para `N` à direita, tudo **espelhado** (detalhes na seção de remoção abaixo)
- **`nil` no lugar de `null`:** o professor comentou que **`null` é "ruim"** — na estrutura, todo filho vazio aponta para o **`nil`**, uma **folha fictícia PRETA** (e única, o nó **sentinela**). É a regra 2 (toda folha `nil` é preta). **Na prova, escreva/desenhe os `nil`!** (nos exemplos abaixo, **todas** as árvores mostram os `nil`)

---

## Fluxo de verificação (operação → regra quebrada → correção)

**Ordem de checagem depois de qualquer operação:**
1. **Regra 3** — a **raiz** é preta? (se não, pinte de preto)
2. **Regra 4** — existe **vermelho com filho vermelho**? (é o que a **inserção** quebra)
3. **Regra 5** — a **altura negra** é a mesma em **todos** os caminhos? (é o que a **remoção** quebra)

> As regras **1** (só há 2 cores) e **2** (todo `nil` é preto por definição) nunca quebram.

**Mapa rápido:**

| Operação | Regra que pode quebrar | Por quê | O que fazer |
|---|---|---|---|
| Inserir nó **vermelho** | **3**, se ele for a raiz | raiz vermelha | pintar a raiz de preto |
| Inserir nó **vermelho** | **4**, se o pai é vermelho | vermelho com filho vermelho | **casos 3/4/5** (o tio manda) |
| Remover nó **vermelho** | nenhuma | a altura negra não muda | nada |
| Remover **preto** com filho **vermelho** `C` | **5** (+ **4** se o pai é vermelho) | `C` vermelho sobe e falta 1 preto | **repintar `C` de preto** |
| Remover **preto** com filho **preto/nil** | **5** | falta 1 preto no caminho de `N` | **casos 1-rem…6-rem** (só o 3-rem repete) |

**Como contar a altura negra (regra 5):** desça da raiz até cada `nil` e conte os **nós pretos** (incluindo o `nil` final). Todos os caminhos devem dar o **mesmo número** — é essa conta que os casos de remoção tentam acertar de novo.

**Leitura dos casos pela regra:**
- **Inserção:** os casos 3/4/5 matam o **vermelho-vermelho** (regra 4) **sem** mudar a altura negra (regra 5); no fim, a raiz é pintada de preto (regra 3);
- **Remoção:** os casos 1-rem…6-rem devolvem **1 preto** ao caminho de `N` (regra 5) — o 4-rem troca cores `S`/`P`, os 5-rem/6-rem rotacionam e o 3-rem só sobe o problema.

---

## Exemplo 1 (do professor — CASOS 3 → 4 → 5): inserir `4`

Árvore inicial (construída inserindo `11, 2, 14, 1, 7, 15, 5, 8`):

```
                 11(P)
               /       \
           2(V)         14(P)
          /    \        /    \
       1(P)    7(P)  nil    15(V)
       /  \    /   \        /   \
    nil  nil 5(V) 8(V)    nil   nil
             /  \  /  \
           nil nil nil nil
```

```
Insere 4 (filho esquerdo de 5, VERMELHO):

                 11(P)
               /       \
           2(V)         14(P)
          /    \        /    \
       1(P)    7(P)  nil    15(V)
       /  \    /   \        /   \
    nil  nil 5(V) 8(V)    nil   nil
             /  \  /  \
           4(V) nil nil nil
           /  \
         nil  nil

z = 4; pai 5(V) e tio 8(V) -> CASO 3 (tio vermelho)
  pai 5 -> PRETO, tio 8 -> PRETO, avô 7 -> VERMELHO; z sobe para 7

                 11(P)
               /       \
           2(V)         14(P)
          /    \        /    \
       1(P)    7(V)  nil    15(V)
       /  \    /   \        /   \
    nil  nil 5(P) 8(P)    nil   nil
             /  \  /  \
           4(V) nil nil nil
           /  \
         nil  nil

z = 7; pai 2(V), tio 14(P) -> CASO 4 (tio preto, z é filho DIREITO/INTERNO)
  left-rotate no pai 2

                 11(P)
               /       \
           7(V)         14(P)
          /    \        /    \
      2(V)    8(P)   nil    15(V)
     /   \    /  \         /   \
  1(P)  5(P) nil nil    nil   nil
  /  \   /  \
nil nil 4(V) nil
       /  \
     nil  nil

  (z agora é o 2, filho ESQUERDO) -> CASO 5 (tio preto, z filho externo)
  pai 7 -> PRETO, avô 11 -> VERMELHO; right-rotate no avô 11

                  7(P)
               /        \
           2(V)          11(V)
          /    \        /     \
      1(P)    5(P)   8(P)   14(P)
      /  \    /  \   /  \   /    \
   nil nil 4(V) nil nil nil nil 15(V)
           /  \                 /   \
         nil  nil             nil   nil

FIM: inserção concluída (nem precisou repintar a raiz — 7 já ficou preto no caso 5)
Checagem: 1 ok | 2 ok | 3 ok (7 preta) | 4 ok (nenhum vermelho com filho vermelho) | 5 ok (3 pretos em todos os caminhos, contando o nil)
```

## Exemplo 2 (espelhado — CASO 5 direto): `[10, 20, 30]`

```
10 entra como raiz -> CASO 1: pinta de PRETO
       10(P)
      /     \
   nil(P)  nil(P)

20 entra vermelho (filho direito de 10) -> CASO 2 (pai preto): nada a fazer
       10(P)
      /     \
   nil(P)  20(V)
          /     \
       nil(P)  nil(P)

30 entra vermelho (filho direito de 20):
  z = 30; pai 20(V); tio = irmão esquerdo do pai = nil(P) -> CASO 5 ESPELHADO
  pai 20 -> PRETO, avô 10 -> VERMELHO; left-rotate no avô 10

       20(P)
      /     \
   10(V)   30(V)
   /   \   /    \
 nil  nil nil  nil

FIM (raiz já era preta)
Checagem: 1 ok | 2 ok | 3 ok (20 preta) | 4 ok | 5 ok (2 pretos em todos os caminhos, contando o nil)
```

> Repare: os `nil` aparecem **desde o início** (todo filho vazio é `nil(P)`) — na prova, desenhe-os!

## Exemplo 3 (construção completa): `[41, 38, 31, 12, 19, 8]`

```
41 entra como raiz -> CASO 1: pinta de PRETO
      41(P)
     /     \
  nil(P)  nil(P)

38: filho esquerdo de 41 -> CASO 2 (pai preto): nada
      41(P)
     /     \
  38(V)   nil(P)
  /   \
nil   nil

31: filho esquerdo de 38; pai 38(V), tio = 41(P) -> CASO 5
    pai 38 -> PRETO, avô 41 -> VERMELHO; right-rotate no avô 41
      38(P)
     /     \
  31(V)   41(V)
  /  \    /   \
nil nil nil  nil

12: filho esquerdo de 31; pai 31(V), tio 41(V) -> CASO 3
    pai 31 -> P, tio 41 -> P, avô 38 -> V; z sobe para 38;
    como 38 é a raiz, ela é repintada de PRETO
      38(P)
     /     \
  31(P)   41(P)
  /   \   /   \
12(V) nil nil nil
 /  \
nil nil

19: filho direito de 12; pai 12(V), tio 31(P) -> CASO 4
    left-rotate no pai 12:
      38(P)
     /     \
  31(P)   41(P)
  /    \  /   \
19(V) nil nil nil
 /  \
12(V) nil          <- 19 tomou o lugar do 12 (12 fica como filho esquerdo do 19)
 / \
nil nil

    z = 12 agora é filho ESQUERDO -> CASO 5
    pai 19 -> P, avô 31 -> V; right-rotate no avô 31:
      38(P)
     /     \
  19(P)   41(P)
  /   \   /   \
12(V) 31(V) nil nil
 /  \  /  \
nil nil nil nil

8 (filho esquerdo de 12); pai 12(V), tio 31(V) -> CASO 3
    pai 12 -> P, tio 31 -> P, avô 19 -> V; z sobe para 19;
    pai de 19 (38) é preto -> fim
      38(P)
     /     \
  19(V)   41(P)
  /    \  /   \
12(P) 31(P) nil nil
 /  \  /  \
8(V) nil nil nil
/  \
nil nil

FIM: todas as propriedades valem
Checagem: 1 ok | 2 ok | 3 ok (38 preta) | 4 ok (19(V) e 8(V) só têm filhos pretos) | 5 ok (3 pretos em todos os caminhos, contando o nil)
```

---

## Remoção (casos da Wikipedia — a base que o professor está usando)

> Versão da página: **15/10/2019 (oldid 921353757)**.

**Procedimento geral:** remove como BST comum (nó com 2 filhos → sucessor/predecessor). Depois:
- Se a cor do nó que **saiu** é **VERMELHA** → nada a fazer (**nenhuma regra quebra**: a altura negra não muda);
- Se é **PRETA** e o substituto (`C`) é **VERMELHO** → **repinta `C` de preto** (**regras 4 e 5**);
- Se ambos são **pretos** → falta **1 preto** nos caminhos que passavam por ali (**regra 5**): rebalancear a partir de **`N`** (o nó que ficou no lugar — muitas vezes o **`nil`**).

**Notação:** `M` = nó removido; `C` = filho que sobe; `N` = `C` na nova posição; `P` = pai; `S` = irmão ("sibling"); `SL`/`SR` = filhos de `S`.

| Caso (rem) | Situação | Ação |
|---|---|---|
| **1-rem** | `N` é a nova **raiz** | termina |
| **2-rem** | irmão `S` **vermelho** | troca cores de `P` e `S` + **rotação em `P`**; continua (vai para **4-rem/5-rem/6-rem**) |
| **3-rem** | `P`, `S` e filhos de `S` **pretos** | **`S` vira vermelho** — o problema **sobe para `P`** (recomeça no **caso 1** com `P`) |
| **4-rem** | `S` e filhos pretos, **`P` vermelho** | troca cores de `S` e `P` → termina |
| **5-rem** | `S` preto, `SL` vermelho e `SR` preto (N filho esquerdo) | **rotação à direita em `S`** + troca cores de `S` com o novo pai (`SL`) → vira caso 6-rem |
| **6-rem** | `S` preto, `SR` vermelho (N filho esquerdo) | **rotação à esquerda em `P`** + troca cores `P`/`S` + `SR` vira preto → termina |

> **Numeração:** os casos de remoção **1-rem … 6-rem** são os da Wikipedia (para não confundir com os casos 1–5 da inserção). O professor usa **letras** na remoção; vimos **A** = M preto com filho/sucessor vermelho e **C** = o caso complexo (ex.: N é a raiz); **B** não foi confirmado. Na prova, o seguro é seguir a numeração da Wikipedia. Nos exemplos abaixo, `CASO n` é sempre remoção (`n-rem`).

> Para `N` **filho direito**, tudo é **espelhado** (troca left ↔ right).

### Casos simples (sem fixup)

**`M` vermelho** — remover `3` de `[2, 1, 3]`:

```
Antes:
        2(P)
       /     \
    1(V)     3(V)

Remove 3 (folha VERMELHA) -> passa um vermelho a menos nos caminhos; nada viola
(M vermelho -> não faz fixup)

Depois:
        2(P)
       /
    1(V)   (nil à direita)

Checagem: 1 ok | 2 ok | 3 ok (2 preta) | 4 ok (1(V) abaixo de 2(P)) | 5 ok (2 pretos em todos os caminhos, contando o nil)
```

**`M` preto e `C` vermelho** — remover `5` de `[5, 4]`:

```
Antes:
    5(P)
   /
 4(V)

Remove 5 -> sobe C = 4(V); repinta C de PRETO (restaura as regras 4 e 5)

Depois:
    4(P)

Checagem: 1 ok | 2 ok | 3 ok (4 preta) | 4 ok | 5 ok (2 pretos em todos os caminhos, contando o nil)
```

### Caso 1 (`N` é a raiz)

**Remover `10` de `[10]`:**

```
Antes:
    10(P)

Remove 10 -> N = nil vira a raiz
CASO 1: termina (não há mais nada a equilibrar; a raiz nil é preta)

Checagem: árvore vazia (raiz `nil` preta) — regras 1–5 triviais
```

### Exemplo R1 — CASO 2 + 4 (espelhados): remover `41` de `[41, 38, 31, 12, 19, 8]`

```
Antes:
        38(P)
       /      \
    19(V)     41(P)
   /     \
 12(P)  31(P)
 /
8(V)

Remove 41 (folha preta) -> N = nil; P = 38; S = 19(V) -> CASO 2

CASO 2 (espelhado): troca cores P/S + rotação DIREITA em 38:
       19(P)
      /      \
   12(P)     38(V)
   /          /
 8(V)       31(P)

Agora P = 38(V) e S = 31(P) (preto, filhos pretos) -> CASO 4

CASO 4 (espelhado): S(31) -> vermelho, P(38) -> preto:
       19(P)
      /      \
   12(P)     38(P)
   /          /
 8(V)       31(V)

FIM: propriedades OK
Checagem: 1 ok | 2 ok | 3 ok (19 preta) | 4 ok (8(V) e 31(V) só têm nil) | 5 ok (3 pretos em todos os caminhos, contando o nil)
```

### Exemplo R2 — CASO 2 + 4 (não espelhados): remover `1` de `[1, 2, 3, 4, 5, 6]`

```
Antes:
        2(P)
       /     \
    1(P)     4(V)
            /    \
         3(P)    5(P)
                   \
                   6(V)

Remove 1 (folha preta) -> N = nil (filho esquerdo do 2); P = 2(P); S = 4(V) -> CASO 2

CASO 2: troca cores P/S (2 -> V, 4 -> P) + rotação ESQUERDA em 2:
        4(P)
       /     \
    2(V)     5(P)
      \        \
      3(P)     6(V)

Agora P = 2(V) e S = 3(P) (preto, filhos pretos) -> CASO 4

CASO 4: S(3) -> vermelho, P(2) -> preto:
        4(P)
       /     \
    2(P)     5(P)
      \        \
      3(V)     6(V)

FIM
Checagem: 1 ok | 2 ok | 3 ok (4 preta) | 4 ok (3(V) e 6(V) só têm nil) | 5 ok (3 pretos em todos os caminhos, contando o nil)
```

### Exemplo R3 — CASO 3 + 6 (espelhados): remover `9` de `[9, 5, 10, 7, 8, 4, 6, 2, 3, 1]`

```
Antes:
        7(P)
       /     \
    5(P)      9(P)
   /    \     /   \
 3(V)  6(P) 8(P) 10(P)
 /   \
2(P) 4(P)
/
1(V)

Remove 9 (2 filhos) -> SUCESSOR 10 ocupa o lugar; N = nil (filho direito do 10)
P = 10(P); S = 8(P) (preto, filhos pretos) -> CASO 3 (espelhado)

CASO 3 (espelhado): S(8) -> vermelho; o problema SOBE para P (10):
        7(P)
       /     \
    5(P)      10(P)   <- agora N = 10
   /    \     /    \
 3(V)  6(P) 8(V)  nil
 /   \
2(P) 4(P)
/
1(V)

Agora P = 7(P); S = 5(P); SL = 3(V) (vermelho) -> CASO 6 (espelhado)

CASO 6 (espelhado): rotação DIREITA em P(7) + cores (S herda a cor de P; P e SL pretos):
        5(P)
       /     \
    3(P)      7(P)
   /    \     /    \
 2(P)  4(P) 6(P)  10(P)
 /                /
1(V)             8(V)

FIM
Checagem: 1 ok | 2 ok | 3 ok (5 preta) | 4 ok (1(V) e 8(V) só têm nil) | 5 ok (4 pretos em todos os caminhos, contando o nil)
```

### Exemplo R4 — CASO 5 + 6 (não espelhados): remover `1` de `[5, 6, 1, 2, 4, 3]`

```
Antes:
        5(P)
       /     \
    2(V)     6(P)
   /    \
 1(P)   4(P)
        /
      3(V)

Remove 1 (folha preta) -> N = nil; P = 2(V); S = 4(P); SL = 3(V), SR = nil
-> CASO 5 (N é filho esquerdo)

CASO 5: rotação DIREITA em S(4) + troca de cores (4 <-> 3):
        5(P)
       /     \
    2(V)     6(P)
       \
       3(P)
         \
         4(V)

Agora S = 3(P) com SR = 4(V) -> CASO 6

CASO 6: rotação ESQUERDA em P(2) + cores (S herda a cor de P; P e 4 pretos):
        5(P)
       /     \
    3(V)     6(P)
   /    \
 2(P)   4(P)

FIM
Checagem: 1 ok | 2 ok | 3 ok (5 preta) | 4 ok (3(V) só tem filhos pretos) | 5 ok (3 pretos em todos os caminhos, contando o nil)
```

### Exemplo R5 — CASO 5 + 6 (espelhados): remover `3` de `[1, 3, 4, 2]`

```
Antes:
        3(P)
       /     \
    1(P)     4(P)
      \
      2(V)

Remove 3 (2 filhos) -> SUCESSOR 4 ocupa o lugar; N = nil (filho direito do 4)
P = 4(P); S = 1(P) (preto, SL = nil, SR = 2(V) vermelho) -> CASO 5 espelhado

CASO 5 (espelhado): rotação ESQUERDA em S(1) + troca cores (1 <-> 2):
        4(P)
       /     \
    2(P)     nil(N)
    /
  1(V)

Agora S = 2(P), com SL = 1(V) -> CASO 6 espelhado

CASO 6 (espelhado): rotação DIREITA em P(4) + cores (S herda a cor de P; P e SL pretos):
        2(P)
       /     \
    1(P)     4(P)

FIM
Checagem: 1 ok | 2 ok | 3 ok (2 preta) | 4 ok (nenhum vermelho) | 5 ok (3 pretos em todos os caminhos, contando o nil)
```

## Exemplo consolidado (estilo do professor) — adição e remoção na mesma árvore

> **Como o professor anota:** na **adição**, escreve `i<chave>` em cima do nó novo, mostra o nó entrando **vermelho** e indica o **caso** (1–5 da Wikipedia). Na **remoção**, marca **M** (nó removido), **C** (filho que sobe), **N** (posição), **P** (pai), **S** (irmão) e usa **letras** (A, C, ...) para o caso. Aqui usamos **1-rem … 6-rem** para os casos de remoção (e anotamos a letra do professor quando conhecida), com os `nil` desenhados.

### Passo 1 — `i25`

```
i25
árvore vazia
25 entra VERMELHO:
        i25
       25(V)
      /     \
    nil     nil

CASO 1 (N é a raiz): pinta 25 de PRETO
       25(P)
      /     \
    nil     nil
```

### Passo 2 — `i40`

```
i40
40 entra VERMELHO (filho direito de 25):
       25(P)
      /     \
    nil     40(V)  <- i40
           /    \
         nil    nil

CASO 2 (pai 25 é PRETO): nada a fazer — a árvore continua válida
```

### Passo 3 — remover `25` (**simples**; professor: caso A)

```
remove 25
M = 25(P); C = 40(V) sobe no lugar (N = 40); P = nil
       40(V)
      /     \
    nil     nil

A cor que saiu (M) era PRETA e C é VERMELHO -> repinta C de PRETO
SIMPLES (fora dos 6): repintura (M preto + C vermelho) — professor marca A
       40(P)
      /     \
    nil     nil
```

> No mapeamento da Wikipedia, essa é a **repintura simples** (não é um dos casos 1-rem…6-rem).

### Passo 4 — remover `40` (**caso 1-rem**; professor: caso C)

```
remove 40
M = 40(P); C = N = nil
N = nil vira a raiz (árvore vazia)
CASO 1-REM (N é a nova raiz; Wikipedia caso 1): termina — professor marca C
```

### Passo 5 — `i77`

```
i77
77 entra como raiz, VERMELHO:
        i77
       77(V)
      /     \
    nil     nil

CASO 1 (N é a raiz): pinta 77 de PRETO
       77(P)
      /     \
    nil     nil
```

### Passo 6 — `i13`

```
i13
13 entra VERMELHO (filho esquerdo de 77):
       77(P)
      /     \
   13(V)   nil
   /  \
 nil  nil

CASO 2 (pai 77 é PRETO): nada a fazer
```

### Passo 7 — `i30` (casos 4 → 5; o professor marca **G, U, P, N**)

```
i30
30 entra VERMELHO (filho direito de 13):
       77(P)  <- G (avô)
      /     \
   13(V)   nil  <- U (tio, preto)
     \
     30(V)  <- N (novo, filho INTERNO)

CASO 4 (tio U preto, N é filho INTERNO): left-rotate no pai P = 13
       77(P)  <- G
      /     \
   30(V)   nil  <- U
   /
 13(V)  <- N agora é 13 (filho EXTERNO)

CASO 5 (tio U preto, N é filho EXTERNO): pai 30 -> PRETO, avô 77 -> VERMELHO; right-rotate no avô 77
       30(P)
      /     \
   13(V)   77(V)
   /  \    /  \
 nil nil nil nil
```

### Passo 8 — `i40` (caso 3)

```
i40
40 entra VERMELHO (filho esquerdo de 77):
       30(P)
      /     \
   13(V)   77(V)
           /
         40(V)

CASO 3 (tio 13 vermelho): pai 77 e tio 13 -> PRETO, avô 30 -> VERMELHO; z sobe para 30
       30(V)
      /     \
   13(P)   77(P)
           /
         40(V)

30 é a raiz -> pinta de PRETO:
       30(P)
      /     \
   13(P)   77(P)
           /
         40(V)
```

### Passo 9 — remover `30` (**simples**; professor: caso A)

```
remove 30
M = 30(P); tem 2 filhos -> SUCESSOR 40(V) ocupa o lugar; N = nil
       40(P)
      /     \
   13(P)   77(P)
   /  \    /  \
 nil nil nil nil

O sucessor 40 era VERMELHO e assume a cor do 30 (PRETO) -> nada a fazer
SIMPLES (fora dos 6): o sucessor vermelho assume o preto do M — professor marca A
```

> A partir daqui, para não poluir, os `nil` que não participam do caso foram omitidos.

### Passo 10 — remover `13` (**caso 3-rem**)

```
remove 13
M = 13(P); N = nil (filho esquerdo do 40); P = 40(P); S = 77(P) (preto, filhos pretos)
       40(P)
      /     \
    13(P)   77(P)

CASO 3-REM (P, S e filhos pretos): S(77) -> VERMELHO; o problema sobe para P = 40
Como 40 é a raiz, termina (caso 1-rem):
       40(P)
           \
           77(V)
```

### Passo 11 — remover `77` (**simples**: M vermelho)

```
remove 77
M = 77(V) -> nada a fazer (a altura negra não muda)
       40(P)
```

### Passo 12 — `i91` (caso 2)

```
i91
91 entra VERMELHO (filho direito de 40):
       40(P)
           \
           91(V)

CASO 2 (pai 40 é PRETO): nada a fazer
```

### Passo 13 — `i34` (caso 2)

```
i34
34 entra VERMELHO (filho esquerdo de 40):
       40(P)
      /     \
    34(V)   91(V)

CASO 2 (pai 40 é PRETO): nada a fazer
```

### Passo 14 — `i78` (caso 3, espelhado)

```
i78
78 entra VERMELHO (filho esquerdo de 91):
       40(P)
      /     \
    34(V)   91(V)
            /
          78(V)

P = 91(V); U = 34(V) (tio vermelho); G = 40(P)
CASO 3 (tio vermelho): P(91) e U(34) -> PRETO, G(40) -> VERMELHO; z sobe para 40
       40(V)
      /     \
    34(P)   91(P)
            /
          78(V)

40 é a raiz -> pinta de PRETO:
       40(P)
      /     \
    34(P)   91(P)
            /
          78(V)
```

### Passo 15 — `i97` (caso 2)

```
i97
97 entra VERMELHO (filho direito de 91):
       40(P)
      /     \
    34(P)   91(P)
            /    \
          78(V) 97(V)

CASO 2 (pai 91 é PRETO): nada a fazer
```

### Passo 16 — `i44` (caso 3)

```
i44
44 entra VERMELHO (filho esquerdo de 78):
       40(P)
      /     \
    34(P)   91(P)
            /    \
          78(V) 97(V)
          /
        44(V)

P = 78(V); U = 97(V) (tio vermelho); G = 91(P)
CASO 3 (tio vermelho): P(78) e U(97) -> PRETO, G(91) -> VERMELHO; z sobe para 91
       40(P)
      /     \
    34(P)   91(V)
            /    \
          78(P) 97(P)
          /
        44(V)

pai de 91 (40) é preto -> fim
```

### Passo 17 — remover `34` (**caso 2-rem → 5-rem → 6-rem**)

```
remove 34
M = 34(P); N = nil (filho esquerdo do 40); P = 40(P); S = 91(V) (irmão vermelho)
       40(P)
      /     \
    34(P)   91(V)
            /    \
          78(P) 97(P)
          /
        44(V)

CASO 2-REM (S vermelho): troca cores P/S (40 -> V, 91 -> P) + rotação ESQUERDA em 40:
       91(P)
      /     \
    40(V)   97(P)
      \
      78(P)
      /
    44(V)

Agora S = 78(P) (preto), com SL = 44(V) vermelho e SR = nil -> CASO 5-REM
CASO 5-REM: rotação DIREITA em S(78) + troca cores (78 <-> 44):
       91(P)
      /     \
    40(V)   97(P)
      \
      44(P)
        \
        78(V)

Agora S = 44(P) com SR = 78(V) vermelho -> CASO 6-REM
CASO 6-REM: rotação ESQUERDA em P(40) + cores (S herda a cor de P; P e SR pretos):
       91(P)
      /     \
    44(V)   97(P)
    /   \
  40(P) 78(P)

FIM
```

### Passo 18 — remover `40` (**caso 4-rem**)

```
remove 40
M = 40(P); N = nil (filho esquerdo do 44); P = 44(V); S = 78(P) (preto, filhos pretos)
       91(P)
      /     \
    44(V)   97(P)
    /   \
  40(P) 78(P)

CASO 4-REM (S e filhos pretos, P vermelho): troca cores S/P (78 -> V, 44 -> P):
       91(P)
      /     \
    44(P)   97(P)
      \
      78(V)

FIM
```

### Passo 19 — remover `97` (**caso 5e → 6e**)

```
remove 97
M = 97(P); N = nil (filho direito do 91); P = 91(P); S = 44(P) (irmão esquerdo, preto)
       91(P)
      /     \
    44(P)   97(P)
      \
      78(V)

CASO 5e (S preto, SR = 78 vermelho, SL = nil): rotação ESQUERDA em S(44) + troca cores (44 <-> 78):
       91(P)
      /     \
    78(P)   nil(N)
    /
  44(V)

Agora S = 78(P) com SL = 44(V) vermelho -> CASO 6e
CASO 6e: rotação DIREITA em P(91) + cores (S herda a cor de P; P e SL pretos):
       78(P)
      /     \
    44(P)   91(P)

FIM
```

### Passo 20 — remover `91` (**caso 3e**)

```
remove 91
M = 91(P); N = nil (filho direito do 78); P = 78(P); S = 44(P) (preto, filhos pretos)
       78(P)
      /     \
    44(P)   91(P)

CASO 3e (P, S e filhos pretos): S(44) -> VERMELHO; o problema sobe para P = 78
Como 78 é a raiz, termina (caso 1):
       78(P)
      /
    44(V)
```

### Passo 21 — `i90` (caso 2)

```
i90
90 entra VERMELHO (filho direito de 78):
       78(P)
      /     \
    44(V)   90(V)

CASO 2 (pai 78 é PRETO): nada a fazer
```

### Passo 22 — `i72` (caso 3)

```
i72
72 entra VERMELHO (filho direito de 44):
       78(P)
      /     \
    44(V)   90(V)
      \
      72(V)

P = 44(V); U = 90(V) (tio vermelho); G = 78(P)
CASO 3: P(44) e U(90) -> PRETO, G(78) -> VERMELHO; z sobe para 78
       78(V)
      /     \
    44(P)   90(P)
      \
      72(V)

78 é a raiz -> pinta de PRETO:
       78(P)
      /     \
    44(P)   90(P)
      \
      72(V)
```

### Passo 23 — `i68` (caso 4e → 5e)

```
i68
68 entra VERMELHO (filho esquerdo de 72):
       78(P)
      /     \
    44(P)   90(P)
      \
      72(V)
      /
    68(V)

P = 72(V); U = nil (tio preto); G = 44(P); z = 68 é filho ESQUERDO de um pai DIREITO (INTERNO)
CASO 4e: rotação DIREITA no pai 72; z vira 72 (agora filho DIREITO = EXTERNO):
       78(P)
      /     \
    44(P)   90(P)
      \
      68(V)
        \
        72(V)

CASO 5e: pai 68 -> PRETO, avô 44 -> VERMELHO; rotação ESQUERDA no avô 44:
       78(P)
      /     \
    68(P)   90(P)
    /   \
  44(V) 72(V)

FIM
```

### Passo 24 — `i25` (caso 3)

```
i25
25 entra VERMELHO (filho esquerdo de 44):
       78(P)
      /     \
    68(P)   90(P)
    /   \
  44(V) 72(V)
  /
25(V)

P = 44(V); U = 72(V) (tio vermelho); G = 68(P)
CASO 3: P(44) e U(72) -> PRETO, G(68) -> VERMELHO; z sobe para 68
       78(P)
      /     \
    68(V)   90(P)
    /   \
  44(P) 72(P)
  /
25(V)

pai de 68 (78) é preto -> fim
```

### Passo 25 — remover `90` (**caso 2e → 4e**)

```
remove 90
M = 90(P); N = nil (filho direito do 78); P = 78(P); S = 68(V) (irmão esquerdo, vermelho)
       78(P)
      /     \
    68(V)   90(P)
    /   \
  44(P) 72(P)
  /
25(V)

CASO 2e (S vermelho): troca cores P/S (78 -> V, 68 -> P) + rotação DIREITA em 78:
       68(P)
      /     \
    44(P)   78(V)
    /       /
  25(V)   72(P)

Agora S = 72(P) (preto, filhos pretos) e P = 78(V) -> CASO 4e
CASO 4e: troca cores S/P (72 -> V, 78 -> P):
       68(P)
      /     \
    44(P)   78(P)
    /       /
  25(V)   72(V)

FIM
```

> **Letras do professor:** **A** = M preto com filho/sucessor vermelho (passos 3 e 9); **B** = M vermelho (passo 11 — hipótese, não confirmado); **C** = M e C pretos (o caso complexo, subdividido em 1-rem…6-rem — o passo 4 é o 1-rem). A numeração **1-rem…6-rem** fica como principal.

**Checagem final (passo 25):** 1 ok | 2 ok | 3 ok (68 preta) | 4 ok (25(V) e 72(V) só têm nil) | 5 ok (3 pretos em todos os caminhos, contando o nil).

## Exemplo do professor — trace gráfico: `i25, i40, r25, r40, i77, i13, i30, i42, r30, r77, i50, i22, i33, i48, i49, r13, r22, r42`

> **Como ler:** cada operação mostra o estado **passo a passo**: primeiro o nó entrando **vermelho**; depois cada caso aplicado (3, 4, 5, 6, 1...). Círculo = chave; **vermelho/preto** = cor; **`nil`** = folha preta; **borda azul** = nó recém-inserido; **borda laranja** = nós do caso atual. **Aqui as remoções usam predecessor** (como no exemplo do professor); o exemplo consolidado acima usa sucessor.

### Passo 1 — `i25`

**insere 25 (vermelho) — raiz**

![insere 25](../../img/rb/rb-prof-01-i25-insere.svg)

**CASO 1: raiz preta**

![caso 1](../../img/rb/rb-prof-02-i25-caso1.svg)

### Passo 2 — `i40`

**insere 40 (vermelho) — CASO 2: pai 25 preto (nada)**

![insere 40](../../img/rb/rb-prof-03-i40-insere.svg)

### Passo 3 — `r25`

**remove 25; N = 40 — M preto + C vermelho**

![remove 25](../../img/rb/rb-prof-04-r25-remove.svg)

**SIMPLES: repinta C de preto**

![repinta 40](../../img/rb/rb-prof-05-r25-repinta.svg)

### Passo 4 — `r40`

**CASO 1-REM: N = nil é a nova raiz**

![remove 40](../../img/rb/rb-prof-06-r40-remove.svg)

### Passo 5 — `i77`

**insere 77 (vermelho) — raiz**

![insere 77](../../img/rb/rb-prof-07-i77-insere.svg)

**CASO 1: raiz preta**

![caso 1](../../img/rb/rb-prof-08-i77-caso1.svg)

### Passo 6 — `i13`

**insere 13 (vermelho) — CASO 2: pai 77 preto (nada)**

![insere 13](../../img/rb/rb-prof-09-i13-insere.svg)

### Passo 7 — `i30`

**insere 30 (vermelho); pai 13 vermelho**

![insere 30](../../img/rb/rb-prof-10-i30-insere.svg)

**CASO 4 (interno): rotação no pai**

![caso 4](../../img/rb/rb-prof-11-i30-caso4.svg)

**CASO 5 (externo): rotação no avô**

![caso 5](../../img/rb/rb-prof-12-i30-caso5.svg)

### Passo 8 — `i42`

**insere 42 (vermelho); pai 77 vermelho**

![insere 42](../../img/rb/rb-prof-13-i42-insere.svg)

**CASO 3 (espelhado, tio vermelho): pai/tio → PRETO, avô → VERMELHO**

![caso 3](../../img/rb/rb-prof-14-i42-caso3e.svg)

**CASO 1: raiz preta**

![caso 1](../../img/rb/rb-prof-15-i42-caso1.svg)

### Passo 9 — `r30`

**remove 30 — predecessor 13 ocupa; N = nil**

![remove 30](../../img/rb/rb-prof-16-r30-remove.svg)

**CASO 5-REM: rotação em S (77)**

![caso 5-rem](../../img/rb/rb-prof-17-r30-caso5.svg)

**CASO 6-REM: rotação em P (13)**

![caso 6-rem](../../img/rb/rb-prof-18-r30-caso6.svg)

### Passo 10 — `r77`

**remove 77; N = nil**

![remove 77](../../img/rb/rb-prof-19-r77-remove.svg)

**CASO 3-REM (espelhado): S vermelho → problema sobe → 1-REM (raiz)**

![caso 3-rem](../../img/rb/rb-prof-20-r77-caso3e.svg)

### Passo 11 — `i50`

**insere 50 (vermelho) — CASO 2: pai 42 preto (nada)**

![insere 50](../../img/rb/rb-prof-21-i50-insere.svg)

### Passo 12 — `i22`

**insere 22 (vermelho); pai 13 vermelho**

![insere 22](../../img/rb/rb-prof-22-i22-insere.svg)

**CASO 3 (tio vermelho): pai/tio → PRETO, avô → VERMELHO**

![caso 3](../../img/rb/rb-prof-23-i22-caso3.svg)

**CASO 1: raiz preta**

![caso 1](../../img/rb/rb-prof-24-i22-caso1.svg)

### Passo 13 — `i33`

**insere 33 (vermelho); pai 22 vermelho**

![insere 33](../../img/rb/rb-prof-25-i33-insere.svg)

**CASO 5 (espelhado, externo): rotação no avô**

![caso 5](../../img/rb/rb-prof-26-i33-caso5e.svg)

### Passo 14 — `i48`

**insere 48 (vermelho) — CASO 2: pai 50 preto (nada)**

![insere 48](../../img/rb/rb-prof-27-i48-insere.svg)

### Passo 15 — `i49`

**insere 49 (vermelho); pai 48 vermelho**

![insere 49](../../img/rb/rb-prof-28-i49-insere.svg)

**CASO 4 (interno): rotação no pai**

![caso 4](../../img/rb/rb-prof-29-i49-caso4.svg)

**CASO 5 (externo): rotação no avô**

![caso 5](../../img/rb/rb-prof-30-i49-caso5.svg)

### Passo 16 — `r13`

**remove 13; N = nil — SIMPLES: a cor que saiu era vermelha (sem fixup)**

![remove 13](../../img/rb/rb-prof-31-r13-remove.svg)

### Passo 17 — `r22`

**remove 22; N = 33 — M preto + C vermelho**

![remove 22](../../img/rb/rb-prof-32-r22-remove.svg)

**SIMPLES: repinta C de preto**

![repinta 33](../../img/rb/rb-prof-33-r22-repinta.svg)

### Passo 18 — `r42`

**remove 42 — predecessor 33 ocupa; N = nil**

![remove 42](../../img/rb/rb-prof-34-r42-remove.svg)

**CASO 6-REM: rotação em P (33)**

![caso 6-rem](../../img/rb/rb-prof-35-r42-caso6.svg)

**Em ordem:** `33, 48, 49, 50`

> **Observação:** `N` é o "buraco" deixado pela remoção; quando ele é `nil`, trate-o como **nó preto** (é o `nil` que você desenha na prova). Nos exemplos de remoção acima, os `nil` que não participam do caso foram omitidos; nas figuras do exemplo do professor, **todos** os `nil` aparecem (bolinhas pretas).

> **Como traçar a remoção:** identifique `M`/`C`; se a cor que saiu é preta, marque `N` e aplique os casos (2-rem → 4-rem/5-rem/6-rem; 3-rem sobe), mostrando `P`, `S`, `SL`, `SR`, as cores e as rotações. O **caso 3-rem** é o único que **repete** (sobe o problema). (A tabela completa dos 6 casos está no resumo `9-Árvore Vermelho e Preto.md`, seção 5.1.)

> **Como traçar na prova:** a cada inserção anote `z`, o **pai**, o **avô** e o **tio**; escreva o caso (1–5 — ou espelhado), as **recolorações** e as **rotações**; redesenhe a árvore com as cores **e os `nil`**. Lembre: **raiz preta** no final.
