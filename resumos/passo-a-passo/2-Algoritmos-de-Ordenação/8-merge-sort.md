# Merge Sort — passo a passo

**Como funciona:** **divide** o vetor ao meio recursivamente até sobrar 1 elemento; depois **intercala (merge)** os pares de metades já ordenadas, comparando elemento a elemento (sempre sai o menor). Mostre a árvore de divisão e, de baixo para cima, **cada merge**.

**Fórmulas importantes:**
- **Dividir:** ao meio recursivamente até sobrar 1 elemento
- **Intercalar (merge):** compara o início das duas metades; sai o **menor**; em empate sai primeiro o da **esquerda** (por isso é **estável**)
- Recorrência: `T(n) = 2T(n/2) + n` → **O(n log n)** (pior caso garantido); usa **vetor auxiliar** O(n)

---

## Exemplo 1: `[5, 4, 1, 3, 2]`

```
============ DIVISÃO (árvore) ============
[5, 4, 1, 3, 2]
├── [5, 4, 1]
│   ├── [5, 4]
│   │   ├── [5]
│   │   └── [4]
│   └── [1]
└── [3, 2]
    ├── [3]
    └── [2]

============ MERGES (de baixo para cima) ============
merge([5], [4]):
  5 vs 4 -> sai 4 (direita)
  resta da esquerda: 5 -> sai 5
  resultado: [4, 5]

merge([4, 5], [1]):
  4 vs 1 -> sai 1 (direita)
  resta da esquerda: [4, 5] -> saem 4, 5
  resultado: [1, 4, 5]

merge([3], [2]):
  3 vs 2 -> sai 2 (direita)
  resta da esquerda: 3 -> sai 3
  resultado: [2, 3]

merge([1, 4, 5], [2, 3]):
  1 vs 2 -> sai 1 (esquerda)
  4 vs 2 -> sai 2 (direita)
  4 vs 3 -> sai 3 (direita)
  resta da esquerda: [4, 5] -> saem 4, 5
  resultado: [1, 2, 3, 4, 5]

FIM: [1, 2, 3, 4, 5]
```

## Exemplo 2: `[8, 3, 5, 1, 9, 2]`

```
============ DIVISÃO (árvore) ============
[8, 3, 5, 1, 9, 2]
├── [8, 3, 5]
│   ├── [8, 3]        -> [3, 8]
│   └── [5]
└── [1, 9, 2]
    ├── [1, 9]        -> [1, 9]
    └── [2]

============ MERGES (de baixo para cima) ============
merge([8], [3]):
  8 vs 3 -> sai 3 (direita); resta 8 -> sai 8
  resultado: [3, 8]

merge([3, 8], [5]):
  3 vs 5 -> sai 3 (esquerda)
  8 vs 5 -> sai 5 (direita)
  resta da esquerda: 8 -> sai 8
  resultado: [3, 5, 8]

merge([1], [9]):
  1 vs 9 -> sai 1 (esquerda)
  resta da direita: 9 -> sai 9
  resultado: [1, 9]

merge([1, 9], [2]):
  1 vs 2 -> sai 1 (esquerda)
  9 vs 2 -> sai 2 (direita)
  resta da esquerda: 9 -> sai 9
  resultado: [1, 2, 9]

merge([3, 5, 8], [1, 2, 9]):
  3 vs 1 -> sai 1 (direita)
  3 vs 2 -> sai 2 (direita)
  3 vs 9 -> sai 3 (esquerda)
  5 vs 9 -> sai 5 (esquerda)
  8 vs 9 -> sai 8 (esquerda)
  resta da direita: 9 -> sai 9
  resultado: [1, 2, 3, 5, 8, 9]

FIM: [1, 2, 3, 5, 8, 9]
```

> **Exemplo do professor (letras):** `ALGORITHMS` -> divide em `ALGO` e `RITHMS` -> ordena cada metade (`AGLO` e `HIMST`) -> merge final: `AGHILMORST`.
