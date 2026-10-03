# Algoritmos de Ordenação 1 — Selection Sort, Insertion Sort e Bubble Sort

> **Fonte:** Slides "Algoritmos de Ordenação" (Prof. Maurício Serrano, EDA2/UnB, 2025) — `Algoritmos de Ordenação 1.odp`.
> **Escopo:** Selection Sort, Insertion Sort e Bubble Sort (Módulo 2 — Algoritmos de Ordenação, itens 2.1–2.3 do plano de ensino).
> **Dica de prova:** o professor cobra o **processo passo a passo** (como "debugar" o algoritmo à mão): mostrar o vetor a cada comparação/troca. Os traços completos estão em cada seção.

---

## Agenda da aula

- **Aula anterior:** implementação de algoritmos de busca.
- **Aula de hoje:** Selection Sort, Insertion Sort e Bubble Sort.
- **Próxima aula:** mais algoritmos de ordenação.

---

# 1. Selection Sort

## 1.1 Ideia do algoritmo

- Baseia-se em **passar sempre o menor valor do vetor para a primeira posição**;
- Depois, o de **segundo menor valor para a segunda posição**, e
- Assim sucessivamente com os **(n-2) elementos restantes**.

Ou seja: a cada iteração `i`, procura-se o menor elemento da parte ainda não ordenada (`i` até `n-1`) e troca-se com a posição `i`.

![Ilustração do Selection Sort](img/selection-sort-ilustracao.jpg)

## 1.2 Código em Java (transcrito do slide)

```java
public static void selectionSort(int[] v) {
    int index_min;
    int aux;
    for (int i = 0; i < v.length; i++) {
        index_min = i;
        for (int j = i + 1; j < v.length; j++) {
            if (v[j] < v[index_min]) {
                index_min = j;
            }
        }
        if (index_min != i) {
            aux = v[index_min];
            v[index_min] = v[i];
            v[i] = aux;
        }
    }
}
```

![Código Java do Selection Sort (slide)](img/selection-sort-codigo-java.png)

## 1.3 Execução do algoritmo

![Animação da execução do Selection Sort](img/selection-sort-execucao.gif)

## 1.4 Passo a passo completo (exemplo)

Vetor de entrada (N = 5): `[5, 4, 1, 3, 2]`

```
ESTADO INICIAL: [5, 4, 1, 3, 2]

--- i = 0 (procura o menor de V[0..4]) ---
index_min = 0 (5)
j=1: V[1]=4 < V[0]=5 ? SIM -> index_min = 1 (4)
j=2: V[2]=1 < V[1]=4 ? SIM -> index_min = 2 (1)
j=3: V[3]=3 < V[2]=1 ? não
j=4: V[4]=2 < V[2]=1 ? não
index_min (2) != i (0) -> TROCA V[0] e V[2]
VETOR: [1, 4, 5, 3, 2]

--- i = 1 (procura o menor de V[1..4]) ---
index_min = 1 (4)
j=2: V[2]=5 < V[1]=4 ? não
j=3: V[3]=3 < V[1]=4 ? SIM -> index_min = 3 (3)
j=4: V[4]=2 < V[3]=3 ? SIM -> index_min = 4 (2)
index_min (4) != i (1) -> TROCA V[1] e V[4]
VETOR: [1, 2, 5, 3, 4]

--- i = 2 (procura o menor de V[2..4]) ---
index_min = 2 (5)
j=3: V[3]=3 < V[2]=5 ? SIM -> index_min = 3 (3)
j=4: V[4]=4 < V[3]=3 ? não
index_min (3) != i (2) -> TROCA V[2] e V[3]
VETOR: [1, 2, 3, 5, 4]

--- i = 3 (procura o menor de V[3..4]) ---
index_min = 3 (5)
j=4: V[4]=4 < V[3]=5 ? SIM -> index_min = 4 (4)
index_min (4) != i (3) -> TROCA V[3] e V[4]
VETOR: [1, 2, 3, 4, 5]

--- i = 4 ---
index_min = 4; laço interno não roda (j = 5 > 4); nada a fazer.
FIM: [1, 2, 3, 4, 5] (ordenado)
```

