# Árvore Rubro-Negra (Vermelho e Preto)

> **Fonte:** `2-Árvore Vermelho e Preto.zip` — slides **"Árvore Rubro-Negra"** (Siang Wun Song, IME/USP, MAC 5710 — Estruturas de Dados, 2008; "parcialmente baseados no capítulo 13" do Cormen et al.) + página **"Red–black tree" da Wikipedia** (salva junto no material: imagens e casos de inserção/remoção).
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

**As 5 propriedades da árvore rubro-negra:**
1. Todo nó ou é **vermelho** ou é **preto**;
2. A **raiz é preta**;
3. Toda **folha (`nil`) é preta**;
4. Se um nó é **vermelho**, então **ambos os filhos são pretos**;
5. Para todo nó, **todos os caminhos** do nó até as folhas descendentes contêm o **mesmo número de nós pretos**.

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
- Após a inserção, **antes do fixup**, apenas as propriedades **2** (se `z` é a raiz) e **4** (se o pai de `z` é vermelho) podem estar violadas.

## 4.2 RB-insert-fixup e os 3 casos

```
RB-insert-fixup(T, z):
1: while cor[pai[z]] = VERMELHO do
2:    if pai[z] = left[pai[pai[z]]] then      // pai é filho ESQUERDO
3:       y ← right[pai[pai[z]]]               // y = tio
4:       if cor[y] = VERMELHO then            // CASO 1
5:          cor[pai[z]] ← PRETO
6:          cor[y] ← PRETO
7:          cor[pai[pai[z]]] ← VERMELHO
8:          z ← pai[pai[z]]                   // sobe o z (2 níveis)
9:       else
10:         if z = right[pai[z]] then         // CASO 2
11:            z ← pai[z]
12:            left-rotate(T, z)
13:         end if
14:         cor[pai[z]] ← PRETO               // CASO 3
15:         cor[pai[pai[z]]] ← VERMELHO
16:         right-rotate(T, pai[pai[z]])
17:      end if
18:   else
19:      {idem, trocando left ↔ right}        // casos espelhados
20:   end if
21: end while
22: cor[T] ← PRETO                             // raiz sempre preta
```

**Os três casos (quando `z` e o pai são vermelhos):**

| Caso | Situação | Solução |
|---|---|---|
| **1** | o **tio `y` é vermelho** | pinta **pai e tio de preto**, **avô de vermelho** e **sobe `z` para o avô** (pode repetir até a raiz) |
| **2** | tio **preto** e `z` é **filho direito** (interno) | `left-rotate` no **pai** → transforma no caso 3 |
| **3** | tio **preto** e `z` é **filho esquerdo** (externo) | pinta **pai de preto** e **avô de vermelho**; `right-rotate` no **avô** → **termina** |

![Caso 1: tio vermelho](img/rb-caso1.png)
![Caso 2: tio preto, z filho direito → left-rotate](img/rb-caso2.png)
![Caso 3: tio preto, z filho esquerdo → right-rotate no avô](img/rb-caso3.png)

**Exemplo completo do material (inserir o `4`):** o caso 1 sobe o `z`, depois cai no caso 2 (rotação) e termina no caso 3 (rotação + recoloração):

![Árvore final do exemplo (slide 22)](img/rb-exemplo-final.png)

> **Invariantes do laço (slide 18):** (1) `z` é vermelho; (2) se `pai[z]` é a raiz, então é preto; (3) apenas **uma** propriedade (2 ou 4) pode estar violada. Se o **caso 2** ocorre, o **caso 3** ocorre em seguida e o laço **termina** (o pai de `z` fica preto).

## 4.3 Complexidade

- A altura é **O(log n)**; `RB-insert` sem o fixup é **O(log n)**;
- O laço do fixup **só repete no caso 1** (e o `z` sobe 2 níveis por vez) → no máximo **O(log n)** iterações;
- Logo, **inserção é O(log n)**.

---

# 5. Remoção

- `RB-delete` remove **como numa BST comum** (nó com 2 filhos → copia predecessor/sucessor e remove o outro);
- No fim chama **`RB-delete-fixup`**, que muda cores e faz rotações — **mais complexo que a inserção: são 4 casos**;
- Também é **O(log n)**. (O professor **omite os detalhes** — "consultar o Cormen".)

**Resumo da remoção (pela Wikipedia, que veio junto no material):**

- Se o nó removido `M` é **vermelho** → basta substituí-lo pelo filho (que é preto);
- Se `M` é **preto** e o filho `C` é **vermelho** → repinta `C` de **preto** (mantém a propriedade 5);
- Se `M` e `C` são **ambos pretos** → é o **caso complexo**: relabela `C` (na nova posição) como `N`; o irmão como `S`; o pai como `P`. Aplica-se um dos casos (2 a 6 nas figuras da Wikipedia) com recolorações e rotações até restabelecer as propriedades:

![Remoção — caso 2 (Wikipedia)](img/rb-wiki-delete-caso2.png)
![Remoção — caso 3 (Wikipedia)](img/rb-wiki-delete-caso3.png)
![Remoção — caso 4 (Wikipedia)](img/rb-wiki-delete-caso4.png)
![Remoção — caso 5 (Wikipedia)](img/rb-wiki-delete-caso5.png)
![Remoção — caso 6 (Wikipedia)](img/rb-wiki-delete-caso6.png)

> **Exemplo de rubro-negra (Wikipedia):**
![Exemplo de árvore rubro-negra (Wikipedia)](img/rb-wiki-exemplo.png)

---

# 6. Resumo rápido (inserção)

1. Insere como BST, **vermelho**;
2. **Enquanto pai de `z` for vermelho:**
   - **tio vermelho** → caso 1: recolore (pai e tio pretos, avô vermelho) e sobe `z`;
   - **tio preto + `z` interno** → caso 2: rotação no pai (vira caso 3);
   - **tio preto + `z` externo** → caso 3: recolore e rotaciona o avô (fim);
3. **Raiz sempre preta** no final.

## Exercício para fixar

**Ideia:** insira em sequência `7, 3, 18, 10, 22, 8, 11` em uma árvore rubro-negra e trace **passo a passo**: para cada inserção, diga o **caso** (1, 2 ou 3, ou espelhado), as **recolorações** e as **rotações** (left/right-rotate), mostrando a árvore e as cores ao fim de cada correção. Depois (opcional) implemente no diretório abaixo e imprima a árvore com cores a cada passo.

**Onde escrever o código:** `resumos/codigo/exercicio-23-arvore-rubro-negra/`
