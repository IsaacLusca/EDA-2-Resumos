# Prova 1 — exercícios resolvidos

> Reconstrução didática das duas questões da prova (mesmo formato e mesmas regras; os números são aproximados — a prova tinha ~11 chaves de 3 dígitos e um vetor de 16 elementos).
> Nomenclatura: o material chama esse esquema de **hashing fechado (com endereçamento aberto)**; na prova foi chamado de **"aberto"**. O que importa: elementos na própria tabela + rehash por **sondagem (+1)**.

---

# Questão 1 — Hashing estático aberto (sondagem linear)

**Enunciado reconstruído:**
- Tabela de **11 posições** (índices **0 a 10**);
- Função hash: **h(k) = (produto dos dígitos de k) mod 11** — ex.: `625 → 6 × 2 × 5 = 60; 60 % 11 = 5`;
- Colisão: **somar +1** e tentar de novo (dando a volta se chegar ao fim);
- Inserir as chaves: `518, 625, 234, 732, 416, 850, 127, 940, 361, 273, 584`;
- No final, **apagar a chave 518** — e explicar o que fazer com o buraco.

## Inserção (passo a passo)

```
Tabela vazia:
0:[]  1:[]  2:[]  3:[]  4:[]  5:[]  6:[]  7:[]  8:[]  9:[]  10:[]

518: 5×1×8 = 40 ;  40 % 11 = 7            -> posição 7
625: 6×2×5 = 60 ;  60 % 11 = 5            -> posição 5
234: 2×3×4 = 24 ;  24 % 11 = 2            -> posição 2
732: 7×3×2 = 42 ;  42 % 11 = 9            -> posição 9
416: 4×1×6 = 24 ;  24 % 11 = 2 -> OCUPADA (234)
     +1 -> posição 3                      -> posição 3
850: 8×5×0 = 0  ;   0 % 11 = 0            -> posição 0
127: 1×2×7 = 14 ;  14 % 11 = 3 -> OCUPADA (416)
     +1 -> posição 4                      -> posição 4
940: 9×4×0 = 0  ;   0 % 11 = 0 -> OCUPADA (850)
     +1 -> posição 1                      -> posição 1
361: 3×6×1 = 18 ;  18 % 11 = 7 -> OCUPADA (518)
     +1 -> posição 8                      -> posição 8
273: 2×7×3 = 42 ;  42 % 11 = 9 -> OCUPADA (732)
     +1 -> posição 10                     -> posição 10
584: 5×8×4 = 160; 160 % 11 = 6            -> posição 6
```

**Tabela final (0 a 10 preenchidas):**

```
0:850   1:940   2:234   3:416   4:127   5:625   6:584   7:518   8:361   9:732   10:273
```

## Apagar o 518 (a parte que dá dúvida)

O 518 está na **posição 7**. A pergunta é: o que colocar no lugar?

**❌ Errado — deixar a posição vazia de verdade (`[]`):**

```
7:[]  <- vazio real
```

Isso **quebra a busca** de outras chaves! Exemplo: o **361** foi para a posição **8** porque a 7 estava ocupada pelo 518. Ao buscar o 361, a busca começa na posição 7:

```
Busca 361: h(361)=7 -> posição 7 VAZIA -> "para, não encontrado"  ❌ (mas o 361 ESTÁ na 8!)
```

**✅ Correto — marcar como ESVAZIADA (lápide) e continuar a busca:**

```
7:[X]  <- "esvaziada": a busca continua passando por ela
```

```
Busca 361: 7:[X] (esvaziado, CONTINUA) -> 8:361 -> ENCONTRADO ✓
Busca 940: 0:850 -> +1 -> 1:940 -> ENCONTRADO ✓
```

Regras da lápide:
- **Busca:** continua (não para na posição esvaziada);
- **Inserção:** pode reutilizar a posição esvaziada.

## Resposta final

```
0:850   1:940   2:234   3:416   4:127   5:625   6:584   7:[X]   8:361   9:732   10:273
```

> Se você só escreveu `[]` na posição 7, o **conceito está quase certo** (a posição precisa ficar "livre"), mas o correto é marcar como **esvaziada/lápide** — se deixar vazio de verdade, buscas de chaves que "passaram por ali" (como o 361) falham.

