# Hashing — passo a passo

**Como funciona:** uma função hash `h(k)` transforma a chave em um **endereço** (bucket). Se o endereço já está ocupado por outra chave (**colisão**), aplica-se uma técnica de rehash (ex.: **overflow progressivo**: `rh = (h(k) + i) % B`). Mostre a tabela a cada inserção.

**Fórmulas importantes:**
- Função hash: `h(k) = k % B` (B primo); strings: **soma dos códigos ASCII % B**
- **Colisão** → rehash. Overflow progressivo (sondagem linear): `rh = (h(k) + i) % B`, `i = 1..B-1`
- **Hash duplo (2ª função):** `rh = (h(k) + i × haux(k)) % B`, com `haux(k) = 1 + k % (B-1)`
- **Busca:** achou → retorna; posição **nunca usada `[ ]`** → para (não está); posição **esvaziada `[X]`** → **continua**; deu a **volta completa** → não está
- **Remoção:** marcar `[X]` (nunca deixar `[ ]` de verdade) — a busca continua
- Fator de carga: `α = n/m`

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

## Exemplo 3 (do professor — págs. 92–94): buscar `SMITH` e o problema da REMOÇÃO

> O slide mostra a tabela abaixo. Os valores de `h(nome)` estão dados ("já calculados") — aqui o foco é a **sondagem** e a **remoção**, não o cálculo da string (esse está no Exemplo 2).

```
Tabela B = 11 (posições 0 a 10). Valores de h já calculados:
   BROWN -> 7        JONES -> 8        MORRIS -> 9        SMITH -> 7

============ CONSTRUÇÃO DA TABELA ============
BROWN:  h=7 -> posição 7 livre           -> 7:[BROWN]
JONES:  h=8 -> posição 8 livre           -> 8:[JONES]
MORRIS: h=9 -> posição 9 livre           -> 9:[MORRIS]
SMITH:  h=7 -> posição 7 OCUPADA (BROWN) -> +1
               posição 8 OCUPADA (JONES) -> +1
               posição 9 OCUPADA (MORRIS)-> +1
               posição 10 LIVRE          -> 10:[SMITH]

TABELA:
0:[] 1:[] 2:[] 3:[] 4:[] 5:[] 6:[] 7:[BROWN] 8:[JONES] 9:[MORRIS] 10:[SMITH]

============ BUSCA POR SMITH ============
7:[BROWN]  não é SMITH -> continua
8:[JONES]  não é SMITH -> continua
9:[MORRIS] não é SMITH -> continua
10:[SMITH] ENCONTROU (4 sondagens)

============ REMOÇÃO DO ELEMENTO NO ÍNDICE 9 (MORRIS) ============

--- ❌ ERRADO: deixar a posição vazia de verdade ( [ ] ) ---
7:[BROWN]  8:[JONES]  9:[ ]  10:[SMITH]

BUSCA POR SMITH:
  7:[BROWN] não é SMITH
  8:[JONES] não é SMITH
  9:[ ] VAZIO -> a busca PARA e conclui NÃO ENCONTRADO
  ...mas o SMITH ESTÁ na posição 10! A busca falha. ❌

--- ✅ CORRETO: marcar como ESVAZIADA (lápide [X]) ---
7:[BROWN]  8:[JONES]  9:[X]  10:[SMITH]

BUSCA POR SMITH:
  7:[BROWN]  não é SMITH
  8:[JONES]  não é SMITH
  9:[X] esvaziado -> a busca CONTINUA (não para!)
  10:[SMITH] ENCONTROU ✓
```

**Regras da posição esvaziada (`[X]`):**
- **Busca:** só para em posição **nunca usada** (`[ ]`); passa reto pela esvaziada;
- **Inserção:** pode **reutilizar** a posição esvaziada.

> **Dica de prova:** na remoção, **nunca** deixe `[ ]` (isso quebra buscas futuras); escreva `[X]`/`[esvaziado]` e explique que a busca deve continuar — é literalmente a "solução" do slide do professor.

## Exemplo 4 — busca com lápide (dar a volta) e busca MAL-SUCEDIDA

Usando a tabela do Exemplo 1 e removendo o **10** (índice 3) com lápide:

```
TABELA (B=7):
0:[24] 1:[1] 2:[] 3:[X] 4:[25] 5:[5] 6:[20]

============ BUSCA POR 24 (existe — a busca DÁ A VOLTA) ============
24 % 7 = 3 -> 3:[X] esvaziado -> CONTINUA (não para!)
              4:[25] não é 24
              5:[5]  não é 24
              6:[20] não é 24
              0:[24] ENCONTROU (5 sondagens, deu a volta)

============ BUSCA POR 33 (não existe) ============
33 % 7 = 5 -> 5:[5]  não é 33
              6:[20] não é 33
              0:[24] não é 33
              1:[1]  não é 33
              2:[] VAZIO (nunca usado) -> PARA -> NÃO ENCONTRADO
```