## 1.5 Complexidade e características

| Aspecto | Valor |
|---|---|
| Comparações | Sempre **(n-1) + (n-2) + ... + 1 = n(n-1)/2** → **O(n²)**, em qualquer caso |
| Trocas | No máximo **n-1** (uma por iteração) |
| Melhor/pior caso | Iguais: **O(n²)** (não importa se já está ordenado) |
| Estabilidade | **Instável** (a troca a longa distância pode inverter a ordem relativa de elementos iguais) |
| Memória extra | **O(1)** (in-place) |

> **Dica de prova:** no Selection Sort, o laço interno **sempre percorre toda a parte não ordenada** (mesmo que o vetor já esteja ordenado). O que muda entre os casos é só o número de **trocas**.

## Exercício para fixar

**Ideia:** Trace à mão o Selection Sort no vetor `[8, 3, 9, 1, 6]`, mostrando para **cada iteração**: o valor de `index_min` após cada comparação `j`, e o vetor após cada troca. Depois (opcional) implemente no diretório abaixo e instrumente o código para imprimir cada comparação e troca — o programa deve produzir um traço igual ao seu.

**Onde escrever o código:** `resumos/codigo/exercicio-9-selection-sort/`

---

# 2. Insertion Sort

## 2.1 Ideia do algoritmo

- Algoritmo **simples e natural**;
- Muito usado por quem joga **tranca, buraco, etc.** (ordenação de cartas na mão);
- Funciona como: percorre o vetor da esquerda para a direita; a cada passo, **insere** o elemento atual na posição correta **entre os já ordenados** (à sua esquerda), **empurrando** os maiores para a direita.

![Ilustração do Insertion Sort](img/insertion-sort-ilustracao.jpg)

## 2.2 Código em C (transcrito do slide)

```c
void insertionSort(int V[], int tam) {
    int i, j, aux;
    for (i = 1; i < tam; i++) {
        j = i;
        while ((j != 0) && (V[j] < V[j - 1])) {
            aux = V[j];
            V[j] = V[j - 1];
            V[j - 1] = aux;
            j--;
        }
    }
}
```

![Código C do Insertion Sort (slide)](img/insertion-sort-codigo-c.png)

> Observação: esse código **troca** o elemento com o anterior repetidamente (troca por troca), o que é equivalente ao "shift + inserção" clássico.

## 2.3 Execução do algoritmo

![Animação da execução do Insertion Sort](img/insertion-sort-execucao.gif)

## 2.4 Passo a passo completo (exemplo)

Vetor de entrada (N = 5): `[5, 4, 1, 3, 2]`

```
ESTADO INICIAL: [5, 4, 1, 3, 2]
(considera-se que a "parte ordenada" começa com o primeiro elemento: [5])

--- i = 1 (insere o 4) ---
j=1: V[1]=4 < V[0]=5 ? SIM -> troca -> [4, 5, 1, 3, 2]; j=0 -> para
Parte ordenada: [4, 5]

--- i = 2 (insere o 1) ---
j=2: V[2]=1 < V[1]=5 ? SIM -> troca -> [4, 1, 5, 3, 2]; j=1
j=1: V[1]=1 < V[0]=4 ? SIM -> troca -> [1, 4, 5, 3, 2]; j=0 -> para
Parte ordenada: [1, 4, 5]

--- i = 3 (insere o 3) ---
j=3: V[3]=3 < V[2]=5 ? SIM -> troca -> [1, 4, 3, 5, 2]; j=2
j=2: V[2]=3 < V[1]=4 ? SIM -> troca -> [1, 3, 4, 5, 2]; j=1
j=1: V[1]=3 < V[0]=1 ? não -> para
Parte ordenada: [1, 3, 4, 5]

--- i = 4 (insere o 2) ---
j=4: V[4]=2 < V[3]=5 ? SIM -> troca -> [1, 3, 4, 2, 5]; j=3
j=3: V[3]=2 < V[2]=4 ? SIM -> troca -> [1, 3, 2, 4, 5]; j=2
j=2: V[2]=2 < V[1]=3 ? SIM -> troca -> [1, 2, 3, 4, 5]; j=1
j=1: V[1]=2 < V[0]=1 ? não -> para
FIM: [1, 2, 3, 4, 5] (ordenado)
```

