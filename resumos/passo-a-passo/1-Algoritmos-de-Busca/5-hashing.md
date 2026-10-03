# Hashing — passo a passo

**Como funciona:** uma função hash `h(k)` transforma a chave em um **endereço** (bucket). Se o endereço já está ocupado por outra chave (**colisão**), aplica-se uma técnica de rehash (ex.: **overflow progressivo**: `rh = (h(k) + i) % B`). Mostre a tabela a cada inserção.

---

## Exemplo 1 (do professor): inserir `1, 5, 10, 20, 25, 24` com `B = 7`

```
Função hash: h(k) = k % 7      Tabela: posições 0 a 6 (inicialmente vazias)

1  % 7 = 1  ->  posição 1
     0:[ ] 1:[1] 2:[ ] 3:[ ] 4:[ ] 5:[ ] 6:[ ]

5  % 7 = 5  ->  posição 5
     0:[ ] 1:[1] 2:[ ] 3:[ ] 4:[ ] 5:[5] 6:[ ]

10 % 7 = 3  ->  posição 3
     0:[ ] 1:[1] 2:[ ] 3:[10] 4:[ ] 5:[5] 6:[ ]

20 % 7 = 6  ->  posição 6
     0:[ ] 1:[1] 2:[ ] 3:[10] 4:[ ] 5:[5] 6:[20]

25 % 7 = 4  ->  posição 4
     0:[ ] 1:[1] 2:[ ] 3:[10] 4:[25] 5:[5] 6:[20]

24 % 7 = 3  ->  COLISÃO! (posição 3 já tem o 10)
     Overflow progressivo: rh = (3 + i) % 7
       i=1: (3+1) % 7 = 4 -> ocupada (25)
       i=2: (3+2) % 7 = 5 -> ocupada (5)
       i=3: (3+3) % 7 = 6 -> ocupada (20)
       i=4: (3+4) % 7 = 0 -> LIVRE! -> 24 vai para a posição 0

TABELA FINAL:
     0:[24] 1:[1] 2:[ ] 3:[10] 4:[25] 5:[5] 6:[20]
```

> **Dica:** mostre cada tentativa do rehash (i=1, 2, 3...) até achar posição livre — é isso que o professor quer ver no "debug".

## Exemplo 2 (do professor): chave string `LOWEL` com `B = 13`

```
Cada caractere vira o código ASCII (inteiro) e são somados:
L = 76, O = 79, W = 87, E = 69, L = 76

Soma = 76 + 79 + 87 + 69 + 76 = 387

h(LOWEL) = 387 % 13 = 10   (pois 387 = 29 * 13 + 10)

-> LOWEL vai para a posição 10
```

## Exemplo 3 (do professor): buscar `SMITH` e o problema da remoção

Tabela com `h(SMITH) = 7`, mas SMITH foi armazenado na posição 10 (colisões empurraram):

```
TABELA:
     7: [ocupada por outro nome]
     8: [JONES]
     9: [MORRIS]
    10: [SMITH]

BUSCA POR "SMITH":
     h(SMITH) = 7 -> posição 7 ocupada, mas não é SMITH -> continua (rehash)
     posição 8 = JONES  -> não é SMITH -> continua
     posição 9 = MORRIS -> não é SMITH -> continua
     posição 10 = SMITH -> ENCONTROU (4 sondagens)
```

**O problema da remoção:** se `MORRIS` (posição 9) for **removido** e a posição ficar simplesmente vazia:

```
     7: [ocupada]  8: [JONES]  9: [VAZIA]  10: [SMITH]

BUSCA POR "SMITH": para na posição 9 (vazia) e FALHA — mas SMITH está na 10!
```

**Solução:** **não eliminar** de verdade — marcar a posição como **"esvaziada"** e a busca deve **continuar** passando por ela:

```
     9: [esvaziada]  -> a busca continua -> encontra SMITH na posição 10
```

> **Resumo do traço:** na inserção mostre `h(k)`, cada tentativa de rehash e a tabela final; na busca mostre cada sondagem até encontrar (ou até posição vazia **de verdade**); na remoção, marque a posição como esvaziada.
