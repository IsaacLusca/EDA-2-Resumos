# Busca por Interpolação — passo a passo

**Como funciona:** em vez de pegar o meio, **estima** a posição de `x` por **interpolação** entre os extremos:

```
meio = inf + (sup - inf) * ( (x - V[inf]) / (V[sup] - V[inf]) )
```

(usa a **parte inteira** do resultado; `inf` e `sup` são atualizados como na busca binária)

**Vetor (mesmo exemplo do professor, N = 8):** `[12, 25, 33, 37, 48, 57, 86, 92]`

**Fórmulas importantes:**
- **Mesmo esqueleto da binária:** `x == V[meio]` → achou; `x < V[meio]` → `sup = meio - 1`; `x > V[meio]` → `inf = meio + 1`; para quando `inf > sup`
- Única diferença: `meio = inf + (sup - inf) × ((x - V[inf]) / (V[sup] - V[inf]))` — **parte inteira**
- Se `x < V[inf]` → numerador negativo → a estimativa sai do intervalo → **x não existe** (conclui não encontrado)
- Simétrico: se `x > V[sup]` (fração > 1) → também não existe
- Complexidade: **O(log log n)** com chaves uniformes; degrada para ~**O(n)** com chaves aglomeradas

---

## Exemplo 1: buscar `57` (chaves uniformes — rápido)

```
inf=1, sup=8:
meio = 1 + (8-1) * ((57-12)/(92-12)) = 1 + 7 * (45/80) = 1 + 3,94 = 4 (parte inteira)
V[4] = 37;  57 > 37  ->  inf = 5

inf=5, sup=8:
meio = 5 + (8-5) * ((57-48)/(92-48)) = 5 + 3 * (9/44) = 5 + 0,61 = 5
V[5] = 48;  57 > 48  ->  inf = 6

inf=6, sup=8:
meio = 6 + (8-6) * ((57-57)/(92-57)) = 6 + 2 * 0 = 6
V[6] = 57  ->  ENCONTROU na posição 6

(3 comparações)
```

## Exemplo 2: buscar `33` (encontrado)

```
inf=1, sup=8:
meio = 1 + 7 * ((33-12)/80) = 1 + 7 * 0,2625 = 1 + 1,84 = 2
V[2] = 25;  33 > 25  ->  inf = 3

inf=3, sup=8:
meio = 3 + 5 * ((33-33)/(92-33)) = 3 + 5 * 0 = 3
V[3] = 33  ->  ENCONTROU na posição 3

(2 comparações)
```

## Exemplo 3: chaves AGLOMERADAS — degrada (buscar `16`)

Vetor com valores concentrados no início e um valor muito grande no fim: `[10, 11, 12, 13, 14, 15, 16, 1000]`

```
inf=1, sup=8:
meio = 1 + 7 * ((16-10)/(1000-10)) = 1 + 7 * 0,0061 = 1,04 -> 1
V[1] = 10;  16 > 10  ->  inf = 2

inf=2, sup=8:
meio = 2 + 6 * ((16-11)/(1000-11)) = 2,03 -> 2
V[2] = 11;  16 > 11  ->  inf = 3

inf=3, sup=8:  meio = 3,02 -> 3   V[3]=12 -> inf=4
inf=4, sup=8:  meio = 4,01 -> 4   V[4]=13 -> inf=5
inf=5, sup=8:  meio = 5,01 -> 5   V[5]=14 -> inf=6
inf=6, sup=8:  meio = 6,00 -> 6   V[6]=15 -> inf=7

inf=7, sup=8:
meio = 7 + 1 * ((16-16)/(1000-16)) = 7
V[7] = 16  ->  ENCONTROU na posição 7

(7 comparações — andou "de um em um", como a busca sequencial!)
```

> **Lição (é o que o professor destaca):** com chaves **uniformemente distribuídas** a interpolação é excelente (O(log log n)); com chaves **aglomeradas** (ex.: muitos nomes começando com "S") ela degrada e pode ficar tão ruim quanto a busca sequencial.

## Exemplo 4: chave MENOR que a faixa (`x < V[inf]`) — não existe

Vetor `[12, 25, 33, 37, 48, 57, 86, 92]`, buscar `10` (menor que o primeiro elemento):

```
inf=1, sup=8:
meio = 1 + (8-1) × ((10-12)/(92-12)) = 1 + 7 × (-2/80) = 1 - 0,175 = 0,825 -> parte inteira 0

meio = 0 -> FORA do intervalo [1, 8] -> 10 é menor que TODOS os elementos -> NÃO EXISTE
```

**Regra prática:** se `x < V[inf]` → numerador **negativo** → a estimativa "sai" do intervalo → conclua **não encontrado** (não continue comparando fora do vetor).
Simétrico: se `x > V[sup]` (ex.: buscar 99), a fração passa de 1 e a estimativa passa do `sup` → também não existe.
