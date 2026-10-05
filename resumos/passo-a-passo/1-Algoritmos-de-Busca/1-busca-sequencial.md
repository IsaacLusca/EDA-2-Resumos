# Busca Sequencial — passo a passo

**Como funciona:** percorre o vetor **registro por registro** comparando com a chave procurada, até encontrar (retorna a posição) ou chegar ao fim (não encontrado).

**Vetor do professor (N = 8):** `[12, 25, 33, 37, 48, 57, 86, 92]` (posições 1 a 8)

**Fórmulas importantes:**
- `i` percorre as posições na ordem; compara `V[i] == x`
- Achei → retorna a **posição**; cheguei ao fim → **-1** (não encontrado)
- **Tabela ordenada (parada antecipada):** se `V[i] > x`, **para** — x não existe adiante
- **Sentinela:** copia `x` na posição extra `V[n+1]`; laço com 1 condição (`V[i] != x`); no fim: `i <= n` → achou; `i = n+1` → não achou
- **Indexada:** tabela de índices com 1 entrada a cada `n/tam` elementos; acha o grupo (última chave ≤ x) e percorre **só ele**
- Comparações: achou na posição k → k; não achou → n

> **Perguntas do slide (respostas curtas):**
> - *"O que muda na busca sequencial em lista encadeada?"* — continua **O(n)**, nó a nó; sem acesso aleatório (não há como fazer busca binária); inserção/remoção ficam mais baratas.
> - *"Dificuldade do método"* (tabela ordenada) — **manter a tabela ordenada**: inserir/remover exige deslocar elementos (realocação).

---

## Exemplo 1: buscar `57` (encontrado)

```
V = [12, 25, 33, 37, 48, 57, 86, 92]
Procurando 57:

i=1: V[1]=12 == 57 ? não
i=2: V[2]=25 == 57 ? não
i=3: V[3]=33 == 57 ? não
i=4: V[4]=37 == 57 ? não
i=5: V[5]=48 == 57 ? não
i=6: V[6]=57 == 57 ? SIM -> ENCONTROU na posição 6

(6 comparações)
```

## Exemplo 2: buscar `40` (não encontrado)

```
V = [12, 25, 33, 37, 48, 57, 86, 92]
Procurando 40:

i=1: 12 == 40 ? não
i=2: 25 == 40 ? não
i=3: 33 == 40 ? não
i=4: 37 == 40 ? não
i=5: 48 == 40 ? não
i=6: 57 == 40 ? não
i=7: 86 == 40 ? não
i=8: 92 == 40 ? não
fim do vetor -> NÃO ENCONTRADO (-1)

(8 comparações — pior caso)
```

---

## Variante: tabela ORDENADA com parada antecipada

**Regra extra:** como o vetor está em ordem crescente, ao encontrar um elemento **maior** que a chave, pode **parar** (ela não existe mais adiante).

### Buscar `40` (não encontrado — para cedo)

```
i=1: 12 == 40 ? não;  12 > 40 ? não
i=2: 25 == 40 ? não;  25 > 40 ? não
i=3: 33 == 40 ? não;  33 > 40 ? não
i=4: 37 == 40 ? não;  37 > 40 ? não
i=5: 48 == 40 ? não;  48 > 40 ? SIM -> PARA! 40 não existe

(5 comparações em vez de 8)
```

### Buscar `86` (encontrado — a parada não atrapalha)

```
i=1..6: nenhum é 86 (e todos < 86)
i=7: 86 == 86 ? SIM -> ENCONTROU na posição 7

(7 comparações)
```

---

## Variante: com SENTINELA

**Regra:** coloca-se a própria chave procurada em uma **posição extra no fim** (sentinela). O laço então só precisa testar igualdade (não precisa testar o fim do vetor).

### Buscar `40` (não encontrado — para no sentinela)

```
V = [12, 25, 33, 37, 48, 57, 86, 92, 40]   <- o último 40 é o sentinela
Procurando 40:

i=1: 12 == 40 ? não
i=2: 25 == 40 ? não
...
i=8: 92 == 40 ? não
i=9: 40 == 40 ? SIM (é o SENTINELA!)
     i = 9 > 8 -> NÃO ENCONTRADO (a chave real não estava no vetor)

(9 comparações de igualdade, mas 1 condição por laço em vez de 2)
```

---

## Variante: busca sequencial INDEXADA

**Como montar o índice (regra do professor):** `n / tamanho-índice` elementos por grupo. Ex.: 8 elementos e índice de 4 entradas -> **2 elementos por grupo**.

```
Arquivo ordenado:  pos 1:12  pos 2:25 | pos 3:33  pos 4:37 | pos 5:48  pos 6:57 | pos 7:86  pos 8:92
Tabela de índices: [12 -> pos 1] [33 -> pos 3] [48 -> pos 5] [86 -> pos 7]
```

### Buscar `86`

```
1) Procura no índice a ÚLTIMA chave <= 86:
   12 <= 86 ? SIM
   33 <= 86 ? SIM
   48 <= 86 ? SIM
   86 <= 86 ? SIM -> grupo começa na posição 7

2) Percorre o grupo a partir da posição 7:
   V[7]=86 == 86 ? SIM -> ENCONTROU na posição 7

(4 comparações no índice + 1 no grupo; a busca NÃO precisou passar pelo começo do arquivo)
```

> **Escala:** no exemplo do professor (1.000 elementos, índice de 10), cada entrada do índice cobre **100 elementos** — a busca começa direto no grupo certo, sem acessar os registros anteriores.
