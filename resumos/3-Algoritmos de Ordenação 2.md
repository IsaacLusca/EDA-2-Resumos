# Algoritmos de Ordenação 2 — Shell Sort, Bucket Sort e Quick Sort

> **Fonte:** Slides "Algoritmos de Ordenação" (Prof. Maurício Serrano, EDA2/UnB, 2025) — `Algoritmos de Ordenação 2.odp`.
> **Escopo:** Shell Sort, Bucket Sort e Quick Sort (Módulo 2 — Algoritmos de Ordenação, itens 2.4–2.7 do plano de ensino).
> **Dica de prova:** o professor cobra o **processo passo a passo**. Para Shell/Quick, mostre **os subvetores (gaps) / as partições** a cada passo — os traços completos estão abaixo.

---

## Agenda da aula

- **Aula anterior:** Selection Sort, Insertion Sort, Bubble Sort.
- **Aula de hoje:** Shell Sort, Bucket Sort, Quick Sort.
- **Próxima aula:** algoritmos de ordenação mais eficientes.

---

# 1. Shell Sort

## 1.1 Ideia do algoritmo

- Criado por **Donald Shell em 1959**;
- É o **mais eficiente algoritmo de ordenação dentre os de complexidade quadrática**;
- É um **refinamento do Insertion Sort**;
- Considera **vários segmentos** e aplica o método de **inserção direta em cada um deles**;
- Passa várias vezes pela lista **dividindo o grupo maior em menores**. Os subgrupos menores são os elementos que distam um valor — o **"gap"** — entre eles;
- O gap **diminui a cada passagem** até chegar a 1 (quando vira um Insertion Sort comum — mas com o vetor "quase ordenado", o Insertion Sort é rápido).

![Ilustração do Shell Sort](img/shell-sort-ilustracao.jpg)

## 1.2 Código em Java (transcrito do slide)

```java
public static void shellSort(Integer[] nums) {
    int n = nums.length;
    int h = n / 2;
    int c, j;
    while (h > 0) {
        for (int i = h; i < n; i++) {
            c = nums[i];
            j = i;
            while ((j >= h) && (nums[j - h] > c)) {
                nums[j] = nums[j - h];
                j = j - h;
            }
            nums[j] = c;
        }
        h = h / 2;
    }
}
```

![Código Java do Shell Sort (slide)](img/shell-sort-codigo-java.png)

> No slide, a sequência de gaps é **h = n/2, n/4, ..., 1** (a original de Shell).

## 1.3 Execução do algoritmo

![Execução do Shell Sort — subvetores por gap](img/shell-sort-execucao-1.png)
![Execução do Shell Sort — outra visualização](img/shell-sort-execucao-2.png)

## 1.4 Passo a passo completo (exemplo do slide)

Vetor de entrada (N = 8): `[4, 7, 2, 6, 5, 1, 8, 3]` — gaps: `h = 4, 2, 1`.

```
ESTADO INICIAL: [4, 7, 2, 6, 5, 1, 8, 3]

============ h = 4 (n/2) ============
Subvetores com passo 4 (inserção em cada um):
  posições 0 e 4: [4, 5]   -> já ordenado
  posições 1 e 5: [7, 1]   -> 1 < 7: move 7 para a posição 5 e insere 1 na posição 1
  posições 2 e 6: [2, 8]   -> já ordenado
  posições 3 e 7: [6, 3]   -> 3 < 6: move 6 para a posição 7 e insere 3 na posição 3

Detalhando com o código (i = h até n-1):
i=4: c=5;  V[4-4]=V[0]=4 > 5? não -> V[4]=5
i=5: c=1;  V[1]=7 > 1 -> V[5]=7, j=1; j>=4? não -> V[1]=1
i=6: c=8;  V[2]=2 > 8? não -> V[6]=8
i=7: c=3;  V[3]=6 > 3 -> V[7]=6, j=3; j>=4? não -> V[3]=3
VETOR APÓS h=4: [4, 1, 2, 3, 5, 7, 8, 6]

============ h = 2 ============
Subvetores com passo 2:
  posições 0,2,4,6: [4, 2, 5, 8]
  posições 1,3,5,7: [1, 3, 7, 6]

i=2: c=2;  V[0]=4 > 2 -> V[2]=4, j=0; j>=2? não -> V[0]=2
i=3: c=3;  V[1]=1 > 3? não -> V[3]=3
i=4: c=5;  V[2]=4 > 5? não -> V[4]=5
i=5: c=7;  V[3]=3 > 7? não -> V[5]=7
i=6: c=8;  V[4]=5 > 8? não -> V[6]=8
i=7: c=6;  V[5]=7 > 6 -> V[7]=7, j=5; V[3]=3 > 6? não -> V[5]=6
VETOR APÓS h=2: [2, 1, 4, 3, 5, 6, 8, 7]

============ h = 1 (Insertion Sort final) ============
i=1: c=1;  V[0]=2 > 1 -> V[1]=2, j=0 -> V[0]=1        -> [1, 2, 4, 3, 5, 6, 8, 7]
i=2: c=4;  V[1]=2 > 4? não -> V[2]=4                    -> [1, 2, 4, 3, 5, 6, 8, 7]
i=3: c=3;  V[2]=4 > 3 -> V[3]=4, j=2; V[1]=2 > 3? não -> V[2]=3
                                                        -> [1, 2, 3, 4, 5, 6, 8, 7]
i=4: c=5;  V[3]=4 > 5? não                              -> [1, 2, 3, 4, 5, 6, 8, 7]
i=5: c=6;  V[4]=5 > 6? não                              -> [1, 2, 3, 4, 5, 6, 8, 7]
i=6: c=8;  V[5]=6 > 8? não                              -> [1, 2, 3, 4, 5, 6, 8, 7]
i=7: c=7;  V[6]=8 > 7 -> V[7]=8, j=6; V[5]=6 > 7? não -> V[6]=7
                                                        -> [1, 2, 3, 4, 5, 6, 7, 8]

h = 0 -> FIM: [1, 2, 3, 4, 5, 6, 7, 8] (ordenado)
```