---

# Questão 2 — Shell Sort com 16 elementos (resolução simplificada)

**Enunciado reconstruído:** ordenar um vetor de **16 elementos**, com a permissão do professor de **simplificar** (não fazer o traço comparação a comparação).

> O próprio slide de execução do professor usa esse formato: **vetor inicial + vetor após cada gap** (`h = 4, 2, 1` no exemplo dele) — sem mostrar as comparações internas.

## Como simplificar sem errar

1. **Gaps:** `n/2 → ...` = para n=16: **8, 4, 2, 1**.
2. Para cada gap `h`, forme os **subvetores** (posições `s, s+h, s+2h, ...`, começando em `s = 0..h-1`).
3. **Ordene cada subvetor** (é uma inserção dentro dele) — pode escrever **direto o subvetor já ordenado**.
4. Devolva os valores ordenados **nas mesmas posições** do subvetor e mostre o **vetor completo após o gap**.
5. Repita para os próximos gaps; em `h = 1` o vetor fica ordenado.

**O seu "swap em tudo" está certo?** Sim! Exemplo que você deu:

```
(0,2,4,6) = [4, 3, 6, 2] -> [2, 3, 4, 6]   ✓ válido
```

É exatamente o que a inserção faria dentro do subvetor. As duas únicas coisas que **não podem** faltar:
- os valores ordenados voltam para **as posições do subvetor** (2 na posição 0, 3 na 2, 4 na 4, 6 na 6);
- **mostrar o vetor completo depois de cada h** (é o que o professor cobra).

## Exemplo resolvido (valores ×10 para não confundir com índice)

```
Vetor inicial: [100, 20, 150, 60, 10, 130, 40, 110, 80, 160, 30, 140, 70, 120, 50, 90]
posições:         0   1    2   3   4    5   6    7   8    9  10   11  12   13  14  15

n=16 -> gaps: 8, 4, 2, 1
```

### Gap h = 8 (pares: (0,8), (1,9), ..., (7,15))

```
(0, 8): [100, 80]  -> [80, 100]
(1, 9): [20, 160]  -> [20, 160]
(2,10): [150, 30]  -> [30, 150]
(3,11): [60, 140]  -> [60, 140]
(4,12): [10, 70]   -> [10, 70]
(5,13): [130, 120] -> [120, 130]
(6,14): [40, 50]   -> [40, 50]
(7,15): [110, 90]  -> [90, 110]

VETOR APÓS h=8: [80, 20, 30, 60, 10, 120, 40, 90, 100, 160, 150, 140, 70, 130, 50, 110]
```

### Gap h = 4 (subvetores de 4 elementos)

```
(0,4,8,12)  : [80, 10, 100, 70]   -> [10, 70, 80, 100]
(1,5,9,13)  : [20, 120, 160, 130] -> [20, 120, 130, 160]
(2,6,10,14) : [30, 40, 150, 50]   -> [30, 40, 50, 150]
(3,7,11,15) : [60, 90, 140, 110]  -> [60, 90, 110, 140]

VETOR APÓS h=4: [10, 20, 30, 60, 70, 120, 40, 90, 80, 130, 50, 110, 100, 160, 150, 140]
```

### Gap h = 2 (subvetores de 8 elementos)

```
(0,2,4,6,8,10,12,14)   : [10, 30, 70, 40, 80, 50, 100, 150]  -> [10, 30, 40, 50, 70, 80, 100, 150]
(1,3,5,7,9,11,13,15)   : [20, 60, 120, 90, 130, 110, 160, 140] -> [20, 60, 90, 110, 120, 130, 140, 160]

VETOR APÓS h=2: [10, 20, 30, 60, 40, 90, 50, 110, 70, 120, 80, 130, 100, 140, 150, 160]
```

### Gap h = 1 (vetor inteiro — insertion final)

```
[10, 20, 30, 60, 40, 90, 50, 110, 70, 120, 80, 130, 100, 140, 150, 160]
-> [10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160]

FIM: [10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160]
```

> **Resumo do formato simplificado:** (1) gaps; (2) por gap, escreva os subvetores e cada um **já ordenado**; (3) mostre o **vetor após cada gap**; (4) no `h=1`, o vetor final ordenado. Tudo validado por simulação.
