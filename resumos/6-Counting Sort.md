# Counting Sort

> **Fonte:** `Counting Sort.zip` — artigo "Counting Sort" (baseado em CLR/Cormen).
> **Escopo:** Counting Sort (Módulo 2 — Algoritmos de Ordenação, item 2.9 do plano de ensino).
> **Dica de prova:** mostre os vetores **A, B e C a cada etapa** (contagem, soma acumulada e posicionamento) — o traço completo está abaixo.

---

# 1. Ideia do algoritmo

- O Counting Sort assume que **cada elemento é um inteiro no intervalo de 1 a `k`**, para algum inteiro `k`;
- Quando **k = O(n)**, o Counting Sort roda em **O(n)**;
- **Ideia básica:** para cada elemento `x` da entrada, **determinar quantos elementos são menores que `x`**;
- Essa informação diz **diretamente a posição correta** de `x`:
  - Exemplo: se há **17 elementos menores que `x`**, então `x` pertence à **posição 18** da saída.

## 1.1 Vetores usados

No código do Counting Sort, recebemos o vetor **`A[1..n]`** de tamanho `n`. São necessários **mais dois vetores**:

| Vetor | Tamanho | Papel |
|---|---|---|
| **B[1..n]** | n | guarda a **saída ordenada** |
| **C[1..k]** | k | armazenamento temporário de trabalho (contadores) |

---

# 2. Pseudocódigo (do material)

```
COUNTING_SORT(A, B, k)
    for i <- 1 to k do
        C[i] <- 0
    for j <- 1 to n do
        C[A[j]] <- C[A[j]] + 1
    // C[i] agora contém o número de elementos iguais a i
    for i <- 2 to k do
        C[i] <- C[i] + C[i-1]
    // C[i] agora contém o número de elementos <= i
    for j <- n downto 1 do
        B[C[A[j]]] <- A[j]
        C[A[j]] <- C[A[j]] - 1
```

**Etapas:**
1. **Zerar** o vetor de contadores `C`;
2. **Contar** quantas vezes cada valor aparece (`C[valor]++`);
3. **Somar acumulado** (`C[i] += C[i-1]`) → agora `C[i]` = quantos elementos são **≤ i**;
4. **Posicionar** os elementos de trás para frente (`j = n downto 1`): cada `A[j]` vai para `B[C[A[j]]]` e o contador é decrementado.

---

# 3. Passo a passo completo (exemplo do material)

Vetor de entrada: `A = [3, 6, 4, 1, 3, 4, 1, 4]` (n = 8), com `k = 6`.

```
============ ETAPA 1: ZERAR C (i = 1..6) ============
C = [0, 0, 0, 0, 0, 0]

============ ETAPA 2: CONTAR (j = 1..8) ============
j=1: A[1]=3 -> C[3]++ -> C = [0, 0, 1, 0, 0, 0]
j=2: A[2]=6 -> C[6]++ -> C = [0, 0, 1, 0, 0, 1]
j=3: A[3]=4 -> C[4]++ -> C = [0, 0, 1, 1, 0, 1]
j=4: A[4]=1 -> C[1]++ -> C = [1, 0, 1, 1, 0, 1]
j=5: A[5]=3 -> C[3]++ -> C = [1, 0, 2, 1, 0, 1]
j=6: A[6]=4 -> C[4]++ -> C = [1, 0, 2, 2, 0, 1]
j=7: A[7]=1 -> C[1]++ -> C = [2, 0, 2, 2, 0, 1]
j=8: A[8]=4 -> C[4]++ -> C = [2, 0, 2, 3, 0, 1]

C = [2, 0, 2, 3, 0, 1]   (dois 1s, zero 2s, dois 3s, três 4s, zero 5s, um 6)

============ ETAPA 3: SOMA ACUMULADA (i = 2..6) ============
i=2: C[2] = C[2] + C[1] = 0 + 2 = 2   -> C = [2, 2, 2, 3, 0, 1]
i=3: C[3] = C[3] + C[2] = 2 + 2 = 4   -> C = [2, 2, 4, 3, 0, 1]
i=4: C[4] = C[4] + C[3] = 3 + 4 = 7   -> C = [2, 2, 4, 7, 0, 1]
i=5: C[5] = C[5] + C[4] = 0 + 7 = 7   -> C = [2, 2, 4, 7, 7, 1]
i=6: C[6] = C[6] + C[5] = 1 + 7 = 8   -> C = [2, 2, 4, 7, 7, 8]

C = [2, 2, 4, 7, 7, 8]   (C[4]=7 -> o último 4 vai para a posição 7; C[6]=8 -> o 6 vai para a 8)

============ ETAPA 4: POSICIONAR (j = 8 até 1) ============
j=8: A[8]=4 -> B[C[4]] = B[7] = 4;  C[4] = 7-1 = 6
j=7: A[7]=1 -> B[C[1]] = B[2] = 1;  C[1] = 2-1 = 1
j=6: A[6]=4 -> B[C[4]] = B[6] = 4;  C[4] = 6-1 = 5
j=5: A[5]=3 -> B[C[3]] = B[4] = 3;  C[3] = 4-1 = 3
j=4: A[4]=1 -> B[C[1]] = B[1] = 1;  C[1] = 1-1 = 0
j=3: A[3]=4 -> B[C[4]] = B[5] = 4;  C[4] = 5-1 = 4
j=2: A[2]=6 -> B[C[6]] = B[8] = 6;  C[6] = 8-1 = 7
j=1: A[1]=3 -> B[C[3]] = B[3] = 3;  C[3] = 3-1 = 2

B = [1, 1, 3, 3, 4, 4, 4, 6]   (ordenado!)
```

> **Por que percorrer `j` de `n` até 1 (de trás para frente)?** Para o algoritmo ser **estável**: elementos de valor igual são posicionados na ordem inversa de leitura, preservando a ordem original entre eles.

---

# 4. Análise

| Laço | Tempo |
|---|---|
| Linhas 1–2 (zerar C) | **O(k)** |
| Linhas 3–4 (contar) | **O(n)** |
| Linhas 6–7 (soma acumulada) | **O(k)** |
| Linhas 9–11 (posicionar) | **O(n)** |

**Tempo total:** `O(k) + O(n) + O(k) + O(n) =` **O(n + k)**.

- Na prática, usa-se o Counting Sort quando **k = O(n)** → tempo **O(n)**;
- O Counting Sort é **estável** (chaves com valores iguais aparecem na saída **na mesma ordem** da entrada);
- **Se o laço da linha 9 for reescrito como `for j <- 1 to n`**, a estabilidade **deixa de valer** (os elementos iguais saem na ordem inversa);
- **Observação importante:** o Counting Sort **supera o limite inferior Ω(n lg n)** porque **não é um algoritmo de comparação** — não há comparação entre elementos; ele usa os **próprios valores** dos elementos como índices de um vetor.

## Exercício para fixar

**Ideia:** Trace à mão o Counting Sort no vetor `A = [4, 2, 5, 1, 4, 2, 4, 3]` (k = 5), mostrando os vetores **C** (após contagem e após soma acumulada) e **B** a cada posicionamento (de trás para frente). Depois (opcional) implemente no diretório abaixo e compare. Pergunta extra: por que a soma acumulada é necessária (o que aconteceria se posicionássemos só com as contagens simples)?

**Onde escrever o código:** `resumos/codigo/exercicio-17-counting-sort/`