> **Repare:** os elementos "saltam" distâncias maiores que 1 enquanto o gap é grande (por isso o algoritmo é mais eficiente que o Insertion puro: menos deslocamentos no total).

## 1.5 Complexidade e características

| Aspecto | Valor |
|---|---|
| Complexidade | **Depende da sequência de gaps**; com a sequência de Shell (n/2, n/4, ..., 1), o pior caso é **O(n²)**; com boas sequências, ~**O(n^1,5)** ou **O(n log² n)** |
| Melhor caso | **O(n log n)** (aproximado) |
| Pior caso | **O(n²)** (depende dos gaps) |
| Estabilidade | **Instável** (elementos iguais podem ser movidos entre subvetores) |
| Memória extra | **O(1)** (in-place) |

## Exercício para fixar

**Ideia:** Trace à mão o Shell Sort no vetor `[9, 8, 3, 7, 5, 6, 4, 1]` com gaps `h = 4, 2, 1`, mostrando os **subvetores de cada gap** e o vetor após cada passagem completa. Depois (opcional) implemente no diretório abaixo e imprima o vetor após cada valor de `h`.

**Onde escrever o código:** `resumos/codigo/exercicio-12-shell-sort/`

---

# 2. Bucket Sort

## 2.1 Ideia do algoritmo

- Bucket Sort é um algoritmo de ordenação baseado em **dividir e conquistar**;
- **Particiona um vetor em um número finito de "baldes"**;
- Cada balde é **ordenado individualmente**, por diferentes algoritmos ou usando o **bucket sort recursivamente**;
- É mais **eficiente em dados cujos valores são limitados**;
- Exemplo típico: **idades**.

![Ilustração do Bucket Sort](img/bucket-sort-ilustracao.jpg)

## 2.2 Execução do algoritmo

![Execução do Bucket Sort — baldes](img/bucket-sort-execucao-1.png)
![Execução do Bucket Sort — resultado](img/bucket-sort-execucao-2.png)

## 2.3 Passo a passo completo (exemplo do slide)

Vetor de entrada (N = 8): `[29, 25, 3, 49, 9, 37, 21, 43]` — baldes de 0–9, 10–19, 20–29, 30–39, 40–49.

```
============ DISTRIBUIÇÃO NOS BALDES ============
29 -> balde 20-29
25 -> balde 20-29
 3 -> balde 0-9
49 -> balde 40-49
 9 -> balde 0-9
37 -> balde 30-39
21 -> balde 20-29
43 -> balde 40-49

============ BALDES ============
0-9:    [3, 9]
10-19:  [ ]
20-29:  [29, 25, 21]
30-39:  [37]
40-49:  [49, 43]

============ ORDENA CADA BALDE ============
0-9:    [3, 9]          (já ordenado)
10-19:  [ ]
20-29:  [29, 25, 21] -> [21, 25, 29]
30-39:  [37]            (um elemento)
40-49:  [49, 43]    -> [43, 49]

============ CONCATENAÇÃO (na ordem dos baldes) ============
[3, 9] + [] + [21, 25, 29] + [37] + [43, 49]
FIM: [3, 9, 21, 25, 29, 37, 43, 49] (ordenado)
```