## 2.5 Análise de complexidade

- **O(n²)** no pior caso (vetor invertido) e caso médio;
- **Menor número de trocas e comparações** entre os algoritmos de ordenação: **O(n) quando o vetor já está ordenado** (cada elemento é comparado uma vez e nenhuma troca acontece);
- **É um algoritmo de ordenação estável.**

### O que é estabilidade?

Um algoritmo é **estável** quando elementos com **chaves iguais** mantêm a **mesma ordem relativa** que tinham no vetor de entrada, depois de ordenados.

Exemplo: ordenar por nota, mantendo a ordem alfabética entre alunos com notas iguais:

```
Entrada:  [Ana, 10]  [Bruno, 8]  [Carla, 10]
Ordenado por nota (estável):    [Bruno, 8]  [Ana, 10]  [Carla, 10]
Ordenado por nota (instável):   [Bruno, 8]  [Carla, 10]  [Ana, 10]  <- poderia acontecer
```

> No Insertion Sort, um elemento só é movido enquanto o anterior for **estritamente maior** (`V[j] < V[j-1]`), então elementos iguais **nunca trocam entre si** → estável.

## Exercício para fixar

**Ideia:** Trace à mão o Insertion Sort no vetor `[3, 9, 1, 4, 8]`, mostrando a cada iteração `i`: a chave inserida, **cada comparação/troca** com o anterior e o vetor resultante. Depois (opcional) implemente no diretório abaixo e compare seu traço manual com a saída do programa. Verifique também o **melhor caso** (vetor já ordenado): conte as comparações e trocas.

**Onde escrever o código:** `resumos/codigo/exercicio-10-insertion-sort/`

---

# 3. Bubble Sort

## 3.1 Ideia do algoritmo

- Algoritmo de ordenação por **"borbulhamento"**: compara **pares adjacentes** e troca quando estão fora de ordem;
- A cada passagem, o **maior elemento "borbulha" até o final** do vetor (sua posição definitiva);
- O processo se repete **até que não ocorram mais trocas** (nesse caso o vetor está completamente ordenado).

## 3.2 Exercício 01 do slide (motivação)

- **Dados de entrada** (códigos de clientes): `1001, 2002, 200, 300, 500, ...`
- O algoritmo deve ordená-los; **saída esperada**: `200, 300, 500, 1001, 2002, ...`

![Tela do exercício com Bubble Sort (Dev-C++)](img/bubble-sort-resultado.png)

## 3.3 Pseudocódigo (do slide)

```
procedimento bubble_sort(ve)
{inteiro i, n;
Vetor v = ve;
booleano troca;
faça
{troca = falso;
para(i = 0, i <= n-2; i = i+1)
{se(v[i] > v[i+1])
{troca = verdadeiro;
inteiro aux = v[i];
v[i] = v[i+1];
v[i+1] = aux;
}
}
} enquanto(troca == verdadeiro)
}//Fim
```

> Note a flag `troca`: se uma passagem inteira ocorre **sem nenhuma troca**, o vetor já está ordenado e o algoritmo para (melhor caso O(n)).

## 3.4 Execução do algoritmo

![Animação da execução do Bubble Sort](img/bubble-sort-execucao.gif)

## 3.5 Passo a passo completo (exemplo do slide)

Vetor de entrada (N = 5): `[5, 4, 1, 3, 2]` — o slide mostra as comparações `V[i] > V[i+1]` e cada troca.

