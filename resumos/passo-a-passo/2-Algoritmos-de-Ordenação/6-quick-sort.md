# Quick Sort — passo a passo

**Como funciona (algoritmo do professor, em VB):** o **pivô é o elemento do meio** do intervalo; os ponteiros `i` (esquerda) e `j` (direita) avançam/recuam: `i` para onde `vetor(i) >= pivô` e `j` para onde `vetor(j) <= pivô`. Se `i <= j`, **troca** os dois e avança os ponteiros. Ao final da partição, **recursão** em `[inicio, j]` e `[i, final]`.

**Fórmulas importantes:**
- Pivô = `V[(inicio + final) / 2]` (elemento do **meio**)
- `i` avança enquanto `V[i] < pivô`; `j` recua enquanto `pivô < V[j]`
- Se `i <= j`: **troca** `V[i] ↔ V[j]`, depois `i++` e `j--`
- Recursão: `QuickSort(inicio, j)` e `QuickSort(i, final)`; para quando `final <= inicio`
- Caso médio **O(n log n)**; pior caso **O(n²)** (pivôs ruins); **instável**

---

## Exemplo 1: `[5, 4, 1, 3, 2]`

```
QuickSort(0,4): i=0, j=4, pivô = vetor(2) = 1
  Avança i: vetor(0)=5 < 1? não  ->  i=0
  Recua j:  1 < vetor(4)=2? SIM -> j=3
            1 < vetor(3)=3? SIM -> j=2
            1 < vetor(2)=1? não  ->  j=2
  i <= j (0 <= 2) -> TROCA vetor(0) <-> vetor(2)
  VETOR: [1, 4, 5, 3, 2]     i=1, j=1
  i <= j (1 <= 1):
    Avança i: vetor(1)=4 < 1? não -> i=1
    Recua j:  1 < vetor(1)=4? SIM -> j=0
              1 < vetor(0)=1? não -> j=0
    i <= j? 1 <= 0 não -> não troca
  Partição terminou: i=1, j=0 -> recursão (0,0) e (1,4)

  QuickSort(0,0): final <= inicio -> retorna

  QuickSort(1,4): i=1, j=4, pivô = vetor(2) = 5
    Avança i: vetor(1)=4 < 5 -> i=2; vetor(2)=5 < 5? não -> i=2
    Recua j:  5 < vetor(4)=2? não -> j=4
    i <= j (2 <= 4) -> TROCA vetor(2) <-> vetor(4)
    VETOR: [1, 4, 2, 3, 5]     i=3, j=3
    i <= j (3 <= 3):
      Avança i: vetor(3)=3 < 5 -> i=4; vetor(4)=5 < 5? não -> i=4
      Recua j:  5 < vetor(3)=3? não -> j=3
      i <= j? 4 <= 3 não -> não troca
    Partição terminou: i=4, j=3 -> recursão (1,3) e (4,4)

    QuickSort(1,3): i=1, j=3, pivô = vetor(2) = 2
      Avança i: vetor(1)=4 < 2? não -> i=1
      Recua j:  2 < vetor(3)=3? SIM -> j=2; 2 < vetor(2)=2? não -> j=2
      i <= j (1 <= 2) -> TROCA vetor(1) <-> vetor(2)
      VETOR: [1, 2, 4, 3, 5]     i=2, j=1
      Partição terminou: i=2, j=1 -> recursão (1,1) e (2,3)

      QuickSort(1,1): retorna
      QuickSort(2,3): i=2, j=3, pivô = vetor(2) = 4
        Avança i: vetor(2)=4 < 4? não -> i=2
        Recua j:  4 < vetor(3)=3? não -> j=3
        i <= j (2 <= 3) -> TROCA vetor(2) <-> vetor(3)
        VETOR: [1, 2, 3, 4, 5]     i=3, j=2
        Partição terminou -> recursão (2,2) e (3,3) -> ambas retornam

    QuickSort(4,4): retorna

FIM: [1, 2, 3, 4, 5]
```

## Exemplo 2: `[7, 2, 9, 4, 1, 8]`

```
QuickSort(0,5): i=0, j=5, pivô = vetor(2) = 9
  Avança i: 7 < 9 -> i=1; 2 < 9 -> i=2; 9 < 9? não -> i=2
  Recua j:  9 < vetor(5)=8? não -> j=5
  i <= j (2 <= 5) -> TROCA vetor(2) <-> vetor(5)
  VETOR: [7, 2, 8, 4, 1, 9]     i=3, j=4
  i <= j (3 <= 4):
    Avança i: 4 < 9 -> i=4; 1 < 9 -> i=5; vetor(5)=9 < 9? não -> i=5
    Recua j:  9 < vetor(4)=1? não -> j=4
    i <= j? 5 <= 4 não -> não troca
  Partição terminou: i=5, j=4 -> recursão (0,4) e (5,5)

  QuickSort(0,4): i=0, j=4, pivô = vetor(2) = 8
    Avança i: 7 < 8 -> i=1; 2 < 8 -> i=2; vetor(2)=8 < 8? não -> i=2
    Recua j:  8 < vetor(4)=1? não -> j=4
    i <= j (2 <= 4) -> TROCA vetor(2) <-> vetor(4)
    VETOR: [7, 2, 1, 4, 8, 9]     i=3, j=3
    i <= j (3 <= 3):
      Avança i: 4 < 8 -> i=4; vetor(4)=8 < 8? não -> i=4
      Recua j:  8 < vetor(3)=4? não -> j=3
      i <= j? 4 <= 3 não -> não troca
    Partição terminou: i=4, j=3 -> recursão (0,3) e (4,4)

    QuickSort(0,3): i=0, j=3, pivô = vetor(1) = 2
      Avança i: vetor(0)=7 < 2? não -> i=0
      Recua j:  2 < vetor(3)=4? SIM -> j=2; 2 < vetor(2)=1? não -> j=2
      i <= j (0 <= 2) -> TROCA vetor(0) <-> vetor(2)
      VETOR: [1, 2, 7, 4, 8, 9]     i=1, j=1
      i <= j (1 <= 1):
        Avança i: vetor(1)=2 < 2? não -> i=1
        Recua j:  2 < vetor(1)=2? não -> j=1
        i <= j (1 <= 1) -> TROCA vetor(1) <-> vetor(1) (troca com ele mesmo)
        VETOR: [1, 2, 7, 4, 8, 9]     i=2, j=0
        i <= j? não -> sai
      Partição terminou: i=2, j=0 -> recursão (0,0) e (2,3)

      QuickSort(0,0): retorna
      QuickSort(2,3): i=2, j=3, pivô = vetor(2) = 7
        Avança i: vetor(2)=7 < 7? não -> i=2
        Recua j:  7 < vetor(3)=4? não -> j=3
        i <= j (2 <= 3) -> TROCA vetor(2) <-> vetor(3)
        VETOR: [1, 2, 4, 7, 8, 9]
        Partição terminou -> recursão (2,2) e (3,3) -> retornam

    QuickSort(4,4): retorna

  QuickSort(5,5): retorna

FIM: [1, 2, 4, 7, 8, 9]
```
