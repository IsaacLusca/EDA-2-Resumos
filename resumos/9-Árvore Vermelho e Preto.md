# Árvore Rubro-Negra (Vermelho e Preto)

> **Fonte:** `2-Árvore Vermelho e Preto.zip` — slides **"Árvore Rubro-Negra"** (Siang Wun Song, IME/USP, MAC 5710 — Estruturas de Dados, 2008; "parcialmente baseados no capítulo 13" do Cormen et al.) + página **"Red–black tree" da Wikipedia** — **versão específica indicada pelo professor: 15/10/2019 (oldid 921353757)**, com as imagens e os casos de inserção/remoção detalhados.
> **Escopo:** Módulo 3 — Árvores (item **3.3 Árvore Vermelho/Preto** do plano de ensino).

---

# 1. Motivação

- Numa árvore binária de busca com `n` chaves e altura `h`, busca/inserção/remoção são **O(h)**;
- No **pior caso**, a altura de uma BST pode ser **O(n)** (árvore degenerada); no caso médio, O(log n);
- **AVL, árvores 2-3 e rubro-negras** são árvores balanceadas com altura **O(log n)**;
- As árvores **2-3** generalizam para as **B-árvores** (busca em memória secundária/disco);
- A **rubro-negra** tem altura no máximo **2·log(n + 1)** → operações **O(log n)**.

---

# 2. Definição e propriedades

Cada nó tem os campos:

| Campo | Descrição |
|---|---|
| **cor** | 1 bit: **vermelho** ou **preto** |
| **key** | valor da chave (ex.: inteiro) |
| **left / right** | ponteiros para as subárvores esquerda e direita |
| **pai** | ponteiro para o nó pai (o pai da **raiz** aponta para `nil`) |

- Quando um nó não tem filho, em vez de apontar para `nil` "de verdade", aponta para uma **folha fictícia** (todos os **nós internos** têm chaves; todas as **folhas são fictícias**);
- Por economia, todos os `nil` apontam para **uma única folha sentinela** `nil[T]`.

> **Recado do professor:** **`null` é "ruim"** — na estrutura, todo filho vazio vai para o **`nil`** (folha fictícia **PRETA**, o sentinela). **Na prova, escreva/desenhe os `nil`!** (É a regra 2: toda folha `nil` é preta.)

**As 5 regras da árvore rubro-negra (DECORAR — ordem do professor):**
1. Todo nó é **vermelho ou preto**;
2. Toda folha **`nil` é preta**;
3. A **raiz é preta**;
4. **Vermelho não pode ter filho vermelho**;
5. Para todo nó da árvore, a contagem de **nós pretos até a folha** tem que ser o **mesmo número** em todos os caminhos.

> **O professor cobra essas regras de memória** — decore nesta sequência: **cor → folha `nil` preta → raiz preta → vermelho sem filho vermelho → mesma contagem de pretos** até qualquer folha.

**Checklist para conferir a árvore (o que o professor pede na prova):**
1. só há nós **vermelhos ou pretos**? (regra 1)
2. todo **`nil`** está **preto**? (regra 2)
3. a **raiz** é **preta**? (regra 3)
4. algum **vermelho** tem **filho vermelho**? (regra 4)
5. contando os **pretos** (incluindo o `nil`) da raiz até cada folha, todos os caminhos dão o **mesmo número**? (regra 5)

**O que cada operação pode quebrar:**
- **Inserção** (o nó entra vermelho): **regra 4** (pai vermelho) e, se for a raiz, **regra 3** — os casos 3/4/5 consertam a regra 4 **sem** mudar a altura negra (regra 5);
- **Remoção**: **regra 5** (saiu um nó preto) e, se um filho vermelho sobe no lugar, **regra 4** — os casos 1-rem…6-rem devolvem **1 preto** ao caminho (e o repintar do filho vermelho conserta as duas).

![Exemplo de árvore rubro-negra (slide 5)](img/rb-arvore-exemplo.png)
![As 5 propriedades (slide 6)](img/rb-propriedades.png)

