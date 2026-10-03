# Merge Sort (Mergesort) — Divisão e Conquista

> **Fonte:** `Merge Sort.pdf` — "Chapter 5: Divide and Conquer" (slides de Kevin Wayne, © 2005 Pearson-Addison Wesley; algoritmo de **Jon von Neumann, 1945**).
> **Escopo:** Merge Sort (Módulo 2 — Algoritmos de Ordenação, item 2.8 do plano de ensino).
> **Dica de prova:** o professor cobra o **processo passo a passo**. Para o Merge Sort, mostre a **árvore de divisões** e depois **cada intercalação (merge)** com as comparações — o traço completo está abaixo.

---

# 1. Divisão e Conquista (Divide-and-Conquer)

- **Dividir e conquistar:**
  1. **Dividir** o problema em várias partes;
  2. **Resolver** cada parte recursivamente;
  3. **Combinar** as soluções das subpartes na solução final.
- **Uso mais comum:** dividir o problema de tamanho `n` em **duas partes iguais de tamanho n/2**;
  - Resolver as duas partes recursivamente;
  - Combinar as duas soluções em **tempo linear**.
- **Consequência:**
  - Força bruta: **n²**;
  - Divisão e conquista: **n log n**.

> *Divide et impera.* — Veni, vidi, vici.

---

# 2. Mergesort

## 2.1 Ideia do algoritmo

**Mergesort:**
1. **Dividir** o vetor em duas metades;
2. **Ordenar recursivamente** cada metade;
3. **Intercalar (merge)** as duas metades para formar o todo ordenado.

![Mergesort: dividir, ordenar recursivamente, intercalar](img/mergesort-slide-5.png)

*Slide: exemplo com as letras `ALGORITHMS` → metades `ALGO` e `RITHMS` → metades ordenadas `AGLO` e `HIMST` → intercalação final `AGHILMORST`.*

- No exemplo do slide, a intercalação (merge) é **O(n)**, as duas metades custam **2T(n/2)** e a divisão é **O(1)**.

## 2.2 Intercalação (Merging)

**Merging:** combinar duas listas **já ordenadas** em um todo ordenado.

- Como intercalar eficientemente? **Número linear de comparações**;
- Usa-se um **vetor temporário** (array auxiliar);
- Desafio extra: intercalação **in-place** (apenas com memória constante) — Kronrud, 1969.

![Merging: combinar duas listas pré-ordenadas](img/mergesort-slide-6.png)

*Slide: `A G L O R` + `H I M S T` → `A G H I ...` (comparação elemento a elemento, avançando o menor).*

## 2.3 Passo a passo completo (exemplo numérico)

Vetor de entrada (N = 5): `[5, 4, 1, 3, 2]`

```
============ FASE DE DIVISÃO (recursão) ============
[5, 4, 1, 3, 2]
├── [5, 4]                  ├── [1, 3, 2]
│   ├── [5]  ├── [4]        │   ├── [1]   ├── [3, 2]
│                            │              ├── [3]  ├── [2]

============ FASE DE INTERCALAÇÃO (merge, de baixo para cima) ============

merge([5], [4]):
  compara 5 com 4 -> 4 é menor -> sai 4; resta 5 -> sai 5
  resultado: [4, 5]

merge([3], [2]):
  compara 3 com 2 -> 2 é menor -> sai 2; resta 3 -> sai 3
  resultado: [2, 3]

merge([1], [2, 3]):
  compara 1 com 2 -> 1 é menor -> sai 1 (lista da esquerda esgotou)
  copia o restante: 2, 3
  resultado: [1, 2, 3]

merge([4, 5], [1, 2, 3]):
  compara 4 com 1 -> sai 1
  compara 4 com 2 -> sai 2
  compara 4 com 3 -> sai 3 (lista da direita esgotou)
  copia o restante: 4, 5
  resultado: [1, 2, 3, 4, 5]

FIM: [1, 2, 3, 4, 5] (ordenado)
```

> **Como traçar na prova:** desenhe a **árvore de divisão** (como acima) e depois, de baixo para cima, mostre **cada merge** listando as comparações na ordem em que acontecem e de qual lado sai cada elemento.

## 2.4 Relação de recorrência

**Definição:** `T(n)` = número de comparações para ordenar uma entrada de tamanho `n`.

**Recorrência do Mergesort:**

```
T(n) = 0                     se n <= 1
T(n) = 2T(n/2) + n           caso contrário
       └─ ordenar as duas metades ─┘ └─ intercalar ─┘
```

**Solução:** `T(n) = O(n log₂ n)`.

## 2.5 Prova por árvore de recursão

![Prova por árvore de recursão](img/mergesort-slide-8.png)

- No nível mais alto: custo **n** (merge);
- Nível seguinte: **2(n/2) = n**;
- Nível seguinte: **4(n/4) = n**;
- Em geral, no nível `k`: **2^k (n / 2^k) = n**;
- A árvore tem **log₂ n** níveis (até T(2));
- Custo total: **n + n + ... + n** (log₂ n vezes) = **n log₂ n**.

## 2.6 Prova por indução

- **Caso base:** n = 1 → T(1) = 0 = n log₂ n (ok);
- **Hipótese indutiva:** T(n) = n log₂ n;
- **Objetivo:** mostrar que T(2n) = 2n log₂ (2n):

```
T(2n) = 2T(n) + 2n
      = 2(n log₂ n) + 2n
      = 2n (log₂ n + 1)
      = 2n log₂ (2n)
```

> (assumindo n potência de 2)

## 2.7 Complexidade e características

| Aspecto | Valor |
|---|---|
| Pior caso | **O(n log n)** (garantido — diferente do Quick Sort) |
| Melhor caso | **O(n log n)** |
| Espaço extra | **O(n)** (vetor temporário para a intercalação) |
| Estabilidade | **Estável** (na intercalação, em empate, retira-se primeiro o elemento da **metade esquerda**) |
| Observação | Não é in-place (usa memória auxiliar) |

## Exercício para fixar

**Ideia:** Trace à mão o Merge Sort no vetor `[8, 3, 5, 1, 9, 2]`: desenhe a **árvore de divisão** completa e depois **cada intercalação**, listando as comparações na ordem. Depois (opcional) implemente no diretório abaixo e imprima as chamadas de divisão e intercalação para conferir o traço.

**Onde escrever o código:** `resumos/codigo/exercicio-15-merge-sort/`
