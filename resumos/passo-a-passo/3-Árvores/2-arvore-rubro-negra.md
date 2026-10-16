# Árvore Rubro-Negra — passo a passo

**Como funciona:** insere como BST, **sempre vermelho**; depois o **fixup** conserta as violações comparando o **tio** e aplicando **recolorações** (caso 1) e **rotações** (casos 2 e 3). No fim, a **raiz é pintada de preto**.

**Fórmulas importantes:**
- **As 5 regras (DECORAR — ordem do professor):** (1) todo nó é **vermelho ou preto**; (2) toda folha **`nil` é preta**; (3) a **raiz é preta**; (4) **vermelho não pode ter filho vermelho**; (5) todo caminho de um nó até as folhas tem o **mesmo nº de nós pretos**
- O nó novo entra **VERMELHO** → só as propriedades **2** (se for raiz) e **4** (pai vermelho) podem violar
- **Caso 1:** tio **VERMELHO** → pai e tio viram **preto**, avô vira **vermelho**, `z` **sobe para o avô**
- **Caso 2:** tio **PRETO** e `z` é **filho interno** (direito, se o pai é filho esquerdo) → **left-rotate no pai** → vira caso 3
- **Caso 3:** tio **PRETO** e `z` é **filho externo** → pai vira **preto**, avô vira **vermelho** → **right-rotate no avô** → **termina**
- Se o pai for **filho direito**, tudo é **espelhado** (trocando left ↔ right)
- As rotações **preservam o percurso em ordem**
- **Numeração da Wikipedia** (página extra do professor, versão **15/10/2019, oldid 921353757**): caso **3** = nosso **caso 1** (tio vermelho); caso **4** = **caso 2** (rotação no pai); caso **5** = **caso 3** (rotação no avô). Detalhes no resumo `9-Árvore Vermelho e Preto.md` (seção 4.3)
- **`nil` no lugar de `null`:** o professor comentou que **`null` é "ruim"** — na estrutura, todo filho vazio aponta para o **`nil`**, uma **folha fictícia PRETA** (e única, o nó **sentinela**). É a regra 2 (toda folha `nil` é preta). **Na prova, escreva/desenhe os `nil`!** (nos exemplos abaixo, **todas** as árvores mostram os `nil`)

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
```

> **Como traçar na prova:** a cada inserção anote `z`, o **pai**, o **avô** e o **tio**; escreva o caso (1, 2 ou 3 — ou espelhado), as **recolorações** e as **rotações**; redesenhe a árvore com as cores **e os `nil`**. Lembre: **raiz preta** no final.
