# Radix Sort (LSD e MSD)

> **Fonte:** `Radix Sort.zip` — artigo "Radix Sort" (baseado em CLR/Cormen) para o **LSD**. A seção de **MSD** (item 2.11 do plano) é **complementar** (literatura clássica), pois não há material do professor em `material-base/`.
> **Escopo:** Radix Sort LSD (item 2.10) e Radix Sort MSD (item 2.11).
> **Dica de prova:** mostre **uma passagem/nível por dígito**, com os "baldes" de 0 a 9 e a lista após cada coleta/concatenação — os traços completos estão abaixo.

---

# 1. Ideia do algoritmo

- O Radix Sort é um método que muitos usam **intuitivamente ao alfabetizar uma grande lista de nomes** (nesse caso, a "raiz"/radix é 26 — as 26 letras do alfabeto);
  - Especificamente: a lista é ordenada pela **primeira letra**, formando **26 classes**;
- Intuitivamente, alguém pensaria em ordenar pelos dígitos **mais significativos**. Mas o Radix Sort faz o **contrário**: ordena pelos **dígitos menos significativos primeiro**;
- Funcionamento:
  1. Na **primeira passagem**, todos os números são ordenados pelo **dígito menos significativo** e combinados em um vetor;
  2. Na **segunda passagem**, os números são ordenados pelo **segundo dígito menos significativo**, e assim por diante;
  3. Após `d` passagens (d = número de dígitos), o vetor está ordenado.

> **Por que funciona?** Como cada passagem usa uma ordenação **estável**, a ordem estabelecida pelos dígitos menos significativos é **preservada** quando os dígitos mais significativos são processados.

![Cartões perfurados — máquina classificadora (contexto histórico)](img/radix-punch-card-sorter.jpg)
![Cartão perfurado](img/radix-punch-card.png)

## 1.1 Exemplo do material (7 números de 3 dígitos)

```
ENTRADA:    [329, 457, 657, 839, 436, 720, 355]

1ª passagem (dígito das UNIDADES):
  329 -> balde 9     457 -> balde 7     657 -> balde 7     839 -> balde 9
  436 -> balde 6     720 -> balde 0     355 -> balde 5
  Baldes: 0:[720] 5:[355] 6:[436] 7:[457,657] 9:[329,839]
  Lista: [720, 355, 436, 457, 657, 329, 839]

2ª passagem (dígito das DEZENAS):
  720 -> balde 2     355 -> balde 5     436 -> balde 3     457 -> balde 5
  657 -> balde 5     329 -> balde 2     839 -> balde 3
  Baldes: 2:[720,329] 3:[436,839] 5:[355,457,657]
  Lista: [720, 329, 436, 839, 355, 457, 657]

3ª passagem (dígito das CENTENAS):
  720 -> balde 7     329 -> balde 3     436 -> balde 4     839 -> balde 8
  355 -> balde 3     457 -> balde 4     657 -> balde 6
  Baldes: 3:[329,355] 4:[436,457] 6:[657] 7:[720] 8:[839]
  Lista: [329, 355, 436, 457, 657, 720, 839]  <- ORDENADO
```

## 1.2 Passo a passo completo (formato de prova)

```
ESTADO INICIAL: [329, 457, 657, 839, 436, 720, 355]

============ 1ª PASSAGEM — dígito 1 (unidades) ============
329: dígito 9
457: dígito 7
657: dígito 7
839: dígito 9
436: dígito 6
720: dígito 0
355: dígito 5

Distribuição nos baldes 0..9 (na ordem de leitura):
balde 0: 720
balde 1: -
balde 2: -
balde 3: -
balde 4: -
balde 5: 355
balde 6: 436
balde 7: 457, 657
balde 8: -
balde 9: 329, 839

Coleta (0 -> 9): [720, 355, 436, 457, 657, 329, 839]

============ 2ª PASSAGEM — dígito 2 (dezenas) ============
720: dígito 2
355: dígito 5
436: dígito 3
457: dígito 5
657: dígito 5
329: dígito 2
839: dígito 3

Distribuição:
balde 2: 720, 329
balde 3: 436, 839
balde 5: 355, 457, 657

Coleta (0 -> 9): [720, 329, 436, 839, 355, 457, 657]

============ 3ª PASSAGEM — dígito 3 (centenas) ============
720: dígito 7
329: dígito 3
436: dígito 4
839: dígito 8
355: dígito 3
457: dígito 4
657: dígito 6

Distribuição:
balde 3: 329, 355
balde 4: 436, 457
balde 6: 657
balde 7: 720
balde 8: 839

Coleta (0 -> 9): [329, 355, 436, 457, 657, 720, 839]

FIM: [329, 355, 436, 457, 657, 720, 839] (ordenado)
```

