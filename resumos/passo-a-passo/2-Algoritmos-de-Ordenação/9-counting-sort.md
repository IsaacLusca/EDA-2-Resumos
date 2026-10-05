# Counting Sort — passo a passo

**Como funciona:** (1) **conta** quantas vezes cada valor aparece (`C`); (2) **soma acumulada** em `C` (quantos elementos são ≤ i); (3) **posiciona** os elementos de **trás para frente** (`j = n até 1`), colocando cada um em `B[C[valor]]` e decrementando o contador. Mostre `C` e `B` a cada etapa.

**Fórmulas importantes:**
- (1) Contagem: `C[V[j]]++` para todo j; (2) Acumulada: `C[i] += C[i-1]` (agora `C[i]` = quantos elementos são ≤ i)
- (3) Posicionar de **trás para frente** (`j = n..1`): `B[C[V[j]]] = V[j]`; `C[V[j]]--`
- Tempo **O(n + k)**; **não é** ordenação por comparação
- **Estável** — por processar de trás para frente; se fosse `j = 1..n`, os iguais sairiam em ordem invertida (**perde a estabilidade**)

---

## Exemplo 1 (do professor): `A = [3, 6, 4, 1, 3, 4, 1, 4]`, `k = 6`

```
============ ETAPA 1: CONTAGEM (j = 1..8) ============
j=1: A[1]=3 -> C[3]++  ->  C = [0, 0, 1, 0, 0, 0]
j=2: A[2]=6 -> C[6]++  ->  C = [0, 0, 1, 0, 0, 1]
j=3: A[3]=4 -> C[4]++  ->  C = [0, 0, 1, 1, 0, 1]
j=4: A[4]=1 -> C[1]++  ->  C = [1, 0, 1, 1, 0, 1]
j=5: A[5]=3 -> C[3]++  ->  C = [1, 0, 2, 1, 0, 1]
j=6: A[6]=4 -> C[4]++  ->  C = [1, 0, 2, 2, 0, 1]
j=7: A[7]=1 -> C[1]++  ->  C = [2, 0, 2, 2, 0, 1]
j=8: A[8]=4 -> C[4]++  ->  C = [2, 0, 2, 3, 0, 1]
C = [2, 0, 2, 3, 0, 1]   (dois 1s, zero 2s, dois 3s, três 4s, zero 5s, um 6)

============ ETAPA 2: SOMA ACUMULADA (i = 2..6) ============
i=2: C[2] = 0+2 = 2  ->  C = [2, 2, 2, 3, 0, 1]
i=3: C[3] = 2+2 = 4  ->  C = [2, 2, 4, 3, 0, 1]
i=4: C[4] = 3+4 = 7  ->  C = [2, 2, 4, 7, 0, 1]
i=5: C[5] = 0+7 = 7  ->  C = [2, 2, 4, 7, 7, 1]
i=6: C[6] = 1+7 = 8  ->  C = [2, 2, 4, 7, 7, 8]
C = [2, 2, 4, 7, 7, 8]   (C[4]=7: o último 4 vai para a posição 7)

============ ETAPA 3: POSICIONAMENTO (j = 8 até 1) ============
j=8: A[8]=4 -> B[C[4]] = B[7] = 4;  C[4] = 6
j=7: A[7]=1 -> B[C[1]] = B[2] = 1;  C[1] = 1
j=6: A[6]=4 -> B[C[4]] = B[6] = 4;  C[4] = 5
j=5: A[5]=3 -> B[C[3]] = B[4] = 3;  C[3] = 3
j=4: A[4]=1 -> B[C[1]] = B[1] = 1;  C[1] = 0
j=3: A[3]=4 -> B[C[4]] = B[5] = 4;  C[4] = 4
j=2: A[2]=6 -> B[C[6]] = B[8] = 6;  C[6] = 7
j=1: A[1]=3 -> B[C[3]] = B[3] = 3;  C[3] = 2

B = [1, 1, 3, 3, 4, 4, 4, 6]

FIM: [1, 1, 3, 3, 4, 4, 4, 6]
```

## Exemplo 2: `A = [4, 2, 5, 1, 4, 2, 4, 3]`, `k = 5`

```
============ ETAPA 1: CONTAGEM ============
j=1: A[1]=4 -> C = [0, 0, 0, 1, 0]
j=2: A[2]=2 -> C = [0, 1, 0, 1, 0]
j=3: A[3]=5 -> C = [0, 1, 0, 1, 1]
j=4: A[4]=1 -> C = [1, 1, 0, 1, 1]
j=5: A[5]=4 -> C = [1, 1, 0, 2, 1]
j=6: A[6]=2 -> C = [1, 2, 0, 2, 1]
j=7: A[7]=4 -> C = [1, 2, 0, 3, 1]
j=8: A[8]=3 -> C = [1, 2, 1, 3, 1]
C = [1, 2, 1, 3, 1]   (um 1, dois 2s, um 3, três 4s, um 5)

============ ETAPA 2: SOMA ACUMULADA ============
i=2: C[2] = 2+1 = 3  ->  C = [1, 3, 1, 3, 1]
i=3: C[3] = 1+3 = 4  ->  C = [1, 3, 4, 3, 1]
i=4: C[4] = 3+4 = 7  ->  C = [1, 3, 4, 7, 1]
i=5: C[5] = 1+7 = 8  ->  C = [1, 3, 4, 7, 8]
C = [1, 3, 4, 7, 8]

============ ETAPA 3: POSICIONAMENTO (j = 8 até 1) ============
j=8: A[8]=3 -> B[4] = 3;  C[3] = 3
j=7: A[7]=4 -> B[7] = 4;  C[4] = 6
j=6: A[6]=2 -> B[3] = 2;  C[2] = 2
j=5: A[5]=4 -> B[6] = 4;  C[4] = 5
j=4: A[4]=1 -> B[1] = 1;  C[1] = 0
j=3: A[3]=5 -> B[8] = 5;  C[5] = 7
j=2: A[2]=2 -> B[2] = 2;  C[2] = 1
j=1: A[1]=4 -> B[5] = 4;  C[4] = 4

B = [1, 2, 2, 3, 4, 4, 4, 5]

FIM: [1, 2, 2, 3, 4, 4, 4, 5]
```
