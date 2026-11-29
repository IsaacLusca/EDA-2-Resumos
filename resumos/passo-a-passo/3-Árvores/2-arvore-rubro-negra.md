# Árvore Rubro-Negra — passo a passo

## Consulta rápida — RB (regras e casos)

**As 5 regras (ordem do professor — decorar):**
1. Todo nó é **vermelho** ou **preto**.
2. Toda folha **`nil` é preta**.
3. A **raiz é preta**.
4. **Vermelho não pode ter filho vermelho**.
5. Todo caminho de um nó até as folhas tem o **mesmo número de nós pretos**.

### Inserção (Wikipedia 1–5)

| Caso | Situação | Ação |
|---|---|---|
| **1** | `N` é a raiz | pinta `N` de **preto** |
| **2** | pai `P` é preto | nada |
| **3** | tio `U` vermelho | `P` e `U` pretos, avô `G` vermelho; sobe `N = G` e repete |
| **4** | tio preto e `N` é filho **interno** | rotação no pai; **depois da rotação, `N` passa a ser o antigo pai e `P` o nó que subiu**; vira o caso 5 |
| **5** | tio preto e `N` é filho **externo** | `P` preto, `G` vermelho, rotação no avô; termina |

> Pai de `N` à direita: casos **3/4/5 espelhados**.

### Remoção — letras A, B, C

| Caso | Situação | Ação |
|---|---|---|
| **A** | o nó removido é **vermelho** | remove; **nada** a fazer |
| **B** | o nó removido é **preto** e o **filho que sobe** é **vermelho** | **repinta o filho de preto** |
| **C** | o nó removido e o filho são **pretos** | **déficit de preto** → **C1…C6** |

### Remoção — casos dentro de C

| Caso | Situação | Ação |
|---|---|---|
| **C1** | `N` é a nova raiz | termina |
| **C2** | irmão `S` vermelho | troca cores `P`/`S` + rotação em `P`; **vai para C4/C5/C6** |
| **C3** | `P`, `S` e filhos de `S` pretos | `S` vermelho; sobe para `P` e **recomeça em C1** |
| **C4** | `S` e filhos pretos, `P` vermelho | troca cores `S`/`P`; termina |
| **C5** | `S` preto, `SL` vermelho e `SR` preto | rotação à direita em `S` + troca cores `S`/`SL`; vira C6 |
| **C6** | `S` preto e `SR` vermelho | rotação à esquerda em `P` + troca cores `P`/`S` + `SR` preto; termina |

> **Notação:** a Wikipedia chama de **1-rem … 6-rem**; o PDF do aluno chama de **Caso 1 … Caso 6**. Aqui uso **C1 … C6** para não confundir com a inserção 1–5. No **exemplo gráfico do professor** (final), os sub-casos aparecem como **C1 … C6**. O exemplo consolidado completo está no [`2.1`](2.1-arvore-rubro-negra.md), no estilo do quadro (troca até folha + X + A/B/C). Os exemplos **R1–R5** em texto usam a remoção **padrão da Wikipedia** (substitui/repinta) e a numeração **1-rem…6-rem**.
>
> **No exemplo gráfico:** a remoção troca o alvo até uma folha, marca **X** e classifica **A** (folha vermelha) ou **C** (folha preta). Por isso o **Caso B** (nó removido preto + filho que sobe vermelho) é teórico e não aparece nesse exemplo.

