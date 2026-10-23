# Árvore Rubro-Negra — passo a passo

**Como funciona:** insere como BST, **sempre vermelho**; depois o **fixup** conserta as violações comparando o **tio** e aplicando **recolorações** (caso 1) e **rotações** (casos 2 e 3). No fim, a **raiz é pintada de preto**.

**Fórmulas importantes:**
- **As 5 regras (DECORAR — ordem do professor):** (1) todo nó é **vermelho ou preto**; (2) toda folha **`nil` é preta**; (3) a **raiz é preta**; (4) **vermelho não pode ter filho vermelho**; (5) todo caminho de um nó até as folhas tem o **mesmo nº de nós pretos**
- O nó novo entra **VERMELHO** → só as propriedades **3** (se for raiz) e **4** (pai vermelho) podem violar
- **Caso 1:** tio **VERMELHO** → pai e tio viram **preto**, avô vira **vermelho**, `z` **sobe para o avô**
- **Caso 2:** tio **PRETO** e `z` é **filho interno** (direito, se o pai é filho esquerdo) → **left-rotate no pai** → vira caso 3
- **Caso 3:** tio **PRETO** e `z` é **filho externo** → pai vira **preto**, avô vira **vermelho** → **right-rotate no avô** → **termina**
- Se o pai for **filho direito**, tudo é **espelhado** (trocando left ↔ right)
- As rotações **preservam o percurso em ordem**
- **Numeração da Wikipedia** (página extra do professor, versão **15/10/2019, oldid 921353757**): caso **3** = nosso **caso 1** (tio vermelho); caso **4** = **caso 2** (rotação no pai); caso **5** = **caso 3** (rotação no avô). Detalhes no resumo `9-Árvore Vermelho e Preto.md` (seção 4.3)
- **Remoção (Wikipedia):** se a cor que saiu é **vermelha** → nada; se o substituto (`C`) é **vermelho** → pinta de **preto**; se ambos **pretos** → marque **`N`** (o "buraco", muitas vezes o `nil`) e aplique os casos **1–6**: **2** = irmão `S` vermelho (troca cores + rotação em `P`); **3** = `P`, `S` e filhos pretos (`S` vermelho, o problema **sobe**); **4** = `P` vermelho (troca cores `S`/`P`); **5** = `S` preto com `SL` vermelho → rotação em `S` vira 6; **6** = `S` preto com `SR` vermelho → rotação em `P`. Para `N` à direita, tudo **espelhado** (detalhes na seção de remoção abaixo)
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
| Inserir nó **vermelho** | **4**, se o pai é vermelho | vermelho com filho vermelho | **casos 1/2/3** (o tio manda) |
| Remover nó **vermelho** | nenhuma | a altura negra não muda | nada |
| Remover **preto** com filho **vermelho** `C` | **5** (+ **4** se o pai é vermelho) | `C` vermelho sobe e falta 1 preto | **repintar `C` de preto** |
| Remover **preto** com filho **preto/nil** | **5** | falta 1 preto no caminho de `N` | **casos 1–6** (só o 3 repete) |

**Como contar a altura negra (regra 5):** desça da raiz até cada `nil` e conte os **nós pretos** (incluindo o `nil` final). Todos os caminhos devem dar o **mesmo número** — é essa conta que os casos de remoção tentam acertar de novo.

**Leitura dos casos pela regra:**
- **Inserção:** os casos 1/2/3 matam o **vermelho-vermelho** (regra 4) **sem** mudar a altura negra (regra 5); no fim, a raiz é pintada de preto (regra 3);
- **Remoção:** os casos 1–6 devolvem **1 preto** ao caminho de `N` (regra 5) — o caso 4 troca cores `S`/`P`, os casos 5/6 rotacionam e o 3 só sobe o problema.

---

## Exemplo 1 (do professor — CASOS 1 → 2 → 3): inserir `4`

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

z = 4; pai 5(V) e tio 8(V) -> CASO 1 (tio vermelho)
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

