# Heap Sort

> **Fonte:** `Heap Sort.zip` — artigo "Heap Sort" (baseado em CLR/Cormen) + animações.
> **Escopo:** Heap Sort (Módulo 2 — Algoritmos de Ordenação, item 2.6 do plano de ensino; conecta com o Módulo 3 — Heaps).
> **Dica de prova:** para o Heap Sort, mostre a **árvore binária a cada passo** (ou o vetor + a árvore) durante o **Build-Heap** e depois cada **troca raiz↔último + Heapify** — o traço completo está abaixo.

---

# 1. O que é um heap (max-heap)

- A **estrutura de dados heap binário** é um **vetor que pode ser visto como uma árvore binária completa**;
- Cada nó da árvore corresponde a um elemento do vetor;
- O vetor é **completamente preenchido em todos os níveis, exceto possivelmente o último** (preenchido da esquerda para a direita);
- Representamos heaps em **ordem de nível** (level order), da esquerda para a direita.

Exemplo: o vetor `[25, 13, 17, 5, 8, 3]` corresponde a:

```
            25              (índice 1)
          /    \
        13      17         (índices 2 e 3)
       /  \    /
      5    8  3            (índices 4, 5, 6)
```

## 1.1 Índices dos pais e filhos

Para o nó no índice `i` (raiz em `A[1]`):

```
PARENT(i)  return floor(i/2)
LEFT(i)    return 2i
RIGHT(i)   return 2i + 1
```

**Exemplo do material:** no heap `[20, 14, 17, 8, 6, 9, 4, 1]`:
- Índice do 20 é 1 → filho esquerdo: `1*2 = 2` → 14; filho direito do 14: `2*2+1 = 5` → 6;
- Índice do 4 é 7 → pai: `floor(7/2) = 3` → 17; pai do 17: `floor(3/2) = 1` → 20.

![Exemplo de heap (árvore e vetor)](img/heapsort-exemplo.gif)

## 1.2 Propriedade do heap

- Em um heap, para **todo nó `i`** (exceto a raiz), o valor do nó é **maior ou igual** ao valor do seu pai:

```
A[PARENT(i)] >= A[i]
```

- Assim, **o maior elemento do heap está na raiz** (max-heap);
- **Altura de um heap** com `n` elementos: **lg n** (o número de níveis é logarítmico).

> **Atenção:** só ter a propriedade do heap **não basta** — a árvore também precisa ser **completa** (todos os níveis cheios, exceto o último, preenchido da esquerda para a direita). Um vetor pode ter a propriedade sem ser árvore completa → **não é um heap**.

## 1.3 Inserção de elemento no heap

- Para inserir uma chave (ex.: **15**), primeiro coloca-se o nó **na próxima posição livre** (para manter a árvore completa);
- Depois, compara-se o novo nó com seu **pai**: se for maior, **troca** (o nó "sobe");
- Repete-se até o nó ser menor/igual ao pai (ou virar raiz).

**Exemplo do material:** inserir 15 → 15 sobe trocando com o pai (14 < 15 → troca; depois 15 <= 20 → para).

## 1.4 As quatro operações básicas

| Procedimento | Tempo |
|---|---|
| **Heapify** | **O(lg n)** |
| **Build-Heap** | **tempo linear O(n)** |
| **Heap Sort** | **O(n lg n)** |
| **Extract-Max** | **O(lg n)** |

---

# 2. Heapify (manter a propriedade do heap)

- `Heapify` recebe um vetor `A` e um índice `i`;
- **Premissa:** as subárvores dos filhos de `A[i]` **já são heaps**, mas o próprio `A[i]` pode violar a propriedade;
- O procedimento faz o valor de `A[i]` **"afundar" (float down)** até que a subárvore com raiz em `i` vire um heap.

**Esboço:** escolhe a **maior chave entre os filhos** e compara com o pai:
- Se o pai é maior, **para**;
- Senão, **troca** o pai com o maior filho;
- A troca pode **destruir o heap da subárvore do filho** — nesse caso, `Heapify` **chama a si mesmo** com o filho como nova raiz.

