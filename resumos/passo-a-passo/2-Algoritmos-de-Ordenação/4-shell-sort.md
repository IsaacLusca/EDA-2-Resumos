# Shell Sort — passo a passo

**Como funciona:** é um Insertion Sort com **gaps** (saltos): em cada passagem, ordena por inserção os subvetores formados pelos elementos que distam `h` posições. O gap começa em `n/2` e **vai dividindo por 2** até `h = 1`. Mostre o vetor após cada valor de `h`.

> **Formato do slide (execução):** o material do professor mostra a execução **simplificada** — uma tabela com o **vetor inicial e o vetor após cada gap** (ex.: `h = 4, 2, 1`), sem detalhar as comparações internas. Os traços abaixo detalham mais (para entender a mecânica), mas o formato do slide basta na prova.

**Fórmulas importantes (mapeando o código):**
- **Gaps:** `h = n/2`, depois `h = h/2`, até `h = 1` (ex.: n=8 → h = 4, 2, 1)
- **Subvetores:** para um gap `h`, os grupos são as posições que distam `h` entre si:
  - começando em 0 → `(0, h, 2h, ...)`
  - começando em 1 → `(1, 1+h, 1+2h, ...)`
  - ... até começar em `h-1`
- **Quem é quem** (dentro de cada `h`): `i` vai de `h` até `n-1` — começa em `h` porque as posições `0..h-1` são o **primeiro** elemento de cada subvetor (a "cabeça" da cadeia, sozinha já ordenada) e não têm vizinho à esquerda para comparar; é o mesmo motivo do `i=1` no Insertion Sort (quando `h=1`, vira exatamente `i=1`). A **chave da vez** é `c = V[i]`; `j = i` é o "dedo" que anda para trás
- **Movimento:** enquanto `j >= h` **e** `V[j-h] > c`: `V[j] = V[j-h]` (o maior "pula" `h` casas para a direita) e `j = j - h`
- **Inserção:** quando o laço para, `V[j] = c` (a chave entra no lugar certo do subvetor)

> **Convenção do traço:** `i`, `j` e números dentro de `V[...]` são **índices** (posição); `c` e números depois do `=` são **valores**. Nestes exemplos os valores foram multiplicados por 10 (`4 → 40`, `7 → 70`, ...) só para nunca se confundirem com os índices (0–7) — a ordenação é idêntica.

---

## Exemplo 1 (do professor): `[40, 70, 20, 60, 50, 10, 80, 30]` (gaps 4, 2, 1)

```
ESTADO INICIAL: [40, 70, 20, 60, 50, 10, 80, 30]
posições:         0   1   2   3   4   5   6   7

============ h = 4 ============
Subvetores: (0,4)=[40,50] | (1,5)=[70,10] | (2,6)=[20,80] | (3,7)=[60,30]

i=4: c=50;  V[0]=40 > 50? não -> nada
i=5: c=10;  V[1]=70 > 10? SIM -> V[5]=70, j=1;  j>=4? não -> V[1]=10
i=6: c=80;  V[2]=20 > 80? não -> nada
i=7: c=30;  V[3]=60 > 30? SIM -> V[7]=60, j=3;  j>=4? não -> V[3]=30

VETOR APÓS h=4: [40, 10, 20, 30, 50, 70, 80, 60]
(subvetores ordenados: (0,4)=[40,50] | (1,5)=[10,70] | (2,6)=[20,80] | (3,7)=[30,60])

============ h = 2 ============
Subvetores: (0,2,4,6)=[40,20,50,80] | (1,3,5,7)=[10,30,70,60]

i=2: c=20;  V[0]=40 > 20? SIM -> V[2]=40, j=0;  j>=2? não -> V[0]=20
i=3: c=30;  V[1]=10 > 30? não -> nada
i=4: c=50;  V[2]=40 > 50? não -> nada
i=5: c=70;  V[3]=30 > 70? não -> nada
i=6: c=80;  V[4]=50 > 80? não -> nada
i=7: c=60;  V[5]=70 > 60? SIM -> V[7]=70, j=5;  j>=2? sim;  V[3]=30 > 60? não -> V[5]=60

VETOR APÓS h=2: [20, 10, 40, 30, 50, 60, 80, 70]
(subvetores ordenados: (0,2,4,6)=[20,40,50,80] | (1,3,5,7)=[10,30,60,70])

============ h = 1 ============
i=1: c=10;  V[0]=20 > 10? SIM -> V[1]=20, j=0;  j>=1? não -> V[0]=10          -> [10, 20, 40, 30, 50, 60, 80, 70]
i=2: c=40;  V[1]=20 > 40? não -> nada
i=3: c=30;  V[2]=40 > 30? SIM -> V[3]=40, j=2;  j>=1? sim;  V[1]=20 > 30? não -> V[2]=30  -> [10, 20, 30, 40, 50, 60, 80, 70]
i=4: c=50;  V[3]=40 > 50? não
i=5: c=60;  V[4]=50 > 60? não
i=6: c=80;  V[5]=60 > 80? não
i=7: c=70;  V[6]=80 > 70? SIM -> V[7]=80, j=6;  j>=1? sim;  V[5]=60 > 70? não -> V[6]=70  -> [10, 20, 30, 40, 50, 60, 70, 80]

FIM: [10, 20, 30, 40, 50, 60, 70, 80]
```

## Exemplo 2: `[90, 80, 30, 70, 50, 60, 40, 10]` (gaps 4, 2, 1)

