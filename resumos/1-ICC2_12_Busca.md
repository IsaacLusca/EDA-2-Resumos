# Busca — Métodos de Busca (ICC2_12.Busca.pdf)

> **Fonte:** SCC-201 - Capítulo 5: Métodos de Busca (João Luís Garcia Rosa, ICMC/USP, 2009). Baseado em slides de Thiago A. S. Pardo (SCE-181, 2008).
> **Escopo deste resumo:** material completo (páginas 1–121 do PDF): Introdução, Busca Sequencial, Busca Binária, Busca por Interpolação, Busca em Árvores e Hashing.

---

## Sumário do material

1. **Busca** — Introdução, Busca Sequencial, Busca Binária (coberto)
2. **Outros tipos de Busca** — Interpolação, Árvores (coberto)
3. **Hashing** — Conceitos, Funções hash, Tipos de hashing (coberto)

---

# 1. Introdução à Busca

## 1.1 A importância em estudar busca

- Busca é uma tarefa **muito comum em computação**.
- Vários métodos e estruturas de dados podem ser empregados para se fazer busca.
- Certos métodos de **organização/ordenação** dos dados podem tornar o processo de busca **mais eficiente**.

## 1.2 O problema da busca (ou pesquisa)

> Dado um conjunto de elementos, onde cada um é identificado por uma **chave**, o objetivo da busca é **localizar**, nesse conjunto, o elemento que corresponde a uma **chave específica**.

## 1.3 Terminologia básica

### Tabela ou Arquivo

- Termos genéricos: pode ser **qualquer estrutura de dados** usada para armazenamento interno e organização dos dados.
- Uma tabela é um conjunto de elementos chamados **registros**.
- Existe uma **chave** associada a cada registro, usada para diferenciar os registros entre si:

| Tipo de chave | Descrição |
|---|---|
| **Chave interna** | Contida dentro do próprio registro, em uma localização específica. |
| **Chave externa** | Contida em uma tabela de chaves separada, que inclui ponteiros para os registros. |
| **Chave primária** | Para todo arquivo existe pelo menos um conjunto exclusivo de chaves — **dois registros não podem ter o mesmo valor** de chave. |
| **Chave secundária** | Chaves não primárias, que **não precisam** ter valores exclusivos (ex.: permitem buscar por nome em vez de matrícula). |

### Algoritmo de busca

- Formalmente, é o algoritmo que **aceita um argumento `a`** e **tenta encontrar o registro cuja chave seja `a`**.

### Operações

- **Inserção:** adicionar um novo elemento à tabela.
- **Busca e inserção:** se não encontra o registro, insere um novo.
- **Remoção:** retirar um elemento da tabela.
- **Recuperação:** procurar um elemento na tabela e, se achá-lo, torná-lo disponível.

### Como a tabela pode ser organizada / onde pode ficar

- A tabela pode ser: um **vetor de registros**, uma **lista encadeada**, uma **árvore**, etc.
- A tabela pode ficar:
  - **Totalmente na memória** → busca **interna**;
  - **Totalmente no armazenamento auxiliar** → busca **externa**;
  - **Dividida entre ambos**.

## 1.4 Tipos de busca estudados

As técnicas de busca em memória interna estudadas no material:

1. **Busca Sequencial**
2. **Busca Binária**
3. **Busca por Interpolação**
4. **Busca em Árvores**
5. **Hashing**

> O objetivo é encontrar um dado registro com o **menor custo**; cada técnica possui **vantagens e desvantagens**.

## Exercício para fixar

**Ideia:** Crie um programa que modele um pequeno **cadastro de alunos** (registros com nome, RA e curso) e implemente as **operações de tabela** estudadas na introdução: inserção, busca (recuperação) por chave primária (RA) e remoção. Mostre também, no código, como distinguir a chave primária de uma chave secundária (ex.: buscar por nome). Isso fixa a terminologia de tabela/registro/chave/operações.

**Onde escrever o código:** `resumos/codigo/exercicio-1-introducao/`

---

# 2. Busca Sequencial

## 2.1 Definição

- É a **forma mais simples de busca** — a mais simples que há.
- Aplicável a uma tabela organizada como **vetor** ou como **lista encadeada**.
- **Percorre-se registro por registro** em busca da chave:

![Percurso da busca sequencial](img/busca-sequencial-percurso.png)

*Figura: percorre-se registro por registro em busca da chave (páginas 11–17 do PDF mostram a animação passo a passo).*

## 2.2 Algoritmo (em um vetor A, com n posições, sendo x a chave procurada)

```c
for (i=0; i<n; i++)
    if (A[i]==x)
        return(i); /*chave encontrada*/
return(-1); /*chave não encontrada*/
```

## 2.3 Sentinela

### O problema da versão básica

Na busca básica (seção 2.2), o laço faz **duas verificações a cada iteração**:

1. `i < n` — **o laço chegou ao fim?** (necessário porque `x` pode não existir no vetor);
2. `A[i] == x` — **achou a chave?**

A verificação do limite (1) é executada *toda iteração*, mesmo quando o vetor tem milhares de elementos.

### A ideia do sentinela

> **Sentinela:** consiste em adicionar um elemento de valor `x` no final da tabela (em `A[n]`, uma posição extra).

Como o próprio `x` foi colocado no vetor, **é garantido que o elemento procurado será encontrado**. Com essa garantia, o laço precisa verificar **apenas uma condição** (`x != A[i]`) — ele nunca vai "passar do fim", pois o sentinela garante a parada:

```c
A[n]=x;
for (i=0; x!=A[i]; i++);
if (i < n) return(i); /*chave encontrada*/
else return(-1); /*chave não encontrada*/
```

### Entendendo o que acontece

- O laço `for (i=0; x!=A[i]; i++);` percorre o vetor **até encontrar `x`** — ou o valor real, ou o sentinela que você mesmo colocou. O teste `i<n` foi **removido do laço** (por isso o `;` no final: corpo vazio).
- Após o laço, verifica-se **onde** a parada aconteceu:
  - `i < n` → a parada foi num elemento **real** do vetor → chave **encontrada**;
  - `i == n` → a parada foi no **sentinela** → a chave **não existe** no vetor → retorna -1.

### Vantagens e custos