## 2.1 Pseudocódigo (do material)

```
Heapify(A, i)
    l <- left[i]
    r <- right[i]
    if l <= heap-size[A] and A[l] > A[i]
        then largest <- l
        else largest <- i
    if r <= heap-size[A] and A[r] > A[largest]      (*)
        then largest <- r
    if largest != i
        then exchange A[i] <-> A[largest]
             Heapify(A, largest)
```

> (*) No material original consta `A[i] > A[largest]` nessa linha — é um **erro de digitação**: o correto é comparar o **filho direito** `A[r]` com o maior atual (`A[largest]`), como acima.

## 2.2 Exemplo de Heapify (do material)

Árvore completa em que as **subárvores de 6 já são heaps**, mas a raiz (6) viola a propriedade:

```
Passo 1: olha a raiz (6) e seus dois filhos;
Passo 2: determina qual dos três é o maior -> 8 é maior que 6 -> TROCA 6 e 8 e continua descendo;
Passo 3: agora 7 é maior que 6 -> TROCA 6 e 7;
Passo 4: chegou ao fundo da árvore -> termina.
```

## 2.3 Análise

- No pior caso, o valor colocado na raiz é menor que todos os descendentes → `Heapify` desce **até a folha**, fazendo `h` chamadas (h = altura do heap) → tempo **Θ(h) = Θ(lg n)**;
- Como esse caso existe, o pior caso é **Ω(lg n)** → **O(lg n)**.

---

# 3. Build-Heap (construir um heap)

- Usa-se `Heapify` **de baixo para cima** para converter `A[1..n]` em heap;
- Os elementos `A[floor(n/2)+1 .. n]` são **folhas** (não precisam de Heapify);
- `BUILD_HEAP` percorre os nós restantes (de `floor(n/2)` até 1) executando `Heapify` em cada um;
- A ordem **bottom-up** garante que as subárvores dos filhos **já são heaps** quando o pai é processado.

```
BUILD_HEAP(A)
    heap-size[A] <- length[A]
    for i <- floor(length[A]/2) down to 1 do
        Heapify(A, i)
```

> Constrói um heap a partir de um vetor desordenado em tempo **linear O(n)**.

---

# 4. Heap Sort

- O Heap Sort combina o melhor do **merge sort** (pior caso **O(n log n)**) com o melhor do **insertion sort** (**in-place**);
- O algoritmo:
  1. Usa `BUILD_HEAP` para construir um heap máximo no vetor `A[1..n]`;
  2. Como o **maior elemento está na raiz `A[1]`**, troca-o com `A[n]` (última posição) → o maior vai para sua posição **final**;
  3. **Descarta** o nó `n` do heap (heap-size--); o novo elemento da raiz pode violar a propriedade → basta `Heapify(A, 1)`;
  4. Repete com `i = n-1, n-2, ..., 2`.

```
HEAPSORT(A)
    BUILD_HEAP(A)
    for i <- length(A) down to 2 do
        exchange A[1] <-> A[i]
        heap-size[A] <- heap-size[A] - 1
        Heapify(A, 1)
```

**Análise:** `BUILD_HEAP` custa **O(n)**; cada uma das `n-1` chamadas de `Heapify` custa **O(lg n)** → **O(n lg n)**.

![Animação do Heap Sort](img/heapsort-animacao.gif)

## 4.1 Passo a passo completo (exemplo)

Vetor de entrada (N = 5): `[4, 10, 3, 5, 1]` (índices de 1 a 5)