```
ESTADO INICIAL: [90, 80, 30, 70, 50, 60, 40, 10]
posições:         0   1   2   3   4   5   6   7

============ h = 4 ============
Subvetores: (0,4)=[90,50] | (1,5)=[80,60] | (2,6)=[30,40] | (3,7)=[70,10]

i=4: c=50;  V[0]=90 > 50? SIM -> V[4]=90, j=0;  j>=4? não -> V[0]=50
i=5: c=60;  V[1]=80 > 60? SIM -> V[5]=80, j=1;  j>=4? não -> V[1]=60
i=6: c=40;  V[2]=30 > 40? não -> nada
i=7: c=10;  V[3]=70 > 10? SIM -> V[7]=70, j=3;  j>=4? não -> V[3]=10

VETOR APÓS h=4: [50, 60, 30, 10, 90, 80, 40, 70]
(subvetores ordenados: (0,4)=[50,90] | (1,5)=[60,80] | (2,6)=[30,40] | (3,7)=[10,70])

============ h = 2 ============
Subvetores: (0,2,4,6)=[50,30,90,40] | (1,3,5,7)=[60,10,80,70]

i=2: c=30;  V[0]=50 > 30? SIM -> V[2]=50, j=0;  j>=2? não -> V[0]=30
i=3: c=10;  V[1]=60 > 10? SIM -> V[3]=60, j=1;  j>=2? não -> V[1]=10
i=4: c=90;  V[2]=50 > 90? não -> nada
i=5: c=80;  V[3]=60 > 80? não -> nada
i=6: c=40;  V[4]=90 > 40? SIM -> V[6]=90, j=4;  j>=2? sim;  V[2]=50 > 40? SIM -> V[4]=50, j=2;  j>=2? sim;  V[0]=30 > 40? não -> V[2]=40
i=7: c=70;  V[5]=80 > 70? SIM -> V[7]=80, j=5;  j>=2? sim;  V[3]=60 > 70? não -> V[5]=70

VETOR APÓS h=2: [30, 10, 40, 60, 50, 70, 90, 80]
(subvetores ordenados: (0,2,4,6)=[30,40,50,90] | (1,3,5,7)=[10,60,70,80])

============ h = 1 ============
i=1: c=10;  V[0]=30 > 10? SIM -> V[1]=30, j=0;  j>=1? não -> V[0]=10          -> [10, 30, 40, 60, 50, 70, 90, 80]
i=2: c=40;  V[1]=30 > 40? não -> nada
i=3: c=60;  V[2]=40 > 60? não -> nada
i=4: c=50;  V[3]=60 > 50? SIM -> V[4]=60, j=3;  j>=1? sim;  V[2]=40 > 50? não -> V[3]=50  -> [10, 30, 40, 50, 60, 70, 90, 80]
i=5: c=70;  V[4]=60 > 70? não
i=6: c=90;  V[5]=70 > 90? não
i=7: c=80;  V[6]=90 > 80? SIM -> V[7]=90, j=6;  j>=1? sim;  V[5]=70 > 80? não -> V[6]=80  -> [10, 30, 40, 50, 60, 70, 80, 90]

FIM: [10, 30, 40, 50, 60, 70, 80, 90]
```

## Exemplo 3 (n ÍMPAR = 7): `[90, 10, 50, 70, 20, 80, 30]` (gaps 3, 1)

```
ESTADO INICIAL: [90, 10, 50, 70, 20, 80, 30]
posições:         0   1   2   3   4   5   6

(n ímpar: h = n/2 = 7/2 = 3 na divisão inteira (trunca); depois h = 3/2 = 1)

============ h = 3 ============
Subvetores (salta de h=3):
  s=0: 0 -> 3 -> 6 -> 9 (não existe)   -> (0, 3, 6)   valores: [90, 70, 30]
  s=1: 1 -> 4 -> 7 (não existe)        -> (1, 4)      valores: [10, 20]
  s=2: 2 -> 5 -> 8 (não existe)        -> (2, 5)      valores: [50, 80]
  (só se começa de 0 até h-1 = 2; os tamanhos dos subvetores são diferentes)

i=3: c=70;  V[0]=90 > 70? SIM -> V[3]=90, j=0;  j>=3? não -> V[0]=70
i=4: c=20;  V[1]=10 > 20? não -> nada
i=5: c=80;  V[2]=50 > 80? não -> nada
i=6: c=30;  V[3]=90 > 30? SIM -> V[6]=90, j=3;  j>=3? sim;  V[0]=70 > 30? SIM -> V[3]=70, j=0;  j>=3? não -> V[0]=30

VETOR APÓS h=3: [30, 10, 50, 70, 20, 80, 90]
(subvetores ordenados: (0,3,6)=[30,70,90] | (1,4)=[10,20] | (2,5)=[50,80])

============ h = 1 ============
i=1: c=10;  V[0]=30 > 10? SIM -> V[1]=30, j=0;  j>=1? não -> V[0]=10          -> [10, 30, 50, 70, 20, 80, 90]
i=2: c=50;  V[1]=30 > 50? não -> nada
i=3: c=70;  V[2]=50 > 70? não -> nada
i=4: c=20;  V[3]=70 > 20? SIM -> V[4]=70, j=3;  j>=1? sim;  V[2]=50 > 20? SIM -> V[3]=50, j=2;  j>=1? sim;  V[1]=30 > 20? SIM -> V[2]=30, j=1;  j>=1? sim;  V[0]=10 > 20? não -> V[1]=20  -> [10, 20, 30, 50, 70, 80, 90]
i=5: c=80;  V[4]=70 > 80? não
i=6: c=90;  V[5]=80 > 90? não

FIM: [10, 20, 30, 50, 70, 80, 90]
```

> **Resumo do que anotar na prova:** (1) escreva os **subvetores** de cada `h`; (2) para cada `i` (de `h` até `n-1`), anote `c = V[i]` e as comparações com `V[j-h]`, deslocando de `h` em `h`; (3) escreva o vetor após cada `h`.