- **Vantagem:** elimina 1 comparação por iteração (a mais cara, do limite) → **melhora a performance**.
- **Custos:** exige que o vetor tenha **espaço para a posição extra** (`A[n]`), e **modifica o vetor** durante a busca (o valor de `A[n]` é sobrescrito — pode ser restaurado depois, se necessário).

## 2.4 Limitações do vetor

- **Tamanho fixo:** pode **desperdiçar** ou **faltar** espaço.
- **Alternativa:** lista encadeada.
- Pergunta do material: *o que muda na busca sequencial* ao usar lista encadeada? (A resposta será explorada nos exercícios.)

## 2.5 Complexidade da busca sequencial

| Situação | Nº de comparações |
|---|---|
| Registro é o **primeiro** | 1 comparação |
| Registro procurado é o **último** | N comparações |
| Igualmente provável em qualquer posição (**média**) | **(n+1)/2** comparações |
| Busca **mal sucedida** | N comparações |

> Logo, a busca sequencial, **no pior caso, é O(n)**.

## 2.6 Arranjo não ordenado

- **Inserção:** no final do arranjo.
- **Remoção:** realocação dos registros acima do registro removido.

### Heurísticas para aumentar a eficiência

Para aumentar a eficiência, pode-se **reordenar continuamente** a tabela de modo que os registros **mais acessados sejam deslocados para o início**:

1. **Método mover-para-frente:** sempre que uma pesquisa obtiver êxito, o registro recuperado é colocado **no início da lista**.
2. **Método da transposição:** um registro recuperado com sucesso é **trocado com o registro imediatamente anterior**.

> Ambos se baseiam no fenômeno da **recuperação recorrente** de registros (alguns registros são acessados com muito mais frequência que outros).

### Vantagens e desvantagens do mover-para-frente

- **Desvantagens:**
  - Uma única recuperação não implica que o registro será frequentemente recuperado;
  - **Perda de eficiência para os outros registros** (que são empurrados para trás);
  - O método é mais "caro" em **vetores** do que em listas.
- **Vantagens:**
  - Possui **resultados melhores para quantidades pequena e média de buscas**.

## 2.7 Busca sequencial em tabela ordenada

- A eficiência da operação de busca **melhora se as chaves estiverem ordenadas**:
  - **Pior caso** (chave não encontrada): **N** comparações quando as chaves estão **desordenadas**;
  - **Caso médio**: **N/2** comparações se as chaves estiverem **ordenadas**, pois **para-se a busca assim que uma chave maior do que a procurada é encontrada**.
- **Dificuldade do método** (pergunta do material): manter a tabela sempre ordenada exige esforço nas operações de inserção e remoção (realocações/deslocamentos).

## 2.8 Busca sequencial indexada

- Existe uma **tabela auxiliar**, chamada **tabela de índices**, além do próprio arquivo (que deve estar **ordenado**).
- Cada elemento na tabela de índices contém:
  - uma **chave (`kindex`)** e
  - um **indicador do registro no arquivo** que corresponde a `kindex` (pode ser um **ponteiro** ou uma **variável inteira**).
- Faz-se a busca **a partir do ponto indicado na tabela**, ou seja, a busca **não precisa ser feita desde o começo**.
- Pode ser implementada como um **vetor** ou como uma **lista encadeada**.

![Busca sequencial indexada: tabela de índices](img/busca-indexada-tabela-de-indices.png)

*Figura: tabela de índices apontando para blocos do arquivo ordenado (página 25).*

### Índice secundário

- Se a tabela for **muito grande**, pode-se ainda usar a **tabela de índices secundária**:
  - O **índice secundário** é um **índice para o índice primário**.
- Para montar um índice secundário, aplica-se **raciocínio similar sobre o índice primário**.
- **Em geral, não são necessários mais do que 2 índices.**

![Índice secundário sobre o índice primário](img/busca-indexada-indice-secundario.png)

*Figura: índice secundário indexando o índice primário (página 27).*

### Vantagens e desvantagens

- **Vantagem:** os itens da tabela poderão ser examinados sequencialmente **sem que todos os registros precisem ser acessados** — o **tempo de busca diminui consideravelmente**.
- **Desvantagens:**
  - A tabela tem que estar **ordenada**;
  - Exige **espaço adicional** para armazenar a(s) tabela(s) de índices.

### Busca binária sobre o índice

- A **tabela de índices** é **ordenada** e **compacta** (não possui espaços vazios entre as entradas) — ao contrário do arquivo principal, que pode ter posições vazias após remoções.
- Por isso, em vez de pesquisar o **índice sequencialmente**, pode-se aplicar a **busca binária sobre o índice** (página 46 do material):
  - Localiza-se a entrada do índice (`kindex`) correspondente à chave em **O(log m)** comparações, com `m` = número de entradas da tabela de índices;
  - Em seguida, percorre-se sequencialmente **apenas o grupo** apontado pela entrada (a partir do indicador/ponteiro).
- Resultado: uma **combinação** de busca binária (sobre o índice) + busca sequencial (dentro do grupo) — muito mais rápida do que a busca sequencial pura sobre o arquivo inteiro.
- A busca binária é detalhada na próxima seção do material, mas já se aproveita aqui o fato de o índice ser **ordenado e sem lacunas**.

### Remoção

Duas estratégias:

1. **Remover o elemento e rearranjar a tabela inteira e o(s) índice(s);**
2. **Marcar a posição** do elemento removido, indicando que ela pode ser ocupada por outro elemento futuramente (a posição da tabela **fica vazia**).

### Inserção

- **Se houver espaço vago** na tabela: **rearranjam-se os elementos localmente**.
  - Exemplo do material: inserção do elemento **512** — com espaço vago, os elementos **567 e 583 descem** e 512 é inserido:

  ![Inserção do 512 com espaço vago](img/busca-indexada-insercao-com-espaco.png)

- **Se não houver espaço vago:**
  - **Rearranjar a tabela a partir do ponto apropriado** e **reconstruir o(s) índice(s)**.
  - Exemplo do material: inserção do elemento **512** sem espaço vago — elementos a partir de **567 descem**, 512 é inserido e o índice é reconstruído:

  ![Inserção do 512 sem espaço vago](img/busca-indexada-insercao-sem-espaco.png)

### Como montar o índice primário