```
============ BUILD-HEAP ============
Árvore inicial:
              4 (1)
            /   \
         10 (2)   3 (3)
        /    \
      5 (4)  1 (5)

i = floor(5/2) = 2:
  Heapify(2): filhos 5 (índice 4) e 1 (índice 5)
  10 é maior que 5 e 1 -> nada a fazer

i = 1:
  Heapify(1): filhos 10 (2) e 3 (3)
  maior filho = 10 > 4 -> TROCA A[1] e A[2] -> [10, 4, 3, 5, 1]
  continua em 2: Heapify(2): filhos 5 (4) e 1 (5)
  maior filho = 5 > 4 -> TROCA A[2] e A[4] -> [10, 5, 3, 4, 1]
  continua em 4: sem filhos -> termina

HEAP: [10, 5, 3, 4, 1]  (10 >= 5,3; 5 >= 4,1 ✓)

============ ORDENAÇÃO ============
i = 5: troca A[1] <-> A[5] -> [1, 5, 3, 4, 10]; heap-size = 4
       Heapify(1): filhos 5 (2) e 3 (3); maior = 5 > 1 -> TROCA -> [5, 1, 3, 4, 10]
       continua em 2: filho 4 (4); 4 > 1 -> TROCA -> [5, 4, 3, 1, 10]
       continua em 4: sem filhos -> termina
       -> 10 está na posição final

i = 4: troca A[1] <-> A[4] -> [1, 4, 3, 5, 10]; heap-size = 3
       Heapify(1): filhos 4 (2) e 3 (3); maior = 4 > 1 -> TROCA -> [4, 1, 3, 5, 10]
       continua em 2: sem filhos (heap-size=3) -> termina
       -> 5 está na posição final

i = 3: troca A[1] <-> A[3] -> [3, 1, 4, 5, 10]; heap-size = 2
       Heapify(1): filho 1 (2); 1 > 3? não -> termina
       -> 4 está na posição final

i = 2: troca A[1] <-> A[2] -> [1, 3, 4, 5, 10]; heap-size = 1
       Heapify(1): sem filhos -> termina

FIM: [1, 3, 4, 5, 10] (ordenado)
```

> **Como traçar na prova:** desenhe a árvore (ou anote o vetor com os índices), faça o Build-Heap (de `floor(n/2)` até 1) e depois, para cada `i`, mostre: troca raiz↔`A[i]`, redução do heap-size e a descida do Heapify.

---

# 5. Implementação (do material, em C)

> Versão com índices **0-based** (o material usa `siftDown` no lugar de `Heapify`).

```c
void heapSort(int numbers[], int array_size) {
    int i, temp;
    for (i = (array_size / 2)-1; i >= 0; i--)
        siftDown(numbers, i, array_size);
    for (i = array_size-1; i >= 1; i--) {
        temp = numbers[0];
        numbers[0] = numbers[i];
        numbers[i] = temp;
        siftDown(numbers, 0, i-1);
    }
}

void siftDown(int numbers[], int root, int bottom) {
    int done, maxChild, temp;
    done = 0;
    while ((root*2 <= bottom) && (!done)) {
        if (root*2 == bottom)
            maxChild = root * 2;
        else if (numbers[root * 2] > numbers[root * 2 + 1])
            maxChild = root * 2;
        else
            maxChild = root * 2 + 1;
        if (numbers[root] < numbers[maxChild]) {
            temp = numbers[root];
            numbers[root] = numbers[maxChild];
            numbers[maxChild] = temp;
            root = maxChild;
        }
        else
            done = 1;
    }
}
```

---

# 6. Complexidade e características

| Aspecto | Valor |
|---|---|
| Pior caso | **O(n log n)** (garantido) |
| Melhor caso | O(n log n) |
| Build-Heap | **O(n)** (linear) |
| Heapify | **O(log n)** |
| Espaço extra | **O(1)** — **in-place** |
| Estabilidade | **Instável** |

> Ponto-chave: como o heap é uma **árvore completa** (altura lg n), todas as descidas do Heapify custam no máximo lg n — por isso o pior caso é O(n log n), **sem precisar de vetor auxiliar**.

## Exercício para fixar

**Ideia:** Trace à mão o Heap Sort no vetor `[6, 2, 8, 1, 4]`: mostre o **Build-Heap** (Heapify de `floor(n/2)` até 1, com a árvore desenhada) e depois cada passo da ordenação (troca raiz↔último, redução do heap-size e descida do Heapify). Depois (opcional) implemente no diretório abaixo e imprima o vetor após cada Heapify.

**Onde escrever o código:** `resumos/codigo/exercicio-16-heap-sort/`