> **Ideia (analogia com árvores-B, Wikipedia):** a rubro-negra é uma representação binária de uma árvore 2-3-4 — nós pretos "agrupam" nós vermelhos no mesmo nó da B-tree; isso explica as propriedades e a altura logarítmica.
![Analogia com árvore-B (Wikipedia)](img/rb-wiki-btree-analogia.png)

---

# 3. Rotações (left-rotate e right-rotate)

- Inserções/remoções podem violar propriedades → é preciso **mudar a estrutura** (rotações) e **cores**;
- Rotações **preservam a propriedade de árvore binária de busca** e levam tempo **O(1)**;
- Os dois tipos são **inversos** um do outro:

![Exemplo de left-rotate — antes](img/rb-left-rotate-antes.png)
![Exemplo de left-rotate — depois](img/rb-left-rotate-depois.png)

**Algoritmo (Cormen, como no slide):**

```
left-rotate(T, x):
 1: y ← right[x]
 2: right[x] ← left[y]
 3: if left[y] ≠ nil[T] then
 4:    pai[left[y]] ← x
 5: end if
 6: pai[y] ← pai[x]
 7: if pai[x] = nil[T] then
 8:    T ← y
 9: else
10:    if x = left[pai[x]] then
11:       left[pai[x]] ← y
12:    else
13:       right[pai[x]] ← y
14:    end if
15: end if
16: left[y] ← x
17: pai[x] ← y
```

> `right-rotate(T, y)` é **análogo** (troca left ↔ right).

---

# 4. Inserção

## 4.1 RB-insert

```
RB-insert(T, z):
 1: y ← nil[T]
 2: x ← T
 3: while x ≠ nil[T] do            // desce como BST comum
 4:    y ← x
 5:    if key[z] < key[x] then x ← left[x]
 6:    else x ← right[x]
 7: end while
 8: pai[z] ← y
 9: if y = nil[T] then T ← z       // árvore vazia
10: else if key[z] < key[y] then left[y] ← z
11: else right[y] ← z
12: left[z] ← nil[T]; right[z] ← nil[T]
13: cor[z] ← VERMELHO              // insere SEMPRE vermelho
14: RB-insert-fixup(T, z)          // corrige se preciso
```

- O nó novo **entra vermelho** (substitui um `nil` preto);
- Após a inserção, **antes do fixup**, apenas as propriedades **3** (se `z` é a raiz) e **4** (se o pai de `z` é vermelho) podem estar violadas.

## 4.2 RB-insert-fixup (casos 3, 4 e 5)

```
RB-insert-fixup(T, z):
1: while cor[pai[z]] = VERMELHO do
2:    if pai[z] = left[pai[pai[z]]] then      // pai é filho ESQUERDO
3:       y ← right[pai[pai[z]]]               // y = tio
4:       if cor[y] = VERMELHO then            // CASO 3 (tio vermelho)
5:          cor[pai[z]] ← PRETO
6:          cor[y] ← PRETO
7:          cor[pai[pai[z]]] ← VERMELHO
8:          z ← pai[pai[z]]                   // sobe o z (2 níveis)
9:       else
10:         if z = right[pai[z]] then         // CASO 4 (interno)
11:            z ← pai[z]
12:            left-rotate(T, z)
13:         end if
14:         cor[pai[z]] ← PRETO               // CASO 5 (externo)
15:         cor[pai[pai[z]]] ← VERMELHO
16:         right-rotate(T, pai[pai[z]])
17:      end if
18:   else
19:      {idem, trocando left ↔ right}        // casos espelhados
20:   end if
21: end while
22: cor[T] ← PRETO                             // raiz sempre preta
```

**Os casos com pai vermelho (numeração da Wikipedia):** casos **1** (`z` é a raiz → pinta de preto) e **2** (pai preto → nada) são triviais.