> **Repare:** em cada passagem, a **ordem relativa dentro de cada balde** é a ordem em que os elementos apareceram na lista anterior — isso é o que garante o funcionamento (ordenação estável).

---

# 2. Pseudocódigo (do material)

O código assume que cada elemento do vetor `A` de `n` elementos tem `d` dígitos, onde o **dígito 1 é o de menor ordem** (menos significativo) e o **dígito `d` é o de maior ordem** (mais significativo):

```
RADIX_SORT(A, d)
    for i <- 1 to d do
        use a stable sort to sort A on digit i
        // counting sort will do the job
```

> **Ponto-chave:** a ordenação intermediária usada em cada passagem **precisa ser estável** — o Counting Sort (aula anterior) faz o trabalho.

---

# 3. Análise

- O tempo de execução **depende da ordenação estável** usada como algoritmo intermediário;
- Quando cada dígito está no intervalo de **1 a `k`** e `k` não é grande demais, o **Counting Sort é a escolha óbvia**:
  - Cada passagem sobre os `n` números de `d` dígitos custa **O(n + k)**;
  - São **d passagens** → tempo total **O(d(n + k))** = **O(dn + kd)**;
- Quando **`d` é constante** e **`k = O(n)`**, o Radix Sort roda em **tempo linear O(n)**.

| Aspecto | Valor |
|---|---|
| Tempo | **O(d(n + k))** — com Counting Sort nas passagens |
| Caso linear | **O(n)** quando `d` constante e `k = O(n)` |
| Espaço extra | O(n + k) (vetores auxiliares do counting sort) |
| Estabilidade | **Estável** (se a ordenação intermediária for estável) |
| Observação | Assim como o Counting Sort, **não é um algoritmo de comparação** |

## Exercício para fixar

**Ideia:** Trace à mão o Radix Sort (LSD) no vetor `[170, 45, 75, 90, 802, 24, 2, 66]`, mostrando **cada passagem** (unidades, dezenas, centenas) com a distribuição nos baldes 0–9 e a lista após cada coleta. Depois (opcional) implemente no diretório abaixo usando Counting Sort como ordenação estável de cada dígito. Verifique por que a ordenação intermediária **precisa ser estável**.

**Onde escrever o código:** `resumos/codigo/exercicio-18-radix-sort/`

---

# 4. Radix Sort MSD (Most Significant Digit)

> **Observação:** esta seção é **complementar** — o item 2.11 (Radix Sort MSD) consta no plano de ensino, mas **não há material do professor** em `material-base/` sobre ele. O conteúdo abaixo segue a literatura clássica (CLR/Sedgewick) e será revisado se os slides forem disponibilizados.

## 4.1 Ideia do algoritmo

- O MSD ordena pelos **dígitos mais significativos primeiro** — ao contrário do LSD;
- Funciona como uma **ordenação alfabética de verdade**:
  1. Agrupa os elementos pela **primeira letra/dígito** (a classe mais significativa);
  2. **Ordena recursivamente dentro de cada grupo** usando o próximo dígito;
  3. Repete até o último dígito;
- Cada nível da recursão **particiona** os elementos em baldes (0–9, para decimal), e cada balde é ordenado **independentemente** pelos dígitos restantes;
- Depois de ordenar cada balde, os baldes são **concatenados na ordem 0..9** (os elementos de baldes diferentes já estão na ordem correta — o balde 3, por exemplo, nunca pode conter algo maior que o balde 4).

## 4.2 Passo a passo completo (exemplo)

Vetor de entrada (N = 8): `[170, 45, 75, 90, 802, 24, 2, 66]`
(para visualizar os dígitos, alinhamos com zeros à esquerda: `170, 045, 075, 090, 802, 024, 002, 066`)

