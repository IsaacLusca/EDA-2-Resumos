# Selection Sort — passo a passo

**Como funciona:** a cada iteração `i`, procura o **menor** elemento da parte não ordenada (`i` até `n-1`) e troca com a posição `i`.

**Fórmulas importantes:**
- `i` vai de `0` até `n-1` **no código do professor** (a última passada, `i = n-1`, não faz nada — o laço `j` nem roda); na **versão otimizada**, basta ir até `n-2`
- Em cada `i`: `index_min = i`
- `j` vai de `i+1` até `n-1`, testando: `V[j] < V[index_min]` (≡ `V[index_min] > V[j]`) → se verdadeiro, `index_min = j`
- No fim do laço `j`: se `index_min != i` → troca `V[i] <-> V[index_min]`
- A comparação é com o **menor encontrado até agora** (`V[index_min]`), e **não** sempre com `V[i]` — o `index_min` muda durante o `j`
- Comparações: sempre `n(n-1)/2`; trocas: no máximo `n-1`

---

## Exemplo 1 (do professor): `[5, 4, 1, 3, 2]`

```
ESTADO INICIAL: [5, 4, 1, 3, 2]

i=0: menor = 1 (posição 2) -> troca V[0]<->V[2] -> [1, 4, 5, 3, 2]
i=1: menor = 2 (posição 4) -> troca V[1]<->V[4] -> [1, 2, 5, 3, 4]
i=2: menor = 3 (posição 3) -> troca V[2]<->V[3] -> [1, 2, 3, 5, 4]
i=3: menor = 4 (posição 4) -> troca V[3]<->V[4] -> [1, 2, 3, 4, 5]
i=4: último elemento -> nada a fazer

FIM: [1, 2, 3, 4, 5]
```

## Exemplo 2: `[8, 3, 9, 1, 6]`

```
ESTADO INICIAL: [8, 3, 9, 1, 6]

i=0: menor = 1 (posição 3) -> troca V[0]<->V[3] -> [1, 3, 9, 8, 6]
i=1: menor = 3 (posição 1) -> sem troca          -> [1, 3, 9, 8, 6]
i=2: menor = 6 (posição 4) -> troca V[2]<->V[4] -> [1, 3, 6, 8, 9]
i=3: menor = 8 (posição 3) -> sem troca          -> [1, 3, 6, 8, 9]
i=4: último elemento -> nada a fazer

FIM: [1, 3, 6, 8, 9]
```
