# Árvore AVL (Balanceada)

> **Fonte:** `Arvore AVL.pdf` — "Árvores AVL (Balanceadas)" (Profª Drª Roseli A. Francelin Romero, SCE 182; fonte: Profa. Patrícia Marchetti; revisão: Gedson Faria). 24 slides.
> **Escopo:** Módulo 3 — Árvores (item **3.2 Árvore AVL** do plano de ensino).

---

# 1. Definição

- A **altura** de uma árvore binária é o **nível máximo de suas folhas** (profundidade);
- Uma **árvore binária balanceada (AVL)** é uma árvore binária na qual as **alturas das duas subárvores de todo nó nunca diferem em mais de 1**;
- O **balanceamento (fator) de um nó** é definido como a altura de uma subárvore menos a da outra. **Atenção — o material usa duas escritas:**
  - **Pág. 2:** balanceamento = altura da subárvore **esquerda menos a direita** (He − Hd);
  - **Pág. 14 e exemplos (16, 19):** **FB = Hd − He** (altura direita menos esquerda), com a regra: **FB negativo → rotações à direita; FB positivo → à esquerda**.
  - **Neste resumo seguimos os exemplos: `FB = Hd − He`.** (Equivale trocar o sinal da outra convenção — os slides de busca do ICC2 usam He − Hd.)

- Cada nó em uma AVL tem balanceamento **1, −1 ou 0**; se algum nó tiver valor fora disso, a árvore **não é AVL**.

![Exemplo de árvore balanceada (slide 4)](img/avl-exemplo-balanceada.png)

## Por que balancear?

- Se a probabilidade de pesquisar um dado for a mesma para todos, uma árvore **balanceada** determina a **busca mais eficiente**;
- Mas os algoritmos de **inserção e remoção** de BST comuns **não garantem** que a árvore permaneça balanceada;
- **Quando o desbalanceamento ocorre** (slide 7): quando o nó inserido é um **descendente esquerdo de um nó que já estava pesado à esquerda**, ou **descendente direito de um nó pesado à direita** — em qualquer convenção, a inserção "empurra" a altura do lado já maior, estourando o |FB| > 1 no ancestral.

---

# 2. Rotações

Para manter a árvore balanceada, faz-se uma **transformação** (rotação) tal que:
1. O **percurso em ordem da árvore transformada seja o mesmo** da original (continua sendo uma árvore de busca binária);
2. A **árvore transformada fique balanceada**.

- A rotação pode ser feita **à esquerda ou à direita**, dependendo do desbalanceamento;
- Dependendo do caso, **uma só rotação não basta** (rotação dupla).

## 2.1 Rotação DIREITA (exemplo do material)

![Rotação direita: antes](img/avl-rotacao-direita-antes.png)
![Rotação direita: depois](img/avl-rotacao-direita-depois.png)

> O percurso em ordem se mantém (`RHDIBEANJ OFKCLGPMQ` nas duas figuras) — só a estrutura muda.

## 2.2 Rotação ESQUERDA (exemplo do material)

![Rotação esquerda](img/avl-rotacao-esquerda.png)

## 2.3 Algoritmos (do material, em C)

```c
void rot_dir(NODEPTR p){      /* rotação à direita */
    NODEPTR q, temp;
    q = p->esq;
    temp = q->dir;
    q->dir = p;
    p->esq = temp;
    p = q;
}

void rot_esq(NODEPTR p){      /* rotação à esquerda */
    NODEPTR q, temp;
    q = p->dir;
    temp = q->esq;
    q->esq = p;
    p->dir = temp;
    p = q;
}
```

Rotação **dupla** (caso 2) — duas rotações simples em sequência:

```c
void rot_esq_dir(NODEPTR p){  /* caso 2 (esquerda-depois-direita) */
    rot_esq(p->esq);
    rot_dir(p);
}

void rot_dir_esq(NODEPTR p){  /* caso 2 (direita-depois-esquerda) */
    rot_dir(p->dir);
    rot_esq(p);
}
```

![Código rot_dir (slide 21)](img/avl-rot-dir-codigo.png)
![Código rot_esq (slide 22)](img/avl-rot-esq-codigo.png)

---

# 3. Os dois casos de desbalanceamento (slides 15 e 18)

> Regra do material (pág. 14): **FB negativo → rotação à direita; FB positivo → rotação à esquerda.**

## Caso 1 — Rotação SIMPLES

**Quando:** o nó (raiz do desbalanceamento) tem **FB = ±2** e o **filho na direção da inserção** tem **FB = ±1 com o mesmo sinal**.

**Solução:** **uma rotação simples** (na direção oposta ao peso).

**Exemplo do material (inserindo `12`):** árvore com raiz `8` (FB = 2) e filho `10` (FB = 1) — mesmo sinal → **rotação à esquerda no nó 8 (raiz)**.