| Caso | Situação | Solução |
|---|---|---|
| **3** | o **tio `y` é vermelho** | pinta **pai e tio de preto**, **avô de vermelho** e **sobe `z` para o avô** (pode repetir até a raiz) |
| **4** | tio **preto** e `z` é **filho direito** (interno) | `left-rotate` no **pai** → transforma no caso 5 |
| **5** | tio **preto** e `z` é **filho esquerdo** (externo) | pinta **pai de preto** e **avô de vermelho**; `right-rotate` no **avô** → **termina** |

![Caso 3: tio vermelho](img/rb-caso1.png)
![Caso 4: tio preto, z filho direito → left-rotate](img/rb-caso2.png)
![Caso 5: tio preto, z filho esquerdo → right-rotate no avô](img/rb-caso3.png)

**Exemplo completo do material (inserir o `4`):** o caso 3 sobe o `z`, depois cai no caso 4 (rotação) e termina no caso 5 (rotação + recoloração):

![Árvore final do exemplo (slide 22)](img/rb-exemplo-final.png)

> **Invariantes do laço (slide 18):** (1) `z` é vermelho; (2) se `pai[z]` é a raiz, então é preto; (3) apenas **uma** propriedade (**3** ou 4) pode estar violada. Se o **caso 4** ocorre, o **caso 5** ocorre em seguida e o laço **termina** (o pai de `z` fica preto).

## 4.3 Os casos da Wikipedia (a versão que o professor adicionou)

> Página em inglês, versão **15/10/2019 (oldid 921353757)**. Usamos a numeração dela (1–5); a versão compacta do Cormen chama os casos 3/4/5 de 1/2/3.

| Caso (Wikipedia) | Situação | Ação | Equivale a (compacto) |
|---|---|---|---|
| **1** | `N` é a **raiz** | repinta `N` de **preto** | — |
| **2** | pai `P` **preto** | **nada** — árvore válida | — |
| **3** | `P` vermelho e **tio `U` vermelho** | `P` e `U` → **preto**; avô `G` → **vermelho**; **reexecuta em `G`** (é o único caso que repete) | compacto 1 |
| **4** | `P` vermelho e **`U` preto**, com `N` **interno** | **rotaciona `P`** (esquerda/direita) para `N` virar externo; cai no caso 5 | compacto 2 |
| **5** | `N` **externo** (após o caso 4) | **rotaciona `G`** e troca as cores de `P` e `G` → termina | compacto 3 |

> **Caso 4 → 5 (importante):** depois da rotação do caso 4, o nó que subiu passa a ser `P` e o antigo pai passa a ser `N` (é o `z = p` do CLRS). O caso 5 é aplicado nessa nova configuração. Ex.: no `i30`, depois do caso 4, `N=13`, `P=30`, `G=77`.
>
> Na inserção, `N` é o **nó recém-inserido** (o `z`); na remoção, `N` é o **substituto** (o filho que sobe na nova posição, muitas vezes o `nil`).

![Inserção — caso 3 da Wikipedia (tio vermelho)](img/rb-caso1.png)
![Inserção — caso 4 da Wikipedia (rotação no pai)](img/rb-caso2.png)
![Inserção — caso 5 da Wikipedia (rotação no avô)](img/rb-caso3.png)

> **Observações da página (traduzidas para a ordem do professor — na Wikipedia, raiz = 2 e folhas = 3):** as regras **1 e 2 valem sempre**; a **3** é corrigida quando `z` chega à raiz (caso 1) ou no fim (raiz pintada de preto); a **4** só é ameaçada ao **adicionar um nó vermelho, repintar ou rotacionar**; a **5** só é ameaçada ao **adicionar um nó preto, repintar ou rotacionar**. No código dela, o caso 3 é uma chamada **tail-recursive** (o único laço) — por isso o número de rotações é **constante**.

## 4.4 Complexidade

- A altura é **O(log n)**; `RB-insert` sem o fixup é **O(log n)**;
- O laço do fixup **só repete no caso 3** (e o `z` sobe 2 níveis por vez) → no máximo **O(log n)** iterações;
- Logo, **inserção é O(log n)**.

---

# 5. Remoção

