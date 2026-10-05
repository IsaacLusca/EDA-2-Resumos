# Bucket Sort — passo a passo

**Como funciona:** distribui os elementos em **baldes** por faixa de valor; ordena **cada balde** individualmente; e **concatena** os baldes na ordem. Mostre a distribuição, a ordenação de cada balde e a concatenação final.

**Fórmulas importantes:**
- Balde de cada valor: `balde = valor / faixa` (no exemplo: `valor // 10` → balde 0-9, 10-19, ...)
- Depois: ordena cada balde (qualquer método) e **concatena na ordem dos baldes** (0 → último)
- Caso médio **O(n + k)** (dados uniformes, k baldes); pior caso **O(n²)** (tudo num balde só)
- Ótimo para **valores limitados** (ex.: idades)

---

## Exemplo 1 (do professor): `[29, 25, 3, 49, 9, 37, 21, 43]` (baldes de 0–9, 10–19, 20–29, 30–39, 40–49)

```
============ DISTRIBUIÇÃO ============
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
0-9:    [3, 9]              (já ordenado)
20-29:  [29, 25, 21]  ->  [21, 25, 29]
30-39:  [37]
40-49:  [49, 43]      ->  [43, 49]

============ CONCATENAÇÃO (baldes 0 -> 49) ============
[3, 9] + [21, 25, 29] + [37] + [43, 49]

FIM: [3, 9, 21, 25, 29, 37, 43, 49]
```

## Exemplo 2: `[17, 4, 38, 22, 9, 45, 31, 12]`

```
============ DISTRIBUIÇÃO ============
17 -> balde 10-19
 4 -> balde 0-9
38 -> balde 30-39
22 -> balde 20-29
 9 -> balde 0-9
45 -> balde 40-49
31 -> balde 30-39
12 -> balde 10-19

============ BALDES ============
0-9:    [4, 9]
10-19:  [17, 12]
20-29:  [22]
30-39:  [38, 31]
40-49:  [45]

============ ORDENA CADA BALDE ============
0-9:    [4, 9]              (já ordenado)
10-19:  [17, 12]      ->  [12, 17]
20-29:  [22]
30-39:  [38, 31]      ->  [31, 38]
40-49:  [45]

============ CONCATENAÇÃO ============
[4, 9] + [12, 17] + [22] + [31, 38] + [45]

FIM: [4, 9, 12, 17, 22, 31, 38, 45]
```