```
ESTADO INICIAL: [5, 4, 1, 3, 2]

============ PASSAGEM 1 ============
i=0: V[0]=5 > V[1]=4 ? VERDADEIRO -> TROCA -> [4, 5, 1, 3, 2]
i=1: V[1]=5 > V[2]=1 ? VERDADEIRO -> TROCA -> [4, 1, 5, 3, 2]
i=2: V[2]=5 > V[3]=3 ? VERDADEIRO -> TROCA -> [4, 1, 3, 5, 2]
i=3: V[3]=5 > V[4]=2 ? VERDADEIRO -> TROCA -> [4, 1, 3, 2, 5]
FIM DA PASSAGEM 1: [4, 1, 3, 2, 5]  <- o 5 (maior elemento) chegou à posição final!

============ PASSAGEM 2 ============
i=0: V[0]=4 > V[1]=1 ? VERDADEIRO -> TROCA -> [1, 4, 3, 2, 5]
i=1: V[1]=4 > V[2]=3 ? VERDADEIRO -> TROCA -> [1, 3, 4, 2, 5]
i=2: V[2]=4 > V[3]=2 ? VERDADEIRO -> TROCA -> [1, 3, 2, 4, 5]
i=3: V[3]=4 > V[4]=5 ? falso -> sem troca
FIM DA PASSAGEM 2: [1, 3, 2, 4, 5]  <- o 4 chegou à posição final

============ PASSAGEM 3 ============
i=0: V[0]=1 > V[1]=3 ? falso -> sem troca
i=1: V[1]=3 > V[2]=2 ? VERDADEIRO -> TROCA -> [1, 2, 3, 4, 5]
i=2: V[2]=3 > V[3]=4 ? falso -> sem troca
i=3: V[3]=4 > V[4]=5 ? falso -> sem troca
FIM DA PASSAGEM 3: [1, 2, 3, 4, 5]  <- o 3 chegou à posição final

============ PASSAGEM 4 ============
i=0: 1 > 2 ? falso
i=1: 2 > 3 ? falso
i=2: 3 > 4 ? falso
i=3: 4 > 5 ? falso
NENHUMA TROCA -> troca == falso -> ALGORITMO ENCERRA
FIM: [1, 2, 3, 4, 5] (ordenado)
```

> **Observação do slide:** ao final da passagem 1, o 5 está na posição correta, mas **os demais elementos ainda não estão ordenados** — o algoritmo continua até uma passagem sem trocas.

## 3.6 Complexidade e características

| Aspecto | Valor |
|---|---|
| Pior caso (vetor invertido) | **O(n²)** (n(n-1)/2 comparações e trocas) |
| Melhor caso (já ordenado, com flag `troca`) | **O(n)** (1 passagem, n-1 comparações, 0 trocas) |
| Caso médio | **O(n²)** |
| Estabilidade | **Estável** (só troca quando estritamente maior: `V[i] > V[i+1]`) |
| Memória extra | **O(1)** (in-place) |

> **Dica de prova:** mostre o vetor **após cada troca** (não só ao fim de cada passagem). Repare que, a cada passagem, um novo elemento "afunda" para a posição final (do maior para o menor).

## Exercício para fixar

**Ideia:** Trace à mão o Bubble Sort no vetor `[6, 1, 5, 2, 4]`, mostrando **todas as comparações** (inclusive as falsas), as trocas e o estado do vetor a cada passo, até uma passagem sem trocas. Depois (opcional) implemente no diretório abaixo, imprimindo cada comparação/troca, e confira se a saída bate com o traço manual.

**Onde escrever o código:** `resumos/codigo/exercicio-11-bubble-sort/`

---

# Comparativo rápido dos três

| Algoritmo | Ideia central | Pior caso | Melhor caso | Estável? |
|---|---|---|---|---|
| Selection Sort | Seleciona o menor e coloca na posição | O(n²) | O(n²) | Não |
| Insertion Sort | Insere cada elemento na parte ordenada | O(n²) | O(n) | Sim |
| Bubble Sort | Troca pares adjacentes até não haver trocas | O(n²) | O(n) | Sim |

> Os três são **O(n²)** no pior caso e **in-place** (memória O(1)) — base para entender os algoritmos mais eficientes das próximas aulas (Shell, Quick, Merge, Heap...).