```
============ NÍVEL 1 — dígito das CENTENAS (mais significativo) ============
170 -> balde 1      045 -> balde 0      075 -> balde 0      090 -> balde 0
802 -> balde 8      024 -> balde 0      002 -> balde 0      066 -> balde 0

Baldes:
  balde 0: [045, 075, 090, 024, 002, 066]
  balde 1: [170]
  balde 8: [802]

--- recursão no balde 0 (pelo dígito das DEZENAS) ---
045 -> balde 4      075 -> balde 7      090 -> balde 9
024 -> balde 2      002 -> balde 0      066 -> balde 6

Baldes do nível 2 (balde 0):
  balde 0: [002]
  balde 2: [024]
  balde 4: [045]
  balde 6: [066]
  balde 7: [075]
  balde 9: [090]
Concatenação: [002, 024, 045, 066, 075, 090]
(cada sub-balde tem 1 elemento -> a recursão nas unidades não altera nada)

--- recursão no balde 1 (DEZENAS) ---
170 -> dígito 7 -> sozinho -> [170]

--- recursão no balde 8 (DEZENAS) ---
802 -> dígito 0 -> sozinho -> [802]

============ CONCATENAÇÃO DOS BALDES (0..9) ============
[002, 024, 045, 066, 075, 090] + [170] + [802]
FIM: [2, 24, 45, 66, 75, 90, 170, 802] (ordenado)
```

> **Exemplo de recursão mais profunda:** se houvesse `045` e `042` juntos no balde das dezenas 4, a recursão desceria para as **unidades**: `042` → balde 2 e `045` → balde 5 → concatenação `[042, 045]`.

## 4.3 Pseudocódigo (didático)

```
MSD_RADIX_SORT(A, d)
    // d = posição do dígito atual (começa no mais significativo)
    se (tamanho de A <= 1) ou (d < 1) entao retorna
    distribui os elementos de A em baldes 0..9 de acordo com o dígito d
    para cada balde b (de 0 a 9) faca
        MSD_RADIX_SORT(balde b, d - 1)
    concatena os baldes na ordem 0..9 (resultado volta em A)
```

- No exemplo acima, a primeira chamada é `MSD_RADIX_SORT(A, 3)` (centenas); depois `MSD_RADIX_SORT(balde, 2)` (dezenas); depois `MSD_RADIX_SORT(balde, 1)` (unidades).

## 4.4 Análise

| Aspecto | Valor |
|---|---|
| Tempo | **O(d(n + k))** — mesma ordem do LSD (k = 10 para decimal); cada nível processa os n elementos |
| Espaço extra | O(n + k) por nível (baldes) + O(d) de recursão |
| Estabilidade | **Pode ser estável** (se a distribuição em baldes for estável); **não é obrigatória** para a correção (diferente do LSD) |
| Observação | Também **não é um algoritmo de comparação** |

- **Vantagens:**
  - Lida naturalmente com **chaves de tamanhos diferentes** (ex.: strings de tamanhos variados — não precisa preencher com zeros);
  - **Para cedo** quando os prefixos já distinguem os elementos (se um balde tem 1 elemento, nem desce mais);
  - **Não exige** ordenação intermediária estável;
- **Desvantagens:**
  - **Recursão** e gerenciamento de baldes (mais complexo que o LSD);
  - Muitas chamadas recursivas para baldes pequenos (overhead);
  - O **LSD** costuma ser mais simples e previsível para chaves de tamanho fixo.

## 4.5 MSD vs. LSD (comparativo)

| | **LSD** | **MSD** |
|---|---|---|
| Ordem dos dígitos | menos significativo → mais significativo | mais significativo → menos significativo |
| Estrutura | **iterativo** (d passagens) | **recursivo** (particiona em baldes) |
| Ordenação intermediária | **precisa ser estável** | não precisa (mas pode ser) |
| Chaves de tamanhos variados | difícil (exige alinhamento/padding) | **natural** (strings, por exemplo) |
| Uso típico | números de tamanho fixo | strings / chaves variáveis |
| Complexidade | O(d(n + k)) | O(d(n + k)) |

> **Repare no exemplo:** o MSD chegou ao resultado ordenado usando **centenas → dezenas** (nem precisou descer às unidades na maioria dos casos), enquanto o LSD usaria as 3 passagens completas. Em compensação, o MSD tem o custo da recursão.

## Exercício para fixar

**Ideia:** Trace à mão o **Radix Sort MSD** no vetor `[329, 457, 657, 839, 436, 720, 355]` (o **mesmo exemplo do LSD**), mostrando cada nível de baldes e a concatenação — depois compare com o traço do LSD e responda: os dois chegam ao mesmo resultado? Quantos níveis o MSD precisou? Depois (opcional) implemente no diretório abaixo e imprima os baldes de cada nível.

**Onde escrever o código:** `resumos/codigo/exercicio-21-radix-sort-msd/`
