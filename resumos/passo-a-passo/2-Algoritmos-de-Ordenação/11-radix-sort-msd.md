# Radix Sort MSD — passo a passo

**Como funciona (MSD = Most Significant Digit):** ordena pelo **dígito mais significativo** primeiro (como ordenar nomes pela primeira letra); cada balde é **ordenado recursivamente** pelo próximo dígito; no fim, **concatena** os baldes na ordem 0..9. Cada nível mostra os baldes; a recursão só desce quando um balde tem 2+ elementos.

**Fórmulas importantes:**
- Começa pelo dígito **mais significativo**: distribui em baldes 0–9 e **ordena cada balde recursivamente** pelo dígito seguinte; concatena 0 → 9
- Para a recursão quando o balde tem **≤ 1 elemento** (ou acabaram os dígitos)
- Tempo **O(d(n + k))**; **não exige** ordenação estável

---

## Exemplo 1: `[170, 45, 75, 90, 802, 24, 2, 66]` (alinhado: 170, 045, 075, 090, 802, 024, 002, 066)

```
============ NÍVEL 1 — CENTENAS ============
170 -> 1     045 -> 0     075 -> 0     090 -> 0
802 -> 8     024 -> 0     002 -> 0     066 -> 0

Baldes: 0:[45, 75, 90, 24, 2, 66]  1:[170]  8:[802]

--- recursão no balde 0 (DEZENAS) ---
45 -> 4     75 -> 7     90 -> 9     24 -> 2     2 -> 0     66 -> 6
Baldes: 0:[2]  2:[24]  4:[45]  6:[66]  7:[75]  9:[90]
Concatenação: [2, 24, 45, 66, 75, 90]
(cada sub-balde tem 1 elemento -> a recursão para)

--- balde 1: [170] -> 1 elemento -> para ---
--- balde 8: [802] -> 1 elemento -> para ---

============ CONCATENAÇÃO FINAL (0..9) ============
[2, 24, 45, 66, 75, 90] + [170] + [802]

FIM: [2, 24, 45, 66, 75, 90, 170, 802]
```

## Exemplo 2 (do professor): `[329, 457, 657, 839, 436, 720, 355]`

```
============ NÍVEL 1 — CENTENAS ============
329 -> 3     457 -> 4     657 -> 6     839 -> 8
436 -> 4     720 -> 7     355 -> 3

Baldes: 3:[329, 355]  4:[457, 436]  6:[657]  7:[720]  8:[839]

--- recursão no balde 3 (DEZENAS) ---
329 -> 2     355 -> 5
Baldes: 2:[329]  5:[355]
Concatenação: [329, 355]

--- recursão no balde 4 (DEZENAS) ---
457 -> 5     436 -> 3
Baldes: 3:[436]  5:[457]
Concatenação: [436, 457]

--- baldes 6, 7 e 8: 1 elemento cada -> param ---

============ CONCATENAÇÃO FINAL (0..9) ============
[329, 355] + [436, 457] + [657] + [720] + [839]

FIM: [329, 355, 436, 457, 657, 720, 839]
```

> **Repare:** no exemplo 2 o MSD resolveu com **centenas e dezenas** (nem precisou chegar às unidades), enquanto o LSD usaria as 3 passagens completas. O preço é a recursão.