> `N` filho direito: **2/5/6 espelhados**.
>
> **Atenção:** o **C6 sozinho é uma rotação simples em `P`**; a “dupla” é a sequência **C5 → C6**.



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
- **`N` na inserção** = o **nó recém-inserido** (o `z` do CLRS); **`N` na remoção** = o nó que ficou no lugar do removido (o **filho que sobe**; muitas vezes o `nil`). O removido é o nó marcado com **X**.
- **Remoção:** se a cor que saiu é **vermelha** → nada; se o **filho que sobe** é **vermelho** → pinta de **preto**; se ambos **pretos** → marque **`N`** (o "buraco", muitas vezes o `nil`) e aplique os casos **C1…C6** (Wikipedia: 1-rem…6-rem): **Caso 2** = irmão `S` vermelho (troca cores + rotação em `P`); **Caso 3** = `P`, `S` e filhos pretos (`S` vermelho, o problema **sobe**); **Caso 4** = `P` vermelho (troca cores `S`/`P`); **Caso 5** = `S` preto com `SL` vermelho → rotação em `S` vira C6; **Caso 6** = `S` preto com `SR` vermelho → rotação em `P`. Para `N` à direita, tudo **espelhado** (detalhes na seção de remoção abaixo)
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
| Remover **preto** com **filho que sobe vermelho** | **5** (+ **4** se o pai é vermelho) | o filho vermelho sobe e falta 1 preto | **repintar o filho de preto** |
| Remover **preto** com filho **preto/nil** | **5** | falta 1 preto no caminho de `N` | **casos C1…C6** (só o C3 repete) |

**Como contar a altura negra (regra 5):** desça da raiz até cada `nil` e conte os **nós pretos** (incluindo o `nil` final). Todos os caminhos devem dar o **mesmo número** — é essa conta que os casos de remoção tentam acertar de novo.

**Leitura dos casos pela regra:**
- **Inserção:** os casos 3/4/5 matam o **vermelho-vermelho** (regra 4) **sem** mudar a altura negra (regra 5); no fim, a raiz é pintada de preto (regra 3);
- **Remoção:** os casos **C1…C6** devolvem **1 preto** ao caminho de `N` (regra 5) — o C4 troca cores `S`/`P`, os C5/C6 rotacionam e o C3 só sobe o problema.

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
>
> **Nesta seção:** a teoria da Wikipedia (substitui/repinta, `1-rem…6-rem`). O **exemplo gráfico do professor** no fim usa o estilo do quadro: troca até folha + X + A/B/C + C1…C6.

**Procedimento geral:** remove como BST comum (nó com 2 filhos → sucessor/predecessor). Depois:
- Se a cor do nó que **saiu** é **VERMELHA** → nada a fazer (**nenhuma regra quebra**: a altura negra não muda);
- Se é **PRETA** e o **filho que sobe** é **VERMELHO** → **repinta o filho de preto** (**regras 4 e 5**);
- Se ambos são **pretos** → falta **1 preto** nos caminhos que passavam por ali (**regra 5**): rebalancear a partir de **`N`** (o nó que ficou no lugar — muitas vezes o **`nil`**).

**Notação:** `N` = nó que ficou no lugar do removido (o "buraco", muitas vezes `nil`); `P` = pai; `S` = irmão ("sibling"); `SL`/`SR` = filhos de `S`.

| Caso (rem) | Situação | Ação |
|---|---|---|
| **1-rem** | `N` é a nova **raiz** | termina |
| **2-rem** | irmão `S` **vermelho** | troca cores de `P` e `S` + **rotação em `P`**; continua (vai para **4-rem/5-rem/6-rem**) |
| **3-rem** | `P`, `S` e filhos de `S` **pretos** | **`S` vira vermelho** — o problema **sobe para `P`** (recomeça no **caso 1** com `P`) |
| **4-rem** | `S` e filhos pretos, **`P` vermelho** | troca cores de `S` e `P` → termina |
| **5-rem** | `S` preto, `SL` vermelho e `SR` preto (N filho esquerdo) | **rotação à direita em `S`** + troca cores de `S` com o novo pai (`SL`) → vira caso 6-rem |
| **6-rem** | `S` preto, `SR` vermelho (N filho esquerdo) | **rotação à esquerda em `P`** + troca cores `P`/`S` + `SR` vira preto → termina |

> **Numeração:** os casos de remoção **1-rem … 6-rem** são os da Wikipedia (para não confundir com os casos 1–5 da inserção). **Letras do professor (confirmadas):** **A** = nó removido vermelho; **B** = nó removido preto + filho que sobe vermelho (repinta o filho); **C** = nó removido e filho pretos (déficit → C1…C6). No exemplo gráfico do professor (final), o alvo é trocado até folha, então só aparecem **A** e **C**. Na prova, numere **A/B/C** e, dentro de C, **C1…C6**.