- `RB-delete` remove **como numa BST comum** (nó com 2 filhos → copia predecessor/sucessor e remove o outro);
- No fim chama **`RB-delete-fixup`**, que muda cores e faz rotações — **mais complexo que a inserção**; a Wikipedia (versão do professor) detalha **6 casos** (**1-rem … 6-rem**), incluindo o trivial da raiz;
- Também é **O(log n)**.

## 5.0 Casos A, B e C (material do aluno/professor)

![Casos A, B e C no quadro do professor](img/rb/rb-casos-abc-quadro.jpg)

Antes dos casos 1…6, o professor separa a remoção em **três letras**:

| Caso | Situação | Solução |
|---|---|---|
| **A** | o nó removido é **vermelho** | remove; **nada** precisa ser feito |
| **B** | o nó removido é **preto** e o **filho que sobe** é **vermelho** | **repinta o filho de preto** (restaura a regra 5) |
| **C** | o nó removido e o filho são **pretos** | há **déficit de preto**; aplica-se um dos **6 casos** abaixo (C1…C6) |

> **Notação:** `N` = nó na nova posição (o “buraco”, muitas vezes `nil`); `P` = pai; `S` = irmão; `SL`/`SR` = filhos do irmão. É a notação do PDF do aluno (p. 20–23); o nó removido é o que leva **X**.
>
> **Nomes:** o PDF do aluno chama os sub-casos de **Caso 1…6**; aqui uso **C1…C6** para não confundir com a inserção 1–5. Na prova, **C5 = Caso 5**, **C6 = Caso 6** etc.

> **Na prova:** numere o caso como o professor pede — **A, B ou C**; dentro de **C**, use **C1…C6** (a Wikipedia chama de 1-rem…6-rem). As letras **A e B** são os casos “simples”; a letra **C** é o caso complexo.
>
> **Cuidado com uma confusão comum:** o **C6 isolado é uma rotação simples em `P`**, não uma dupla. A “dupla” é a **sequência C5 → C6**: primeiro rotaciona `S`, depois rotaciona `P`. O material do aluno chama o conjunto de “rotação dupla”; o C6 sozinho é simples.
>
> **No exemplo do professor (2.1/2.2):** a remoção **troca a chave** do alvo com o predecessor (ou com o filho, se houver um só) até virar **folha**, marca **X** e classifica **A/B/C**. Por isso só aparecem **A** (folha vermelha) e **C** (folha preta). O **B** é teórico (nó removido preto + filho que sobe vermelho). Dentro de C, os passos usam **C1…C6**; a Wikipedia chama de 1-rem…6-rem.

## 5.1 Remoção na Wikipedia (versão do professor: 15/10/2019, oldid 921353757)

Convenções: **nó removido** = o que sai; **filho que sobe** = o que toma o lugar; `N` = o filho na nova posição; `P` = pai; `S` = irmão ("sibling"); `SL`/`SR` = filhos do irmão.

- **nó removido vermelho** → basta substituí-lo pelo filho que sobe (preto) — nada viola;
- **nó removido preto e filho que sobe vermelho** → **repinta o filho de preto** (restaura as regras 4 e 5);
- **nó removido e filho pretos** → o caso complexo (o filho é folha): aplica-se:

| Caso (rem) | Situação | Ação |
|---|---|---|
| **1-rem** | `N` é a **nova raiz** | termina |
| **2-rem** | irmão **`S` vermelho** | troca cores de `P` e `S` e faz **rotação à esquerda em `P`** (`S` vira o "avô" de `N`) — **não termina**, vira o **4-rem/5-rem/6-rem** (o `P` fica vermelho, então o 3-rem não se aplica) |
| **3-rem** | `P`, `S` e filhos de `S` **pretos** | **repinta `S` de vermelho** — o problema **sobe** para `P` (recomeça no **caso 1** com `P`) |
| **4-rem** | `S` e filhos pretos, mas **`P` vermelho** | **troca as cores de `S` e `P`** → termina |
| **5-rem** | `S` preto, **`SL` vermelho** e `SR` preto (N filho esquerdo) | **rotação à direita em `S`** + troca cores de `S` com o novo pai (`SL`) → vira o caso 6-rem |
| **6-rem** | `S` preto, **`SR` vermelho** (N filho esquerdo) | **rotação à esquerda em `P`** + troca cores de `P`/`S` + `SR` vira preto → termina |