1. Se a tabela não estiver ordenada, **ordene-a**.
2. **Divida** o número de elementos da tabela pelo tamanho do índice desejado: `n / tamanho-índice`.
3. Para montar o índice, recuperam-se da tabela os elementos das posições:
   `0`, `0 + n/tamanho-índice`, `0 + 2*n/tamanho-índice`, etc.
4. Cada elemento do índice representa `n/tamanho-índice` elementos da tabela.

**Exemplo (do material):**

- Tabela com **1.000 elementos**, índice primário desejado com **10 elementos** → `1.000 / 10 = 100`.
- O índice primário é montado com os elementos das **posições 0, 100, 200, ...** da tabela.
- Cada elemento do índice primário **aponta para o começo de um grupo de 100 elementos** da tabela.

### Consideração sobre o tamanho de bloco do disco

- O disco (HD e também SSD) trabalha com **blocos de tamanho fixo** (ex.: setores de 512 bytes; blocos de arquivo de 4 KB): **qualquer leitura/escrita transfere o bloco inteiro**, mesmo que apenas um registro seja necessário.
- Por isso, o **tamanho do grupo** coberto por cada entrada do índice (`n/tamanho-índice`) deve ser escolhido **considerando o tamanho do bloco do disco**:
  - Idealmente, cada grupo deve **caber em um bloco**, e cada entrada do índice deve apontar para o **início de um bloco**;
  - Assim, cada passo da busca lê **no máximo 1 bloco**, sem desperdício de I/O.
- Se um grupo começar **no meio de um bloco** ou **ultrapassar a fronteira entre blocos**, a busca pode **ler um bloco inteiro para acessar poucos registros** (desperdiçando o restante) ou precisar **ler blocos extras** — perda de eficiência.
- O mesmo raciocínio vale para a **inserção com espaço vago**: rearranjar os elementos "localmente" **dentro de um mesmo bloco** evita reescrever vários blocos no disco.
- Essa é, inclusive, a motivação das **árvores-B** (vistas adiante no material): cada nó é dimensionado para **caber em exatamente um bloco de disco**, garantindo que cada acesso leia apenas um bloco.

### Índices e slots múltiplos por bloco

- Para que o alinhamento funcione na prática, o arquivo e o índice devem usar **unidades de tamanho fixo**:
  - **Slot:** posição de tamanho fixo no arquivo, onde cada registro é armazenado (registro de tamanho fixo);
  - **Entrada de índice:** `(kindex + indicador)` com tamanho fixo.
- **Slots múltiplos por bloco:** o tamanho do slot deve dividir o bloco de forma exata — ex.: slot de 512 B e bloco de 4 KB → **exatamente 8 slots por bloco**. Assim, **nenhum slot fica dividido entre dois blocos** e nenhuma leitura de bloco é parcialmente desperdiçada.
- **Entradas de índice múltiplas por bloco:** o mesmo para o índice — ex.: entrada de 64 B → **64 entradas por bloco**. Cada leitura traz sempre **entradas inteiras e úteis**.
- **Benefício principal (eficiência):** como o disco só lê/escreve blocos inteiros, toda operação de I/O traz 100% de dados aproveitáveis; inserções e rearranjos locais reescrevem apenas blocos completos.
- **Benefício derivado (portabilidade/migração):** com layout regular e blocos **autossuficientes** (nada de registro ou entrada "quebrado" no meio), migrar para outro armazenamento com tamanho de bloco diferente fica simples: copiam-se blocos inteiros e **reagrupam-se os slots/entradas** conforme o novo tamanho de bloco (ex.: de 4 para 8 slots por bloco), sem reestruturar o arquivo — o que também permite que a busca indexada funcione bem independente do hardware.

## Exercício para fixar

**Ideia:** Implemente a **busca sequencial em um vetor** nas três versões estudadas: (a) versão básica com duas condições no laço, (b) versão com **sentinela**, e (c) versão em **tabela ordenada com parada antecipada** (para ao encontrar chave maior que a procurada). Conte o **número de comparações** realizadas em cada versão para um mesmo conjunto de buscas (encontradas e não encontradas) e compare com os valores teóricos da tabela de complexidade ((n+1)/2, N, etc.).

**Onde escrever o código:** `resumos/codigo/exercicio-2-busca-sequencial/`

---

## Exercício para fixar

**Ideia:** Implemente as **duas heurísticas** de reordenação em uma lista (ou vetor): **mover-para-frente** e **transposição**. Gere uma sequência de buscas com **padrão de acesso não uniforme** (alguns registros acessados com frequência, outros raramente) e meça o tempo/número de comparações acumulado de cada método, comparando com a busca sequencial simples. Verifique na prática as vantagens e desvantagens descritas no material (mover-para-frente é melhor para poucas/médias buscas; transposição não empurra tanto os demais registros).

**Onde escrever o código:** `resumos/codigo/exercicio-3-heuristicas/`

---

## Exercício para fixar

**Ideia:** Compare empiricamente a **busca sequencial em tabela desordenada vs. ordenada**. Para um vetor ordenado, implemente a busca com **parada antecipada** quando a chave atual excede a procurada. Inserções e remoções devem manter a ordem. Avalie o número médio de comparações para buscas bem-sucedidas e mal-sucedidas, relacionando os resultados com a teoria (pior caso N vs. caso médio N/2).

**Onde escrever o código:** `resumos/codigo/exercicio-4-tabela-ordenada/`

---

## Exercício para fixar

**Ideia:** Implemente a **busca sequencial indexada**: um arquivo (vetor) ordenado de registros + uma **tabela de índices** construída conforme o procedimento do material (`n/tamanho-índice`, posições 0, 100, 200...). Na busca, localize a entrada do índice usando **busca binária** (o índice é ordenado e sem espaços vazios) e então percorra apenas o grupo apontado. Implemente também as operações de **inserção** (com e sem espaço vago, reconstruindo o índice) e **remoção** (marcando posição vazia ou rearranjando). Considere o **tamanho de bloco do disco**: escolha o tamanho do grupo para **caber em um bloco** e alinhe cada entrada do índice ao **início de um bloco**, medindo quantos **blocos** (e não registros) cada busca precisa ler — compare com um índice mal alinhado. Se quiser desafio extra, implemente o **índice secundário** sobre o primário.

**Onde escrever o código:** `resumos/codigo/exercicio-5-busca-indexada/`

---

## Exercício para fixar