> Para `N` **filho direito**, tudo é **espelhado** (troca left ↔ right).

### Casos simples (sem fixup)

**Nó removido vermelho** — remover `3` de `[2, 1, 3]`:

```
Antes:
        2(P)
       /     \
    1(V)     3(V)

Remove 3 (folha VERMELHA) -> passa um vermelho a menos nos caminhos; nada viola
(nó removido vermelho -> não faz fixup)

Depois:
        2(P)
       /
    1(V)   (nil à direita)

Checagem: 1 ok | 2 ok | 3 ok (2 preta) | 4 ok (1(V) abaixo de 2(P)) | 5 ok (2 pretos em todos os caminhos, contando o nil)
```

**Nó removido preto e filho que sobe vermelho** — remover `5` de `[5, 4]`:

```
Antes:
    5(P)
   /
 4(V)

Remove 5 -> sobe o filho 4(V); repinta o filho de PRETO (restaura as regras 4 e 5)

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

## Exemplo consolidado (estilo do professor)

O passo a passo completo da **sequência do consolidado**, com **52 figuras** e remoções no **estilo do quadro** (troca até folha, X, A/B/C, C1…C6), está no [`2.1-arvore-rubro-negra.md`](2.1-arvore-rubro-negra.md). O [`2.2`](2.2-arvore-rubro-negra.md) divide essa mesma sequência em **3 blocos de treino**.

> **Por que não repetir aqui:** o texto antigo usava **sucessor** e a numeração `1-rem…6-rem`; isso muda o caso do `r30` (com sucessor 40 vermelho dá **A**; com predecessor 13 preto dá **C → 5 → 6**). Para não manter duas versões conflitantes, a versão com figuras e **predecessor** ficou só no `2.1`.

## Exemplo do professor — trace gráfico: `i25, i40, r25, r40, i77, i13, i30, i42, r30, r77, i50, i22, i33, i48, i49, r13, r22, r42`

> **Versão standalone:** o mesmo exemplo, com as explicações “Por quê?”, está no [`2.3-arvore-rubro-negra.md`](2.3-arvore-rubro-negra.md). Os **padrões antes/depois** de cada caso estão no [`2.4-padroes-rubro-negra.md`](2.4-padroes-rubro-negra.md).

> **Como ler:** cada operação mostra o estado **passo a passo**: primeiro o nó entrando **vermelho**; depois cada caso aplicado. Círculo = chave; **vermelho/preto** = cor; **`nil`** = folha preta; **borda azul** = nó recém-inserido; **borda verde** = nó que subiu na troca; **borda laranja** = nós do caso atual; **X vermelho** = nó removido.
>
> **Etiquetas:** inserção `N`/`P`/`G`/`U`; remoção `N` (déficit/nil), `P`/`S`/`SL`/`SR`.
>
> **Convenção:** remoções com **predecessor**; o alvo é **trocado até virar folha**, como no quadro; **A** = folha vermelha, **C** = folha preta; dentro de C, **C1…C6** (sem “-rem”). Esta é a **sequência do professor**; a sequência do consolidado, também com predecessor, está no [`2.1`](2.1-arvore-rubro-negra.md).

### Passo 1 — `i25`

**insere 25 (vermelho) — raiz**

> **Por quê?** 25 entra vermelho e é a raiz → Caso 1: pinta de preto.

![i25 — insere](../../img/rb/rb-prof-01-i25-insere.svg)

**Caso 1: raiz 25 preta**

> **Por quê?** A raiz 25 é pintada de preto.

![i25 — Caso 1](../../img/rb/rb-prof-02-i25-caso1.svg)

### Passo 2 — `i40`

**insere 40 (vermelho) — Caso 2: pai 25 preto (nada)**

> **Por quê?** 40 entra vermelho, mas o pai (25) é preto → Caso 2: nada a fazer.

![i40 — insere](../../img/rb/rb-prof-03-i40-insere.svg)

### Passo 3 — `r25`

**25 ↔ 40: 40 sobe preto, 25 desce vermelho → Caso A**

> **Por quê?** 25 troca de lugar e desce vermelho; é uma folha vermelha → Caso A: nada a fazer.

![r25 — troca (Caso A)](../../img/rb/rb-prof-04-r25-remove.svg)

**Caso A: 25 removido; 40 (preto) é a raiz**

> **Por quê?** Caso A: o 25 saiu; a árvore continua válida.

![r25 — fim (Caso A)](../../img/rb/rb-prof-05-r25-fim.svg)

### Passo 4 — `r40`

**remove 40 (preto, folha); o filho que sobe é nil (preto) → Caso C; N = nil é a nova raiz**

> **Por quê?** 40 é uma folha preta; o buraco N = nil vira a raiz → C1: termina.

![r40 — remove (Caso C)](../../img/rb/rb-prof-06-r40-remove.svg)

### Passo 5 — `i77`

**insere 77 (vermelho) — raiz**

> **Por quê?** 77 entra vermelho e é a raiz → Caso 1: pinta de preto.

![i77 — insere](../../img/rb/rb-prof-07-i77-insere.svg)

**Caso 1: raiz 77 preta**

> **Por quê?** A raiz 77 é pintada de preto.

![i77 — Caso 1](../../img/rb/rb-prof-08-i77-caso1.svg)

### Passo 6 — `i13`

**insere 13 (vermelho) — Caso 2: pai 77 preto (nada)**

> **Por quê?** 13 entra vermelho, mas o pai (77) é preto → Caso 2: nada a fazer.

![i13 — insere](../../img/rb/rb-prof-09-i13-insere.svg)

### Passo 7 — `i30`

**insere 30 (vermelho); pai 13 vermelho, avô 77, tio nil**

> **Por quê?** 30 entra vermelho. O pai (13) é vermelho e o tio (nil) é preto. O 30 é filho interno → Caso 4.

![i30 — insere](../../img/rb/rb-prof-10-i30-insere.svg)

**Caso 4 (interno): rotação no pai 13; agora N = 13 e P = 30**

> **Por quê?** Antes da rotação: N = 30 (vermelho), P = 13 (vermelho) e tio nil (preto); 30 é filho interno → Caso 4: rotaciona no pai 13. Depois da rotação, os papéis viram: N = 13 e P = 30.

![i30 — Caso 4](../../img/rb/rb-prof-11-i30-caso4-np.svg)

**Caso 5 (externo): P 30 preto, G 77 vermelho, rotação à direita no avô 77**

> **Por quê?** Depois do Caso 4, o 30 subiu e o 13 desceu. Agora o vermelho-vermelho é entre o N=13 (vermelho) e o P=30 (vermelho); o G=77 é preto. O 13 é filho externo → Caso 5: P=30 fica preto, G=77 fica vermelho e a rotação à direita no avô deixa o 30 na raiz.

![i30 — Caso 5](../../img/rb/rb-prof-12-i30-caso5-np.svg)

### Passo 8 — `i42`

**insere 42 (vermelho); pai 77 vermelho, avô 30, tio 13 vermelho**

> **Por quê?** 42 entra vermelho. O pai (77) é vermelho e o tio (13) também é vermelho → Caso 3.

![i42 — insere](../../img/rb/rb-prof-13-i42-insere.svg)

**Caso 3e: tio 13 vermelho → P/U pretos, G vermelho; N sobe para 30**

> **Por quê?** O pai (77) e o tio (13) são vermelhos → Caso 3: os dois ficam pretos, o avô (30) fica vermelho e o 42 sobe para o avô.

![i42 — Caso 3e](../../img/rb/rb-prof-14-i42-caso3e.svg)

**Caso 1: raiz 30 preta**

> **Por quê?** O 30 subiu para a raiz e está vermelho → Caso 1: pinta de preto.

![i42 — Caso 1](../../img/rb/rb-prof-15-i42-caso1.svg)

### Passo 9 — `r30`

**30 troca com o predecessor 13: 13 sobe, 30 desce preto → Caso C**

> **Por quê?** 30 é uma folha preta; sobra um buraco N = nil preto → Caso C.

![r30 — troca (Caso C)](../../img/rb/rb-prof-16-r30-remove.svg)

**CASO C5:** N = nil, P = 13, S = 77, SL = 42 vermelho → rotação à direita em S

> **Por quê?** O irmão (S = 77) é preto e o filho esquerdo dele (SL = 42) é vermelho → C5: rotaciona no irmão; depois cai no C6.

![r30 — C5](../../img/rb/rb-prof-17-r30-caso5.svg)

**CASO C6:** rotação à esquerda em P; S = 42 assume a cor de P; SR = 77 preto

> **Por quê?** Depois do C5, o irmão (S = 42) é preto e o filho direito dele (SR = 77) é vermelho → C6: rotaciona no pai; termina.

![r30 — C6](../../img/rb/rb-prof-18-r30-caso6.svg)

### Passo 10 — `r77`

**remove 77 (preto, folha); o filho que sobe é nil (preto) → Caso C**

> **Por quê?** 77 é uma folha preta; sobra um buraco N = nil preto → Caso C.

![r77 — remove (Caso C)](../../img/rb/rb-prof-19-r77-remove.svg)

**CASO C3e:** N = 42 (raiz); o antigo S (13) fica vermelho; termina

> **Por quê?** O antigo pai e o irmão eram pretos → C3e: o irmão fica vermelho; o problema sobe para a raiz e termina.

![r77 — C3e](../../img/rb/rb-prof-20-r77-caso3e.svg)

### Passo 11 — `i50`

**insere 50 (vermelho) — Caso 2: pai 42 preto (nada)**

> **Por quê?** 50 entra vermelho, mas o pai (42) é preto → Caso 2: nada a fazer.

![i50 — insere](../../img/rb/rb-prof-21-i50-insere.svg)

### Passo 12 — `i22`

**insere 22 (vermelho); pai 13 vermelho, avô 42, tio 50 vermelho**

> **Por quê?** 22 entra vermelho. O pai (13) é vermelho e o tio (50) também é vermelho → Caso 3.

![i22 — insere](../../img/rb/rb-prof-22-i22-insere.svg)

**Caso 3: tio 50 vermelho → P/U pretos, G vermelho; N sobe para 42**

> **Por quê?** O pai (13) e o tio (50) são vermelhos → Caso 3: os dois ficam pretos, o avô (42) fica vermelho e o 22 sobe para o avô.

![i22 — Caso 3](../../img/rb/rb-prof-23-i22-caso3.svg)

**Caso 1: raiz 42 preta**

> **Por quê?** O 42 subiu para a raiz e está vermelho → Caso 1: pinta de preto.

![i22 — Caso 1](../../img/rb/rb-prof-24-i22-caso1.svg)

### Passo 13 — `i33`

**insere 33 (vermelho); pai 22 vermelho, avô 13, tio nil**

> **Por quê?** 33 entra vermelho. O pai (22) é vermelho e o tio (nil) é preto. O 33 é filho externo → Caso 5.

![i33 — insere](../../img/rb/rb-prof-25-i33-insere.svg)

**Caso 5e (externo): P 22 preto, G 13 vermelho, rotação à esquerda no avô 13**

> **Por quê?** O pai (22) é vermelho, o tio (nil) é preto e o 33 é filho externo → Caso 5: o pai fica preto, o avô fica vermelho e a rotação no avô deixa o 33 no lugar.

![i33 — Caso 5e](../../img/rb/rb-prof-26-i33-caso5e.svg)

### Passo 14 — `i48`

**insere 48 (vermelho) — Caso 2: pai 50 preto (nada)**

> **Por quê?** 48 entra vermelho, mas o pai (50) é preto → Caso 2: nada a fazer.

![i48 — insere](../../img/rb/rb-prof-27-i48-insere.svg)

### Passo 15 — `i49`

**insere 49 (vermelho); pai 48 vermelho, avô 50, tio nil**

> **Por quê?** 49 entra vermelho. O pai (48) é vermelho e o tio (nil) é preto. O 49 é filho interno → Caso 4.

![i49 — insere](../../img/rb/rb-prof-28-i49-insere.svg)

**Caso 4 (interno): rotação no pai 48; agora N = 48 e P = 49**

> **Por quê?** Antes da rotação: N = 49 (vermelho), P = 48 (vermelho) e tio nil (preto); 49 é filho interno → Caso 4: rotaciona no pai 48. Depois da rotação, os papéis viram: N = 48 e P = 49.

![i49 — Caso 4](../../img/rb/rb-prof-29-i49-caso4-np.svg)

**Caso 5 (externo): P 49 preto, G 50 vermelho, rotação à direita no avô 50**

> **Por quê?** Depois do Caso 4, o 49 subiu e o 48 desceu. Agora o vermelho-vermelho é entre o N=48 (vermelho) e o P=49 (vermelho); o G=50 é preto. O 48 é filho externo → Caso 5: P=49 fica preto, G=50 fica vermelho e a rotação à direita no avô deixa o 49 na raiz.

![i49 — Caso 5](../../img/rb/rb-prof-30-i49-caso5-np.svg)

### Passo 16 — `r13`

**remove 13 (vermelho, folha); o filho que sobe é nil (preto) → Caso A; nada a fazer**

> **Por quê?** 13 é uma folha vermelha → Caso A: nada a fazer.

![r13 — remove (Caso A)](../../img/rb/rb-prof-31-r13-remove.svg)

### Passo 17 — `r22`

**22 ↔ 33: 33 sobe, 22 desce vermelho → Caso A; nada a fazer**

> **Por quê?** 22 troca de lugar e desce vermelho; é uma folha vermelha → Caso A: nada a fazer.

![r22 — troca (Caso A)](../../img/rb/rb-prof-32-r22-remove.svg)

**Caso A: 22 removido; a árvore continua válida**

> **Por quê?** Caso A: o 22 saiu; a árvore continua válida.

![r22 — fim (Caso A)](../../img/rb/rb-prof-33-r22-fim.svg)

### Passo 18 — `r42`

**42 troca com o predecessor 33: 33 sobe, 42 desce preto → Caso C**

> **Por quê?** 42 é uma folha preta; sobra um buraco N = nil preto → Caso C.

![r42 — troca (Caso C)](../../img/rb/rb-prof-34-r42-remove.svg)

**CASO C6:** rotação à esquerda em P; S = 49 assume a cor de P; SR = 50 preto

> **Por quê?** Depois do C5, o irmão (S = 49) é preto e o filho direito dele (SR = 50) é vermelho → C6: rotaciona no pai; termina.

![r42 — C6](../../img/rb/rb-prof-35-r42-caso6.svg)

**Em ordem:** `33, 48, 49, 50`

> **Observação:** `N` é o “buraco” deixado pela remoção; quando ele é `nil`, trate-o como **nó preto** (é o `nil` que você desenha na prova). Nas figuras, **todos** os `nil` aparecem (bolinhas pretas).
>
> **Como traçar a remoção:** identifique o nó a remover (o que leva **X**); troque a chave com o predecessor (ou com o filho, se houver um só) até virar **folha**. Folha **vermelha** → **Caso A** (nada); folha **preta** → **Caso C**. Em C, mostre `P`, `S`, `SL`, `SR` e aplique **C2 → C4/C5/C6**; o **C3** é o único que **sobe**; o **C5 → C6** é a sequência de duas rotações.
>
> **Como traçar na prova:** a cada inserção anote `z`, o **pai**, o **avô** e o **tio**; escreva o caso (1–5 — ou espelhado), as **recolorações** e as **rotações**; redesenhe a árvore com as cores **e os `nil`**. Lembre: **raiz preta** no final.