## 2.4 Complexidade e características

| Aspecto | Valor |
|---|---|
| Caso médio | **O(n + k)** — com dados **uniformemente distribuídos** (k = número de baldes) |
| Pior caso | **O(n²)** — se **todos os elementos caírem no mesmo balde** (vira ordenar uma lista só) |
| Estabilidade | Depende do algoritmo usado em cada balde (com Insertion Sort, por exemplo, é estável) |
| Memória extra | **O(n + k)** (os baldes) |

> **Dica de prova:** mostre a **distribuição** (qual elemento vai para qual balde), a **ordenação de cada balde** e a **concatenação** na ordem dos baldes.

## Exercício para fixar

**Ideia:** Trace à mão o Bucket Sort no vetor `[17, 4, 38, 22, 9, 45, 31, 12]` com baldes de 0–9, 10–19, 20–29, 30–39, 40–49, mostrando distribuição, ordenação interna e concatenação. Depois (opcional) implemente no diretório abaixo (pode usar Insertion Sort para ordenar cada balde).

**Onde escrever o código:** `resumos/codigo/exercicio-13-bucket-sort/`

---

# 3. Quick Sort

## 3.1 Ideia do algoritmo

- Quicksort é um algoritmo que aplica **dividir e conquistar** e que se baseia em uma **operação de partição**;
- Para particionar um vetor, **escolhe-se um elemento — o pivô** — e move-se **todos os valores menores para a esquerda** e **os maiores para a direita**;
- Isso pode ser feito em **O(n)** e **no local** (sem vetor auxiliar);
- Depois, **ordena-se recursivamente** os valores menores e os maiores.

![Ilustração do Quick Sort](img/quick-sort-ilustracao.jpg)
![Operação de partição](img/quick-sort-particao.png)

## 3.2 Código em Visual Basic (transcrito do slide)

```vb
Sub QuickSort(ByRef vetor() As Long, ByVal inicio As Long, ByVal final As Long, ByRef iteracoes As Long)
    Dim pivo As Long
    Dim i As Long
    Dim j As Long
    iteracoes = iteracoes + 1
    If final <= inicio Then Exit Sub
    i = inicio
    j = final
    pivo = vetor(Fix((inicio + final) / 2))
    While i <= j
        While vetor(i) < pivo
            i = i + 1
        Wend
        While pivo < vetor(j)
            j = j - 1
        Wend
        If i <= j Then
            Call Troca(vetor(i), vetor(j))
            i = i + 1
            j = j - 1
        End If
    Wend
    Call QuickSort(vetor, inicio, j, iteracoes)
    Call QuickSort(vetor, i, final, iteracoes)
End Sub

Sub Troca(ByRef val1 As Long, ByRef val2 As Long)
    Dim aux As Long
    aux = val1
    val1 = val2
    val2 = aux
End Sub
```

![Código VB do Quick Sort (slide)](img/quick-sort-codigo-vb.png)

> **Detalhes do código do slide:** o **pivô é o elemento do meio** (`vetor((inicio+final)/2)`); os ponteiros `i` e `j` varrem da esquerda e da direita; quando `i <= j`, troca os dois valores e os ponteiros avançam; ao final, a recursão é feita em `[inicio, j]` e `[i, final]`.

## 3.3 Execução do algoritmo

![Animação da execução do Quick Sort](img/quick-sort-execucao.gif)

## 3.4 Passo a passo completo (com o algoritmo do slide)

Vetor de entrada (N = 5): `[5, 4, 1, 3, 2]`