![Caso 1: antes (FB(raiz)=2, FB(10)=1)](img/avl-caso1-antes.png)
![Caso 1: depois da rotação à esquerda](img/avl-caso1-depois.png)

## Caso 2 — Rotação DUPLA

**Quando:** o nó tem **FB = ±2** e o filho na direção da inserção tem **FB = ±1 com sinal trocado**.

**Solução:** **rotação dupla** — primeiro rotaciona-se **o filho** na direção apropriada; depois rotaciona-se **o nó desbalanceado** na direção oposta.

**Exemplo do material (inserindo `5`):** raiz `8` com **FB = −2** e filho `4` com **FB = +1** (sinais trocados) → **rotação do nó 4 à esquerda** e depois **rotação do nó 8 à direita**.

![Caso 2: antes (FB(raiz) = -2, FB(4) = 1)](img/avl-caso2-antes.png)
![Caso 2: depois da rotação dupla](img/avl-caso2-depois.png)

### Exemplo da aula (professor): rotação simples que NÃO resolve

> Notação usada na aula: cada nó anotado com as **alturas das subárvores** `(He|Hd)` **e o fator de balanceamento** (`FB = Hd − He`).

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

Se fizer só a **rotação simples à esquerda no 52**, a árvore **continua desbalanceada** — o peso apenas "muda de lado" (era **+2 no 52**, passa a ser **−2 no 85**). Na aula, o professor mostrou essa tentativa errada e **apagou** — aqui deixamos registrada (a forma certa, que ele fez em seguida, vem logo abaixo):

```
                        85(3|1) FB=-2       <- não resolveu (o peso mudou de lado)
                      /            \
        52(1|2) FB=+1               120(0|0) FB=0
        /          \
 18(0|0) FB=0     61(0|1) FB=+1
                       \
                        74(0|0) FB=0
```

Por isso, com **sinais trocados**, o professor diz que tem que **"tratar o meio"**: o nó do meio (**61**) **sobe** — *encurta* o ramo interno e *joga o peso para fora* — e depois rotaciona. É a **rotação dupla**:

```
PASSO 1: rotação à DIREITA no 85 (o meio, 61, sobe):

                        52(1|3) FB=+2
                      /            \
        18(0|0) FB=0               61(0|2) FB=+2
                                       \
                                       85(1|1) FB=0
                                      /            \
                             74(0|0) FB=0        120(0|0) FB=0

PASSO 2: rotação à ESQUERDA no 52 (61 vira a raiz):

                        61(2|2) FB=0       <- BALANCEADA!
                      /            \
        52(1|0) FB=-1               85(1|1) FB=0
        /                          /            \
 18(0|0) FB=0             74(0|0) FB=0        120(0|0) FB=0
```

> **Lição:** com sinais trocados, a rotação **simples não resolve** (o desbalanceamento "viaja" de um nó para o outro). A saída é a **rotação dupla** — o "tratar o meio".

---

# 4. Resumo do procedimento

1. Inserir como em uma BST comum;
2. Subindo do nó inserido até a raiz, calcular o **FB** de cada nó;
3. O primeiro nó com **|FB| > 1** é o **desbalanceado**;
4. Olhar o **FB do filho na direção da inserção**:
   - **mesmo sinal** → rotação **simples** (caso 1);
   - **sinais trocados** → rotação **dupla** (caso 2);
5. A árvore resultante mantém o percurso em ordem e volta a ser AVL.

**Atalho pelo desenho:** descendo pelo **lado pesado**, se o caminho for **reto** (**dir-dir** ou **esq-esq**) → **simples**; se for **zigue-zague** (**dir-esq** ou **esq-dir**) → **dupla**.

**Por que o sinal decide?** Com o filho pesado para o **mesmo lado** do nó, os três nós ficam "**em linha**" — uma única rotação sobe o filho e acomoda tudo. Com o filho pesado para o **lado oposto** (zigue-zague), a rotação simples apenas **transfere o peso** (no exemplo da aula: era **+2 no 52** e passou para **−2 no 85**) — por isso a **dupla** é obrigatória ("tratar o meio").

## Exercício para fixar

**Ideia:** insira em sequência `30, 20, 40, 10, 25, 5` em uma AVL e trace: a cada inserção, calcule o **FB de cada nó** (He e Hd), identifique o primeiro nó com |FB| > 1 e diga **qual caso** (1 ou 2) e **qual rotação** resolve. Depois (opcional) implemente no diretório abaixo e imprima a árvore + FBs a cada passo.

**Onde escrever o código:** `resumos/codigo/exercicio-22-arvore-avl/`

> **Mais exercícios:** o arquivo [`passo-a-passo/3-Árvores/1.1-arvore-avl.md`](passo-a-passo/3-Árvores/1.1-arvore-avl.md) tem 3 sequências (inserções, remoções e misto) com gabarito completo em SVGs.