**Ideia:** Simule um "disco" com **blocos de tamanho fixo** e o arquivo organizado em **slots de tamanho fixo** (registro inteiro por slot, número exato de slots por bloco), além de um índice cujas **entradas também ocupem um número inteiro por bloco**. Implemente a busca indexada contando **quantos blocos** (e não registros) são lidos para cada busca, e compare com um layout **mal alinhado** (grupo começando no meio do bloco ou slot dividido entre blocos). Como desafio extra, simule a **migração para outro armazenamento** com tamanho de bloco diferente (ex.: de 4 para 8 slots por bloco), reagrupando slots e entradas de índice **sem quebrar nenhum registro**, e verifique que a busca continua correta e com I/O eficiente.

**Onde escrever o código:** `resumos/codigo/exercicio-6-blocos-slots/`

---

# 3. Busca Binária

## 3.1 Princípio

- Se os dados estiverem **ordenados em um arranjo**, pode-se tirar vantagem dessa ordenação:
  - `A[i] <= A[i + 1]`, se ordem crescente;
  - `A[i] >= A[i + 1]`, se ordem decrescente.
- O elemento buscado é comparado ao **elemento do meio** do arranjo:
  - Se **igual** → busca bem-sucedida;
  - Se **menor** → busca-se na **metade inferior** do arranjo;
  - Se **maior** → busca-se na **metade superior** do arranjo.
- O processo se repete na metade escolhida: **em cada passo, o tamanho do arranjo em que se busca é dividido por 2**.

## 3.2 Exemplo passo a passo (busca por 25)

![Busca por 25 — passo 1](img/busca-binaria-busca-por-25-passo1.png)
![Busca por 25 — passo 2](img/busca-binaria-busca-por-25-passo2.png)
![Busca por 25 — passo 3](img/busca-binaria-busca-por-25-passo3.png)
![Busca por 25 — passo 4](img/busca-binaria-busca-por-25-passo4.png)
![Busca por 25 — passo 5](img/busca-binaria-busca-por-25-passo5.png)

*Figuras: passos da animação "Busca-se por 25" (páginas 40–44 do PDF). A cada passo o intervalo de busca é reduzido à metade.*

## 3.3 Algoritmo (formulação iterativa, com `inf` e `sup` como limites do intervalo)

> Observação: os slides descrevem o método, mas não trazem o código. A formulação abaixo segue exatamente a ideia descrita (comparar com o meio e reduzir o intervalo pela metade).

```c
/* Vetor A ordenado, com n posições; x é a chave procurada */
inf = 0; sup = n-1;
while (inf <= sup)
{
    meio = (inf + sup) / 2;
    if (A[meio] == x)
        return(meio); /*chave encontrada*/
    else if (x < A[meio])
        sup = meio - 1; /*busca na metade inferior*/
    else
        inf = meio + 1; /*busca na metade superior*/
}
return(-1); /*chave não encontrada*/
```

## 3.4 Complexidade

- **O(log n)**, pois **cada comparação reduz o número de possíveis candidatos por um fator de 2**.

## 3.5 Vantagens e desvantagens

- **Vantagens:**
  - **Eficiência** da busca;
  - **Simplicidade** da implementação.
- **Desvantagens:**
  - **Nem todo arranjo está ordenado**;
  - **Exige o uso de um arranjo** para armazenar os dados — faz uso do fato de que os índices do vetor são **inteiros consecutivos** (não se aplica diretamente a listas encadeadas);
  - **Inserção e remoção de elementos são ineficientes**: exigem **realocação** de elementos.

## 3.6 Busca binária na tabela sequencial indexada

