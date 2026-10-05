# Radix Sort LSD — passo a passo

**Como funciona (LSD = Least Significant Digit):** ordena primeiro pelo **dígito menos significativo** (unidades), depois dezenas, centenas... Cada passagem usa uma ordenação **estável** (os baldes preservam a ordem de entrada). Mostre os **baldes** e a **lista após cada coleta**.

**Fórmulas importantes:**
- Para `d` = 1 até o nº de dígitos (do **menos** significativo ao mais): distribui em **baldes 0–9** pelo dígito `d` e **coleta na ordem 0 → 9**
- A passagem tem de ser **estável** (senão a ordem conquistada nos dígitos anteriores se perde)
- Tempo **O(d(n + k))**; **estável**; não é ordenação por comparação

---

## Exemplo 1 (do professor): `[329, 457, 657, 839, 436, 720, 355]`

```
============ 1ª PASSAGEM — dígito das UNIDADES ============
329 -> balde 9      457 -> balde 7      657 -> balde 7      839 -> balde 9
436 -> balde 6      720 -> balde 0      355 -> balde 5

Baldes: 0:[720]  5:[355]  6:[436]  7:[457, 657]  9:[329, 839]

Coleta (0 -> 9): [720, 355, 436, 457, 657, 329, 839]

============ 2ª PASSAGEM — dígito das DEZENAS ============
720 -> balde 2      355 -> balde 5      436 -> balde 3      457 -> balde 5
657 -> balde 5      329 -> balde 2      839 -> balde 3

Baldes: 2:[720, 329]  3:[436, 839]  5:[355, 457, 657]

Coleta (0 -> 9): [720, 329, 436, 839, 355, 457, 657]

============ 3ª PASSAGEM — dígito das CENTENAS ============
720 -> balde 7      329 -> balde 3      436 -> balde 4      839 -> balde 8
355 -> balde 3      457 -> balde 4      657 -> balde 6

Baldes: 3:[329, 355]  4:[436, 457]  6:[657]  7:[720]  8:[839]

Coleta (0 -> 9): [329, 355, 436, 457, 657, 720, 839]

FIM: [329, 355, 436, 457, 657, 720, 839]
```

## Exemplo 2: `[170, 45, 75, 90, 802, 24, 2, 66]`

```
============ 1ª PASSAGEM — UNIDADES ============
170 -> 0     90 -> 0     802 -> 2     2 -> 2     24 -> 4     45 -> 5
75 -> 5      66 -> 6

Baldes: 0:[170, 90]  2:[802, 2]  4:[24]  5:[45, 75]  6:[66]

Coleta: [170, 90, 802, 2, 24, 45, 75, 66]

============ 2ª PASSAGEM — DEZENAS ============
170 -> 7     90 -> 9     802 -> 0     2 -> 0     24 -> 2     45 -> 4
75 -> 7      66 -> 6

Baldes: 0:[802, 2]  2:[24]  4:[45]  6:[66]  7:[170, 75]  9:[90]

Coleta: [802, 2, 24, 45, 66, 170, 75, 90]

============ 3ª PASSAGEM — CENTENAS ============
802 -> 8     2 -> 0     24 -> 0     45 -> 0     66 -> 0     170 -> 1
75 -> 0      90 -> 0

Baldes: 0:[2, 24, 45, 66, 75, 90]  1:[170]  8:[802]

Coleta: [2, 24, 45, 66, 75, 90, 170, 802]

FIM: [2, 24, 45, 66, 75, 90, 170, 802]
```