**Regra da busca (o slide pergunta: "como saber que a informação não está armazenada?"):**
- Posição **esvaziada `[X]`** → **continua** (a chave pode estar mais adiante);
- Posição **nunca usada `[ ]`** → **para** (a chave não está);
- Se **der a volta completa** na tabela sem achar → também não está.

## Exemplo 5 — 2ª função hash (hash duplo)

`B = 11`; `h(k) = k % 11` e `haux(k) = 1 + k % (B-1) = 1 + k % 10`. Inserir `30, 19, 52`:

```
30 % 11 = 8                                    -> posição 8
19 % 11 = 8 -> COLISÃO
     haux(19) = 1 + 19%10 = 10
     i=1: (8 + 1×10) % 11 = 18 % 11 = 7        -> posição 7
52 % 11 = 8 -> COLISÃO
     haux(52) = 1 + 52%10 = 3
     i=1: (8 + 1×3) % 11 = 11 % 11 = 0         -> posição 0

TABELA: 0:[52] 1:[] 2:[] 3:[] 4:[] 5:[] 6:[] 7:[19] 8:[30] 9:[] 10:[]
```

**Compare:** com sondagem linear (`+1`), o 19 iria para a 9 e o 52 para a 10 (aglomerados). O hash duplo **espalha** (7 e 0) — é o que o slide quer dizer com *"evita agrupamento de dados"*.

## Exemplo 6 — Hashing ABERTO (encadeamento)

`B = 7`; a tabela guarda apenas **ponteiros** para listas. Inserir `15, 22, 10, 24, 1, 5, 20`:

```
15 % 7 = 1 -> balde 1: [15]
22 % 7 = 1 -> balde 1: [15, 22]
10 % 7 = 3 -> balde 3: [10]
24 % 7 = 3 -> balde 3: [10, 24]
 1 % 7 = 1 -> balde 1: [15, 22, 1]
 5 % 7 = 5 -> balde 5: [5]
20 % 7 = 6 -> balde 6: [20]

TABELA:
0:[]  1:[15 -> 22 -> 1]  2:[]  3:[10 -> 24]  4:[]  5:[5]  6:[20]

BUSCA POR 24:
  24 % 7 = 3 -> percorre a lista do balde 3: 10 não; 24 SIM -> encontrou (2 comparações)

BUSCA POR 30 (não existe):
  30 % 7 = 2 -> balde 2 VAZIO -> não encontrado (1 acesso)
```

- **Não existe "tabela cheia"** (as listas crescem), mas **listas longas degradam** a busca;
- Se as listas estiverem **ordenadas**, reduz-se o tempo de busca — porém há **custo extra para mantê-las ordenadas** (é a resposta da pergunta *"dificuldade deste método?"* do slide).

## Exemplo 7 — Hashing DINÂMICO (extensível) — págs. 108–116

`m = 4` bits, `N = 2` elementos por bucket; usa-se os `i` **primeiros bits** como endereço; quando um bucket estoura, ele **divide** (e o diretório pode **dobrar**).

```
Inicial: i=1 -> diretório [0, 1] apontando para o bucket A (vazio)

ins 0001: bit 0 -> A: [0001]
ins 1001: bit 1 -> A: [0001, 1001]
ins 1100: bit 1 -> A estoura (3 > N=2) -> DIVIDE A por 1 bit:
     A0 (prefixo 0): [0001]       A1 (prefixo 1): [1001, 1100]
     diretório NÃO dobra (i continua 1):   0 -> A0 ; 1 -> A1

ins 1010: bit 1 -> A1 estoura (3 > N=2) -> DIVIDE A1 por 2 bits:
     A10: [1001, 1010]      A11: [1100]
     profundidade local (2) > global (1) -> DOBRA o diretório: i=2
     dir: 00->A0   01->A0   10->A10   11->A11
```

**Exercício do material:** continuando dessa tabela, inserir `0000`, `0111`, `1000`:

```
0000: dir 00 -> A0 vira [0001, 0000]
0111: dir 01 -> A0 estoura (3) -> divide A0 por 2 bits: A00:[0001,0000]  A01:[0111]
1000: dir 10 -> A10 estoura (3) -> divide A10 por 3 bits: A100:[1001,1000]  A101:[1010]
      profundidade local (3) > global (2) -> DOBRA: i=3

DIRETÓRIO FINAL (8 entradas):
000 -> A00 [0001,0000]    001 -> A00
010 -> A01 [0111]         011 -> A01
100 -> A100 [1001,1000]   101 -> A101 [1010]
110 -> A11 [1100]         111 -> A11
```

> **Regra:** bucket estourou (passou de `N`) → **divide** pelo próximo bit; se a profundidade local passou da global, o **diretório dobra** (`i++`).

> **Resumo do traço:** na inserção mostre `h(k)`, cada tentativa de rehash e a tabela final; na busca mostre cada sondagem até encontrar (ou até posição vazia **de verdade**); na remoção, marque a posição como esvaziada.