> (Para `N` como filho direito, tudo é **espelhado**.)

> **Numeração:** **1-rem … 6-rem** é a da Wikipedia (para não confundir com os casos 1–5 da inserção). O professor usa **letras** na remoção: **A** = nó removido vermelho; **B** = nó removido preto com filho que sobe vermelho; **C** = nó removido e filho pretos (aí entram os casos 1…6). No quadro, os sub-casos aparecem como **C1…C6**, sem o sufixo “-rem”. O material do aluno confirma as três letras.

> **Caso 1-rem:** é o caso trivial — `N` é a nova raiz e o ajuste termina. A figura abaixo é só para deixar isso explícito; não há irmão nem rotação.

![Remoção — caso 1 (Wikipedia): N é a nova raiz](img/rb-wiki-delete-caso1.svg)
![Remoção — caso 2 (Wikipedia)](img/rb-wiki-delete-caso2.png)
![Remoção — caso 3 (Wikipedia)](img/rb-wiki-delete-caso3.png)
![Remoção — caso 4 (Wikipedia)](img/rb-wiki-delete-caso4.png)
![Remoção — caso 5 (Wikipedia)](img/rb-wiki-delete-caso5.png)
![Remoção — caso 6 (Wikipedia)](img/rb-wiki-delete-caso6.png)

> **Traços prontos para a prova:** `passo-a-passo/3-Árvores/2.1-arvore-rubro-negra.md` — exercício completo no **estilo do quadro**: troca do alvo até folha, **X** no removido, **A/B/C** e, dentro de C, **C1…C6**; 52 figuras com etiquetas `N/P/G/U` (inserção) e `N/P/S/SL/SR` (remoção). O `2.2` divide a mesma sequência em **3 blocos**. O `2-` tem a teoria (R1–R5 em texto) e o **exemplo gráfico do professor** (35 figuras) no mesmo estilo. O [`2.3`](passo-a-passo/3-Árvores/2.3-arvore-rubro-negra.md) traz esse exemplo do professor como passo a passo standalone, com as explicações “Por quê?”. O [`2.4`](passo-a-passo/3-Árvores/2.4-padroes-rubro-negra.md) mostra os **padrões antes/depois** de todos os casos, sem sequência.
>
> **Treino em 3 blocos:** [`passo-a-passo/3-Árvores/2.2-arvore-rubro-negra.md`](passo-a-passo/3-Árvores/2.2-arvore-rubro-negra.md) — a mesma sequência dividida em 3 exercícios, com gabarito.

> **Exemplo de rubro-negra (Wikipedia):**
![Exemplo de árvore rubro-negra (Wikipedia)](img/rb-wiki-exemplo.png)

---

# 6. Resumo rápido (inserção)

1. Insere como BST, **vermelho**;
2. Se `z` é a **raiz** → **caso 1**: pinta de preto;
3. Se o **pai é preto** → **caso 2**: nada a fazer;
4. **Enquanto pai de `z` for vermelho:**
   - **tio vermelho** → caso 3: recolore (pai e tio pretos, avô vermelho) e sobe `z`;
   - **tio preto + `z` interno** → caso 4: rotação no pai (vira caso 5);
   - **tio preto + `z` externo** → caso 5: recolore e rotaciona o avô (fim);
5. **Raiz sempre preta** no final.

## Exercício para fixar

**Ideia:** insira em sequência `7, 3, 18, 10, 22, 8, 11` em uma árvore rubro-negra e trace **passo a passo**: para cada inserção, diga o **caso** (1–5, ou espelhado), as **recolorações** e as **rotações** (left/right-rotate), mostrando a árvore e as cores ao fim de cada correção. Depois (opcional) implemente no diretório abaixo e imprima a árvore com cores a cada passo.

**Onde escrever o código:** `resumos/codigo/exercicio-23-arvore-rubro-negra/`