```
============ CHAMADA QuickSort(0, 4) ============
i = 0, j = 4, pivo = vetor((0+4)/2) = vetor(2) = 1

Enquanto i <= j:
  Avança i enquanto vetor(i) < pivo:  vetor(0)=5 < 1? não -> i = 0
  Recua j enquanto pivo < vetor(j):   1 < vetor(4)=2? SIM -> j=3
                                      1 < vetor(3)=3? SIM -> j=2
                                      1 < vetor(2)=1? não -> j = 2
  i <= j (0 <= 2) -> TROCA vetor(0) e vetor(2)
  VETOR: [1, 4, 5, 3, 2];  i = 1, j = 1
  i <= j (1 <= 1):
    Avança i:  vetor(1)=4 < 1? não -> i = 1
    Recua j:   1 < vetor(1)=4? SIM -> j = 0
               1 < vetor(0)=1? não -> j = 0
    i <= j? 1 <= 0 não -> não troca
  i <= j? 1 <= 0 não -> sai do laço
Recursão: QuickSort(0, j=0) e QuickSort(i=1, 4)

--- QuickSort(0, 0): final <= inicio -> retorna (nada a fazer) ---

============ CHAMADA QuickSort(1, 4) ============
i = 1, j = 4, pivo = vetor((1+4)/2) = vetor(2) = 5
  Avança i:  vetor(1)=4 < 5 -> i=2;  vetor(2)=5 < 5? não -> i = 2
  Recua j:   5 < vetor(4)=2? não -> j = 4
  i <= j (2 <= 4) -> TROCA vetor(2) e vetor(4)
  VETOR: [1, 4, 2, 3, 5];  i = 3, j = 3
  i <= j (3 <= 3):
    Avança i:  vetor(3)=3 < 5 -> i=4;  vetor(4)=5 < 5? não -> i = 4
    Recua j:   5 < vetor(3)=3? não -> j = 3
    i <= j? 4 <= 3 não -> não troca
  sai do laço
Recursão: QuickSort(1, j=3) e QuickSort(i=4, 4)

--- QuickSort(4, 4): final <= inicio -> retorna ---

============ CHAMADA QuickSort(1, 3) ============
i = 1, j = 3, pivo = vetor((1+3)/2) = vetor(2) = 2
  Avança i:  vetor(1)=4 < 2? não -> i = 1
  Recua j:   2 < vetor(3)=3? SIM -> j=2
             2 < vetor(2)=2? não -> j = 2
  i <= j (1 <= 2) -> TROCA vetor(1) e vetor(2)
  VETOR: [1, 2, 4, 3, 5];  i = 2, j = 1
  i <= j? 2 <= 1 não -> sai do laço
Recursão: QuickSort(1, j=1) e QuickSort(i=2, 3)

--- QuickSort(1, 1): final <= inicio -> retorna ---

============ CHAMADA QuickSort(2, 3) ============
i = 2, j = 3, pivo = vetor((2+3)/2) = vetor(2) = 4
  Avança i:  vetor(2)=4 < 4? não -> i = 2
  Recua j:   4 < vetor(3)=3? não -> j = 3
  i <= j (2 <= 3) -> TROCA vetor(2) e vetor(3)
  VETOR: [1, 2, 3, 4, 5];  i = 3, j = 2
  i <= j? 3 <= 2 não -> sai do laço
Recursão: QuickSort(2, 2) e QuickSort(3, 3) -> ambas retornam

FIM: [1, 2, 3, 4, 5] (ordenado)
```

## 3.5 Complexidade e características

- **Complexo e instável**, é **um dos algoritmos mais rápidos na prática**;
- Junto com seu **uso reduzido de espaço O(log n)**, isso torna o quicksort um dos algoritmos mais populares, disponível em várias bibliotecas padrão;
- O **maior problema no quicksort é encontrar um bom pivô**: escolhas ruins seguidas podem torná-lo **O(n²)**;
- Encontrar o **mediano** é **O(n)**, e isso o torna **O(n log n)**.

| Aspecto | Valor |
|---|---|
| Melhor caso / caso médio | **O(n log n)** |
| Pior caso | **O(n²)** (pivôs ruins em sequência — ex.: vetor já ordenado com pivô sempre na ponta) |
| Espaço (recursão) | **O(log n)** em média |
| Estabilidade | **Instável** |
| Partição | **O(n)** e no local (in-place) |

> **Dica de prova:** mostre **cada partição**: valor do pivô, posição de `i` e `j`, trocas, e o vetor após a partição. Depois mostre as chamadas recursivas (esquerda e direita) como no traço acima.

## Exercício para fixar

**Ideia:** Trace à mão o Quick Sort (algoritmo do slide, **pivô = elemento do meio**) no vetor `[7, 2, 9, 4, 1, 8]`, mostrando para **cada partição**: pivô, movimentação de `i`/`j`, trocas e as chamadas recursivas. Depois (opcional) implemente no diretório abaixo (em C/C++) e imprima o vetor após cada partição.

**Onde escrever o código:** `resumos/codigo/exercicio-14-quick-sort/`

---

# Comparativo rápido

| Algoritmo | Ideia central | Caso médio | Pior caso | Estável? |
|---|---|---|---|---|
| Shell Sort | Insertion Sort com gaps decrescentes | ~O(n^1,5) a O(n log²n) | O(n²) | Não |
| Bucket Sort | Distribui em baldes, ordena cada balde | O(n + k) | O(n²) | Depende |
| Quick Sort | Partição por pivô + recursão | O(n log n) | O(n²) | Não |