- A busca binária pode ser usada com a organização de **tabela sequencial indexada**:
  - Em vez de pesquisar o **índice sequencialmente**, pode-se usar uma **busca binária** (detalhado na seção [2.8 Busca sequencial indexada](#28-busca-sequencial-indexada)).

## Exercício para fixar

**Ideia:** Implemente a **busca binária** em um vetor ordenado nas versões **iterativa** e **recursiva**. Conte o **número de comparações** para buscas bem-sucedidas e mal-sucedidas e verifique empiricamente o **O(log n)** (compare com n = 1.000, 100.000 e 10.000.000). Compare com a busca sequencial (mesmo vetor e mesmas chaves) para observar a diferença prática. Como desafio, aplique a busca binária sobre a **tabela de índices** da busca indexada do exercício 5 e meça o ganho de blocos lidos.

**Onde escrever o código:** `resumos/codigo/exercicio-7-busca-binaria/`

---

# 4. Busca por Interpolação

## 4.1 Princípio

- Se as chaves estiverem **uniformemente distribuídas**, esse método pode ser **ainda mais eficiente do que a busca binária**.
- Enquanto a busca binária sempre compara com o **meio** do intervalo, a busca por interpolação **estima a posição aproximada** em que `x` deve estar, usando **interpolação linear** entre os extremos do intervalo.

## 4.2 Estimativa da posição (fórmula do material)

Com chaves uniformemente distribuídas, pode-se esperar que `x` esteja aproximadamente na posição:

```
meio = inf + (sup - inf) * ((x - A[inf]) / (A[sup] - A[inf]))
```

- `inf` e `sup` são **redefinidos iterativamente** como na busca binária (se `x` é menor que `A[meio]`, busca-se em `[inf, meio-1]`; se maior, em `[meio+1, sup]`).
- A diferença para a busca binária é apenas **como `meio` é escolhido**: em vez de `(inf + sup) / 2`, usa-se a **proporção** entre o valor procurado e os valores das extremidades.

## 4.3 Complexidade

- **O(log(log(n)))** se as chaves estiverem **uniformemente distribuídas** — raramente precisará de mais comparações.
- Se as chaves **não** estiverem uniformemente distribuídas, a busca por interpolação pode ser **tão ruim quanto uma busca sequencial**.

## 4.4 Desvantagem

- Em **situações práticas**, as chaves tendem a se **aglomerar** em torno de determinados valores e **não são uniformemente distribuídas**:
  - Exemplo do material: há uma quantidade maior de nomes começando com **"S"** do que com **"Q"**.

## Exercício para fixar

**Ideia:** Implemente a **busca por interpolação** (com a fórmula acima) e compare o **número de comparações** com a busca binária para dois conjuntos de dados: (a) chaves **uniformemente distribuídas** (ex.: valores espaçados regularmente) e (b) chaves **aglomeradas** (ex.: muitos valores próximos, como nomes com a mesma letra inicial convertidos para números). Verifique na prática o O(log log n) no caso (a) e a degradação no caso (b), relacionando com o que o material afirma.

**Onde escrever o código:** `resumos/codigo/exercicio-8-busca-interpolacao/`

---

# 5. Busca em Árvores

## 5.1 Tipos de árvores para busca

- **Árvores binárias:**
  - **Árvores binárias de busca** (BST);
  - **AVLs:** árvores binárias de busca **balanceadas**.
- **Árvores multidirecionais:**
  - **Árvores B**.
- Perguntas do material: complexidade de tempo no **pior caso**? E no **melhor caso**? (respondidas na seção 5.5)

## 5.2 Árvore binária de busca (BST)

- Uma **árvore binária** é um conjunto finito de nós que ou está **vazio** ou consiste de um **nó raiz** e duas árvores binárias disjuntas chamadas de **sub-árvores esquerda e direita**;
- Uma **árvore binária de busca** é uma árvore binária que exibe a **propriedade de ordenação**:
  1. Todo elemento tem uma **chave** e **não há dois elementos com a mesma chave** (chaves distintas);
  2. As chaves (se houver) na **sub-árvore esquerda** são **menores** do que a chave na raiz;
  3. As chaves (se houver) na **sub-árvore direita** são **maiores** do que a chave na raiz;
  4. As sub-árvores esquerda e direita são também árvores binárias.

```
        [50]           regra:  esquerda < raiz < direita
       /    \          (em toda a árvore, recursivamente)
    [30]    [70]
   /   \    /   \
 [20] [40] [60] [80]
```

### Operações e conceitos

- Uma BST suporta as operações de **localização, inserção e exclusão**;
- **Algoritmo de busca:** aceita um argumento `a` e tenta encontrar o registro cuja chave é `a`;
  - O algoritmo pode retornar o **registro inteiro** ou, mais comum, um **ponteiro** para o registro;
- Uma tabela de registros na qual uma chave é usada para recuperação é chamada de **tabela de busca** ou **dicionário**.

## 5.3 Árvores AVL

- Árvores AVL são **árvores binárias de busca balanceadas e ordenadas**;
  - O termo **AVL** é devido à proposta de **Adelson-Velskii e Landis, de 1962**;
- A árvore é **balanceada** se a **altura da sub-árvore esquerda** de qualquer nó **não difere de mais de uma unidade** da altura da sub-árvore direita;
- O relacionamento hierárquico prevê que o dado em cada nó é **maior do que todos os dados da sua sub-árvore esquerda** e **menor ou igual aos dados da sub-árvore direita**.

### Fator de equilíbrio

```
Fator de equilíbrio = He - Hd
He = altura da sub-árvore esquerda
Hd = altura da sub-árvore direita
```

- Em uma AVL, o fator de equilíbrio de todo nó é **-1, 0 ou +1**.

![Árvore AVL com fatores de equilíbrio](img/busca-arvore-avl-fatores.png)

### Operações com árvores AVL

- As operações básicas são as mesmas das árvores binárias de busca:
  - **Inserir** um nó na árvore;
  - **Localizar** um nó na árvore (**maior prioridade**);
  - **Remover** um nó da árvore.
- O problema: com a **inserção e/ou remoção**, a árvore **pode deixar de ser AVL**;
  - Nesse caso, deve-se **transformá-la** (rebalanceamento — rotações).
- **Vantagem:** a árvore AVL é balanceada, ou seja, a **distância média dos nós até a raiz é mínima** — isso contribui para que, **na média, os nós sejam localizados mais rapidamente**;
- **Aplicação:** **tabelas dinâmicas**, onde elementos podem ser inseridos e removidos frequentemente.

## 5.4 Árvores multidirecionais e árvores-B

As árvores de busca **não binárias** dividem-se em:
- **Árvores de busca multidirecionais** (que inclui as **árvores-B**);
- **Árvores de busca digitais**.

### Árvore de busca multidirecional de ordem n

- Cada nó possui **n ou menos sub-árvores** e contém **uma chave a menos que a quantidade de sub-árvores**;
- Se `s0, s1, s2, ..., sm-1` são `m` sub-árvores de um nó contendo as chaves `k0, k1, ..., km-2`, em ordem crescente:
  - todas as chaves em `s0` são **menores ou iguais a `k0`**;
  - todas as chaves em `s1` são **menores ou iguais a `k1` e maiores que `k0`**; e assim por diante;
- Uma ou mais sub-árvores de um nó podem estar **vazias**.

**Exemplo de árvore de ordem 4** (4 sub-árvores no máximo → **máximo 3 chaves por nó**):

![Árvore de busca multidirecional de ordem 4](img/busca-arvore-multidirecional-ordem4.png)

### Árvores-B

Uma **árvore-B de ordem m** é uma árvore de busca multidirecional **balanceada** que satisfaz as seguintes condições:

1. Todo nó possui **m ou menos sub-árvores** (máximo m);
2. Todo nó, **exceto a raiz**, possui no mínimo **m/2 sub-árvores** (maior inteiro);
3. A **raiz** possui no mínimo **duas sub-árvores não vazias**;
4. **Todas as folhas estão no mesmo nível**;
5. Um nó com **k sub-árvores** armazena **k - 1 registros**;
6. Todos os nós **pai** (de derivação) possuem exclusivamente **sub-árvores não vazias**.

**Representação de um nó** com `j` registros e `j + 1` filhos:

```
E0  C1  E1  C2  ...  Ej-1  Cj  Ej
```

- `C1 < C2 < ... < Cj` são as **chaves** dos registros;
- `Ei` é o **endereço da sub-árvore** que contém os registros com chaves compreendidas **entre `Ci` e `Ci+1`**.

**Exemplo de árvore-B de ordem 5:**

![Exemplo de árvore-B de ordem 5](img/busca-arvore-b-ordem5.png)

## 5.5 Eficiência

- **Acesso sequencial = O(n):**
  - Quanto mais as estruturas (tabelas, arquivos, etc.) **crescem**, **mais acessos** há;
  - Quando o armazenamento é **em disco**, **reduzir acessos é essencial**.
- **Busca binária = O(log n):**
  - **Restrita a arranjos**.
- **Árvores AVL (no melhor caso) = O(log n):**
  - **Não importa o tamanho da tabela**.

**Resumo de implementações de dicionários (do material):**

| Estrutura de dados | localização | inserção | remoção |
|---|---|---|---|
| Árvore binária de busca | O(n) (pc) / O(log n) (m) | O(n) (pc) / O(log n) (m) | O(n) (pc) / O(log n) (m) |
| Árvore AVL | O(log n) (pc) | O(log n) (pc) | O(log n) (pc) |
| Árvore-B | O(log n) (pc) | O(log n) (pc) | O(log n) (pc) |

*Legenda: pc = pior caso, m = caso médio.*

## Exercício para fixar

**Ideia:** Implemente uma **árvore binária de busca** (inserção, busca e remoção por chave) e imprima a árvore a cada operação (ex.: em pré-ordem). Depois insira chaves em **ordem crescente** (ex.: 1, 2, 3, 4, 5) e observe a árvore virar uma "lista" (pior caso O(n)) — relacionando com a motivação das AVLs. Como desafio extra, implemente o **fator de equilíbrio** (He - Hd) de cada nó e verifique quando a árvore deixa de ser AVL.

**Onde escrever o código:** `resumos/codigo/exercicio-19-busca-arvores/`

---

# 6. Hashing

## 6.1 Reflexão: endereçamento direto

- Tradicionalmente, **endereçamento direto** em um arranjo: cada chave `k` é mapeada na posição `k` do arranjo:
  - **Função de mapeamento `f(k) = k`**.
- **Vantagem:** acesso **direto** e, portanto, **rápido** (via indexação do arranjo);
- **Desvantagem:** **uso ineficiente do espaço** de armazenamento:
  - Declara-se um arranjo do tamanho da **maior chave**? E se as chaves **não forem contínuas** (ex.: `{1, 100}`)? Pode sobrar espaço? Pode faltar?

## 6.2 Conceitos e definições

- Também conhecido como **tabela de espalhamento** ou de **dispersão**;
- **Hashing** é uma técnica que utiliza uma **função `h`** para transformar uma **chave `k` em um endereço**:
  - O endereço é usado para **armazenar e recuperar** registros;
- **Ideia:** particionar um conjunto de elementos (possivelmente **infinito**) em um número **finito de classes**:
  - `B` classes, de `0` a `B-1`;
  - As classes são chamadas de **buckets**.
- Conceitos relacionados:
  - A função `h` é chamada de **função hash**;
  - `h(k)` retorna o **valor hash de `k`** — usado como endereço para armazenar a informação cuja chave é `k`;
  - `k` **pertence ao bucket `h(k)`**;
  - A função hash é utilizada para **inserir, remover ou buscar** um elemento;
  - Deve ser **determinística**: resultar **sempre no mesmo valor** para uma determinada chave.
- **Colisão:** ocorre quando a função hash produz o **mesmo endereço para chaves diferentes**;
  - As chaves com mesmo endereço são ditas **"sinônimos"**.
- **Distribuição uniforme é muito difícil:**
  - Dependente de cálculos matemáticos e estatísticos complexos;
  - Uma função que aparente gerar endereços aleatórios ainda corre o risco de gerar alguns endereços mais de uma vez e outros nunca.
- **Segredos para um bom hashing:**
  1. Escolher uma **boa função hash** (em função dos dados):
     - Distribui uniformemente os dados, na medida do possível (**hash uniforme**);
     - **Evita colisões**;
     - É **fácil/rápida** de computar.
  2. Estabelecer uma **boa estratégia para tratamento de colisões**.

### Hashing vs. endereçamento direto

- Hashing = **acesso direto, mas endereçamento indireto**: `h(k) != k`, em geral;
- Resolve o **uso ineficiente do espaço** do endereçamento direto;
- **Ideal: O(1) em média**, independente do tamanho do arranjo;
- Curiosidade — "hash" significa (Webster's New World Dictionary): 1) fazer picadinho de carne e vegetais para cozinhar; 2) fazer uma bagunça.

## 6.3 Exemplo de função hash

Técnica simples e muito utilizada, que produz bons resultados:

- Para **chaves inteiras**: calcular o **resto da divisão `k % B`** (o resto indica a posição de armazenamento);
  - `k` = valor da chave, `B` = tamanho do espaço de endereçamento;
- Para **chaves tipo string**: tratar cada caractere como um **valor inteiro (ASCII)**, **somá-los** e pegar o **resto da divisão por `B`**;
- **`B` deve ser primo, preferencialmente.**

### Exemplo do material (chaves inteiras)

Seja `B` um arranjo de **7 elementos**; inserção dos números **1, 5, 10, 20, 25, 24**:

```
1  % 7 = 1
5  % 7 = 5
10 % 7 = 3
20 % 7 = 6
25 % 7 = 4
24 % 7 = 3   <- COLISÃO com o 10 (mesmo bucket 3)
```

![Tabela hash de 7 posições (exemplo)](img/hashing-exemplo-tabela.png)
![Exemplo com colisão (24 e 10 no bucket 3)](img/hashing-exemplo-colisao.png)

### Exemplo com string

- Seja `B` um arranjo de **13 elementos**:
  - `LOWEL = 76 79 87 69 76` (códigos ASCII);
  - `L + O + W + E + L = 387`;
  - `h(LOWEL) = 387 % 13 = 10`.

> **Qual a ideia por trás da função hash que usa o resto?** Os elementos sempre caem no intervalo **entre 0 e n-1**. (Perguntas do material: outras funções hash? Como tratar colisões?)

### Fator de carga

- Pergunta: armazenando `n` elementos em uma tabela de `m` posições, qual o número esperado de elementos por posição?
- **Fator de carga: `α = n/m`.**

## 6.4 Funções hash: escolhas

- Às vezes, deseja-se que **chaves próximas sejam armazenadas em locais próximos**:
  - Exemplo: em um **compilador**, os identificadores de variáveis **`pt` e `pts`**;
- Normalmente, **não se quer** tal propriedade:
  - Questão da **aleatoriedade aparente** → hash uniforme, com **menor chance de colisão**;
- A função hash escolhida deve **espelhar o que se deseja**.

## 6.5 Tipos de hashing

1. **Estático:** o espaço de endereçamento **não muda**;
   - **Fechado:** permite armazenar um conjunto de informações de tamanho **limitado**:
     - Técnicas de **rehash** para tratamento de colisões: **overflow progressivo**, **2ª função hash**;
   - **Aberto:** permite armazenar um conjunto de informações de tamanho **potencialmente ilimitado**:
     - **Encadeamento** de elementos para tratamento de colisões.
2. **Dinâmico:** o espaço de endereçamento **pode aumentar**.

### Hashing estático fechado (endereçamento aberto)

- Uma **tabela de buckets** é utilizada para armazenar informações — os elementos são armazenados **na própria tabela** (normalmente conhecido como **endereçamento aberto**);
- Colisões: aplicar **técnicas de rehash**:
  - **Overflow progressivo**;
  - **2ª função hash**.
- **Técnicas de rehash:**
  - Se a posição `h(k)` está ocupada, aplicar uma **função de rehash sobre `h(k)`**, que deve retornar o **próximo bucket livre**: `rh(h(k))`;
  - Características de uma **boa função de rehash**:
    - Cobrir o máximo de índices entre `0` e `B-1`;
    - Evitar **agrupamentos** de dados.
  - Além de utilizar o índice resultante de `h(k)`, pode-se usar a **própria chave `k`** e **outras funções hash**.

#### Overflow progressivo

```
rh(h(k)) = (h(k) + i) % B,  com i variando de 1 a B-1
(i é incrementado a cada tentativa)
```

- **Como saber que a informação procurada não está armazenada?** A busca percorre as posições até encontrar a chave **ou dar a volta completa** na tabela (sem encontrar).
- Esse esquema é chamado de **sondagem linear**, pois **todas as posições da tabela são checadas, no pior caso**.

![Exemplo de overflow progressivo (LOWEL)](img/hashing-overflow-progressivo.png)

**Outro exemplo — sondagem quadrática:**

```
rh(h(k)) = (h(k) + c1*i + c2*i²) % B,  com i = 1...B-1 e constantes c1 e c2
```

- Considerada **melhor que a linear**, pois evita "mais" o **agrupamento de elementos**.

**Vantagem do overflow progressivo:** simplicidade.

**Desvantagens:**
1. **Agrupamento de dados** no overflow progressivo (causado por colisões);
2. Com a **estrutura cheia** (hashing fechado), a **busca fica lenta**;
3. **Dificulta inserções e remoções**.

#### Exemplo de dificuldade: busca pelo nome "Smith"

- A busca pode ter que **percorrer muitos campos** (agrupamento);
- A **remoção do elemento no índice 9** pode causar uma **falha na busca** (o buraco interrompe a sequência de sondagem);
- **Solução para remoção:** **não eliminar** o elemento, mas **indicar que a posição foi esvaziada** e que a busca **deve continuar**.

![Busca por "Smith" na tabela hash](img/hashing-busca-smith.png)

#### 2ª função hash (hash duplo)

- Uso de **2 funções**:
  - `h(k)`: função hash **primária**;
  - `haux(k)`: função hash **secundária**.

```
rh(h(k)) = (h(k) + i * haux(k)) % B,  com i = 1...B-1
```

Algumas boas funções:

```
h(k)    = k % B
haux(k) = 1 + k % (B - 1)
```

- **Vantagem:** evita **agrupamento de dados**, em geral;
- **Desvantagens:**
  - Difícil achar funções hash que, ao mesmo tempo, **cubram o máximo de índices** da tabela **e evitem agrupamento**;
  - Operações de busca, inserção e remoção são **mais difíceis**.

#### Função única dependente da tentativa

Alternativamente, pode-se representar hash + rehash em uma **única função dependente do número da tentativa (i)**:

```
h(k, i) = (k + i) % B,  com i = 0...B-1
```

- A função depende de **dois fatores**: a chave `k` e a iteração `i`;
- `i = 0` na primeira execução → função hash **tradicional de divisão**;
- `i = 1...B-1` → já é a função de rehash de **sondagem linear**.

**Exercício do material (implemente uma sub-rotina de inserção com essa função):**

```c
#define B 100
#define h(k,i) (k+i)%B
int inserir(int T[], int k)
{
    int i, j;
    for (i=0; i<B; i++)
    {
        j=h(k,i);
        if (T[j]==-1)
        {
            T[j]=k;
            return(j);
        }
    }
    return(-1); //tabela já está cheia
}
```

### Hashing estático aberto

- A tabela de buckets, indo de **0 a B-1**, contém apenas **ponteiros** para uma **lista de elementos**;
- Quando há **colisão**, o sinônimo é inserido no bucket como um **novo nó da lista**;
- A **busca deve percorrer a lista**.

![Tabela de buckets (hashing aberto)](img/hashing-aberto-buckets.png)
![Buckets com listas encadeadas](img/hashing-aberto-listas.png)

- Se as listas estiverem **ordenadas**, **reduz-se o tempo de busca** — porém há **custo extra com a ordenação** (dificuldade do método);
- **Vantagens:**
  - A tabela pode receber **mais itens** mesmo quando um bucket já foi ocupado;
  - Permite **percorrer a tabela por ordem de valor hash**;
- **Desvantagens:**
  - **Espaço extra** para as listas;
  - **Listas longas** implicam em **muito tempo gasto na busca**.

### Eficiência (fechado vs. aberto)

- **Hashing fechado:**
  - Depende da técnica de **rehash**;
  - Com **overflow progressivo**, após várias inserções e remoções, o **número de acessos aumenta**;
  - A tabela **pode ficar cheia**;
  - Pode haver **mais espaço para a tabela**, pois **não são necessários ponteiros** e campos extras (como no aberto).
- **Hashing aberto:**
  - Depende do **tamanho das listas** e da **função hash**;
  - **Listas longas degradam o desempenho**;
  - **Poucas colisões** implicam em **listas pequenas**.

## 6.6 Algumas boas funções hash

- **Divisão:** `h(k) = k % m`, com `m` tendo um tamanho **primo**, de preferência;
- **Multiplicação:** `h(k) = (k * A % 1) * m`, com `A` sendo uma constante **entre 0 e 1**;
  - `(k * A % 1)` recupera a **parte fracionária** de `k * A`;
  - **Knuth** sugere `A = (√5 - 1)/2 = 0,6180...`;
- **Hash universal:** a função hash é **escolhida aleatoriamente no início de cada execução**, de forma que **minimize/evite tendências** das chaves;
  - Exemplo: `h(k) = ((A * k + B) % P) % m`;
    - `P` é um número **primo maior do que a maior chave `k`**;
    - `A` é uma constante **escolhida aleatoriamente** de `{0, 1, 2, ..., P-1}` no início da execução;
    - `B` é uma constante **escolhida aleatoriamente** de `{1, 2, ..., P-1}` no início da execução;
  - Diz-se que `h` representa uma **coleção de funções universal**.

### Hash perfeito

- **Quando não há colisão**;
- Aplicável em um cenário em que o **conjunto de chaves é estático**;
- **Exemplo:** hashing em **2 níveis**:
  - Uma primeira **função hash universal** encontra a posição na tabela, sendo que cada posição contém **outra tabela** (outro arranjo);
  - Uma **segunda função hash universal** indica a posição do elemento na nova tabela.

## 6.7 Hashing dinâmico

- O tamanho do **espaço de endereçamento** (número de buckets) **pode aumentar**;
- **Exemplo: hashing extensível** — conforme os elementos são inseridos na tabela, o **tamanho aumenta se necessário**:
  - Supondo que o número máximo de elementos por bucket é `N`, sempre que o elemento `N + 1` surgir, o **bucket é dividido** juntamente com os elementos.

![Hashing dinâmico](img/hashing-dinamico.png)

### Hashing extensível (detalhes)

- Em geral, trabalha-se com **bits**;
- Após `h(k)` ser computada, uma segunda função `f` transforma o índice `h(k)` em uma **sequência de bits** — os bits são utilizados para **indexar de fato a chave**;
  - Alternativamente, `h` e `f` podem ser **unificadas** como uma única função hash final;
- A função hash computa uma sequência de `m` bits para uma chave `k`, mas apenas os **`i` primeiros bits** (`i <= m`) do início da sequência são usados como endereço:
  - Se `i` é o número de bits usados, a tabela de buckets terá **2^i entradas**;
  - Portanto, o tamanho da tabela de buckets **cresce sempre como potência de 2**;
- `N` é o número de **nós permitidos por bucket**;
- **Tratamento de colisões:** **listas encadeadas**, em geral.

**Exemplo do material:** inicialmente, tabela vazia (`m = 4` bits, `N = 2`):

![Hashing extensível — tabela inicial](img/hashing-extensivel-inicial.png)

- Inserções: `0001`, `1001`, `1100`, `1010`:
  - Ao inserir `1010`, **N é ultrapassado** e a tabela precisa ser **rearranjada**, pois um único bit não é suficiente para diferenciar os elementos — o índice em que houve problema tem seu **bit incrementado**;
  - O número de posições (`i`) aumenta para observar a restrição de `N` e as chaves são **rearranjadas**.

![Hashing extensível — rearranjo](img/hashing-extensivel-rearranjo.png)

- **Exercício do material:** inserir os elementos `0000`, `0111` e `1000`, nesta ordem → resultado das inserções:

![Hashing extensível — exemplo de inserções](img/hashing-extensivel-exemplo.png)

### Vantagens e desvantagens do hashing dinâmico

- **Vantagens:**
  - **Custo de acesso constante**, determinado pelo tamanho de `N`;
  - A tabela **pode crescer**.
- **Desvantagens:**
  - **Complexidade extra** para gerenciar o **aumento do arranjo** e a **divisão das listas**;
  - Podem existir **sequências de inserções** que façam a tabela **crescer rapidamente**, tendo, contudo, um **número pequeno de registros**.

> **Principais desvantagens de hashing:** os elementos da tabela **não são armazenados sequencialmente** e **nem sequer existe um método prático para percorrê-los em sequência**.

## 6.8 Métodos de busca: resumo e critérios

- **Métodos estudados:** busca sequencial, busca sequencial indexada, busca binária, busca por interpolação, busca em árvores (AVLs) e **hashing**;
- **Critérios para se eleger um (ou mais) método(s):**
  - **Eficiência da busca**;
  - **Eficiência de outras operações:** inserção e remoção, listagem e ordenação de elementos;
  - **Frequência das operações** realizadas;
  - **Dificuldade de implementação**;
  - **Consumo de memória** (interna);
  - **Tempo de acesso à memória externa**.

## Exercício para fixar

**Ideia:** Implemente uma **tabela hash com hashing fechado** (endereçamento aberto) usando **sondagem linear** (`h(k,i) = (k+i) % B`, com `B` primo) e as operações de **inserção, busca e remoção** (com a marcação de posição esvaziada). Conte quantas **sondagens** cada operação realiza e teste o efeito do **fator de carga** (ex.: 10, 50 e 90% da tabela cheia). Depois, se quiser, implemente a versão **aberta** com **encadeamento** e compare o número de comparações.

**Onde escrever o código:** `resumos/codigo/exercicio-20-hashing/`

---

## Resumo rápido (tabela de comparações)

| Método | Estrutura | Pior caso | Observações |
|---|---|---|---|
| Busca sequencial | vetor ou lista | **O(n)** | Simples; com sentinela fica mais rápida (1 condição a menos) |
| Busca sequencial (ordenada) | vetor ordenado | N comp. (mal sucedida) | Caso médio N/2 (parada antecipada) |
| Busca sequencial indexada | arquivo ordenado + índice | Menos acessos | Exige ordenação e espaço extra para índices; suporta índice secundário; grupos devem caber em 1 bloco de disco; índice permite busca binária |
| Busca binária | arranjo ordenado | **O(log n)** | Muito eficiente, mas exige arranjo ordenado; inserção/remoção ineficientes (realocação); aplicável também ao índice |
| Busca por interpolação | arranjo ordenado | **O(log log n)** (uniforme); degrada p/ ~O(n) | Estimativa da posição por proporção; ótima p/ chaves uniformes, ruim p/ chaves aglomeradas |
| Árvore binária de busca | árvore binária | O(n) (pior) / O(log n) (médio) | Inserção/remoção eficientes; pior caso vira "lista" se inserir ordenado |
| Árvore AVL | árvore binária balanceada | **O(log n)** | Fator de equilíbrio -1/0/+1; tabelas dinâmicas |
| Árvore-B | árvore multidirecional balanceada | **O(log n)** | Nós com múltiplas chaves; folhas no mesmo nível; ideal para disco/blocos |
| Hashing | tabela de dispersão | **O(1)** médio | Colisões exigem rehash/encadeamento; não permite percurso sequencial |