z = 7; pai 2(V), tio 14(P) -> CASO 2 (tio preto, z é filho DIREITO)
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

  (z agora é o 2, filho ESQUERDO) -> CASO 3 (tio preto, z filho externo)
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

FIM: inserção concluída (nem precisou repintar a raiz — 7 já ficou preto no caso 3)
Checagem: 1 ok | 2 ok | 3 ok (7 preta) | 4 ok (nenhum vermelho com filho vermelho) | 5 ok (3 pretos em todos os caminhos, contando o nil)
```

## Exemplo 2 (espelhado — CASO 3 direto): `[10, 20, 30]`

```
10 entra como raiz -> pintada de PRETO
       10(P)
      /     \
   nil(P)  nil(P)

20 entra vermelho (filho direito de 10)
       10(P)
      /     \
   nil(P)  20(V)
          /     \
       nil(P)  nil(P)

30 entra vermelho (filho direito de 20):
  z = 30; pai 20(V); tio = irmão esquerdo do pai = nil(P) -> CASO 3 ESPELHADO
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
41 entra como raiz -> pintada de PRETO
      41(P)
     /     \
  nil(P)  nil(P)

38: filho esquerdo de 41 (pai preto, não viola)
      41(P)
     /     \
  38(V)   nil(P)
  /   \
nil   nil

31: filho esquerdo de 38; pai 38(V), tio = 41(P) -> CASO 3
    pai 38 -> PRETO, avô 41 -> VERMELHO; right-rotate no avô 41
      38(P)
     /     \
  31(V)   41(V)
  /  \    /   \
nil nil nil  nil

12: filho esquerdo de 31; pai 31(V), tio 41(V) -> CASO 1
    pai 31 -> P, tio 41 -> P, avô 38 -> V; z sobe para 38;
    como 38 é a raiz, ela é repintada de PRETO
      38(P)
     /     \
  31(P)   41(P)
  /   \   /   \
12(V) nil nil nil
 /  \
nil nil

19: filho direito de 12; pai 12(V), tio 31(P) -> CASO 2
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

    z = 12 agora é filho ESQUERDO -> CASO 3
    pai 19 -> P, avô 31 -> V; right-rotate no avô 31:
      38(P)
     /     \
  19(P)   41(P)
  /   \   /   \
12(V) 31(V) nil nil
 /  \  /  \
nil nil nil nil

8 (filho esquerdo de 12); pai 12(V), tio 31(V) -> CASO 1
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

| Caso | Situação | Ação |
|---|---|---|
| **1** | `N` é a nova **raiz** | termina |
| **2** | irmão `S` **vermelho** | troca cores de `P` e `S` + **rotação em `P`**; continua |
| **3** | `P`, `S` e filhos de `S` **pretos** | **`S` vira vermelho** — o problema **sobe para `P`** (repete) |
| **4** | `S` e filhos pretos, **`P` vermelho** | troca cores de `S` e `P` → termina |
| **5** | `S` preto, `SL` vermelho e `SR` preto | **rotação à direita em `S`** + troca cores → vira caso 6 |
| **6** | `S` preto, `SR` vermelho | **rotação à esquerda em `P`** + troca cores → termina |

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

> **Observação:** `N` é o "buraco" deixado pela remoção; quando ele é `nil`, trate-o como **nó preto** (é o `nil` que você desenha na prova). Os `nil` que não participam do caso foram omitidos para não poluir.

> **Como traçar a remoção:** identifique `M`/`C`; se a cor que saiu é preta, marque `N` e aplique os casos (2 → 3/4/5/6), mostrando `P`, `S`, `SL`, `SR`, as cores e as rotações. O **caso 3** é o único que **repete** (sobe o problema). (A tabela completa dos 6 casos está no resumo `9-Árvore Vermelho e Preto.md`, seção 5.1.)

> **Como traçar na prova:** a cada inserção anote `z`, o **pai**, o **avô** e o **tio**; escreva o caso (1, 2 ou 3 — ou espelhado), as **recolorações** e as **rotações**; redesenhe a árvore com as cores **e os `nil`**. Lembre: **raiz preta** no final.
