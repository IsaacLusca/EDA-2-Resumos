# Instruções do projeto (EDA-2)

Disciplina **Estruturas de Dados 2** (EDA2/UnB, Prof. Maurício Serrano). O repositório guarda **resumos** do material de aula, **traços "passo a passo"** (foco da prova), **figuras SVG** das árvores e **pastas de exercícios** de código.

> **Este é o arquivo que os agentes leem (`AGENTS.md`).** Leia inteiro antes de alterar qualquer coisa. Mantenha a seção **"Estado atual"** e o **"Fluxo desta conversa"** atualizados ao terminar uma tarefa.

---

## 0. Regras de ouro

- Responder sempre em **português (pt-BR)**.
- A prova **não cobra código**: o professor escolhe um algoritmo, dá valores e pede o **processo completo à mão** (como "debugar o código"). O material principal são os `passo-a-passo/`.
- **NUNCA implementar o código dos exercícios sem o usuário pedir.** Apenas descrever a ideia e criar a pasta.
- **NUNCA commitar/pushar sem o usuário pedir.** Quando ele pedir, seguir o fluxo da seção 9.
- **Nada inventado.** Casos, traços e figuras devem ser fiéis ao material do professor. Na dúvida, **perguntar** em vez de supor.
- **Sempre validar os traços por simulação** (Python) antes de escrever no `.md`: AVL confere `FB`; rubro-negra confere as 5 regras após cada operação.
- Consultar `material-base/` antes de criar/alterar conteúdo; ele é **constantemente atualizado** pelo usuário.
- Ao terminar, informar: o que mudou, o que foi validado, o que ficou pendente e se falta material.

---

## 1. Mapa do repositório

```
AGENTS.md                 <- este arquivo (instruções dos agentes)
.gitignore                <- ignora binários compilados e logs locais do MCP
material-base/            <- materiais originais (não modificar), por módulo:
  1-Algoritmos-de-Busca/
  2-Algoritmos-de-Ordenação/
  3-Árvores/              <- AVL, rubro-negra (PDF, ZIP, Wikipedia + figuras)
  4-Grafos/               <- graphs.pdf (BFS, DFS, flood fill, SCC, topológica)
  5-complementar/         <- resumo do aluno (DOCX/PDF): casos A/B/C, fotos do quadro
  Plano_de_Ensino...pdf
resumos/
  <N>-<nome>.md           <- um resumo por material, prefixo na ordem de estudo
  passo-a-passo/
    1-Algoritmos-de-Busca/
    2-Algoritmos-de-Ordenação/
    3-Árvores/
      1-arvore-avl.md
      1.1-arvore-avl.md             <- exercícios (3 sequências + gabarito com SVGs)
      2-arvore-rubro-negra.md       <- consolidação (texto) + exemplo do professor (figuras)
      2.1-arvore-rubro-negra.md     <- exercício completo (inserção 1–5 + remoção A/B/C, 52 figuras)
      2.2-arvore-rubro-negra.md     <- a sequência do 2.1 em 3 blocos de treino
      2.3-arvore-rubro-negra.md     <- exemplo do professor passo a passo (35 figuras, sequência do 2-)
      2.4-padroes-rubro-negra.md    <- padrões antes/depois de todos os casos (13 figuras)
    4-Grafos/
      1-bfs.md
      2-dfs.md
      3-flood-fill.md
      4-ordenacao-topologica.md
      5-grafos-fortemente-conectados.md
      6-simulado-grafos.md  <- 5 questões de traço + 1 conceitual (gabarito)
      6.1-grafos-enxuto.md  <- receita + traço mínimo de cada algoritmo
  img/
    avl/                  <- SVGs do Exemplo 5 do AVL (avl-ex5-*)
    rb/                   <- SVGs do RB (rb-prof-*, rb-ex21-*)
    grafos/               <- PNGs extraídas do graphs.pdf (grafos e grade do flood fill)
    *.png/.gif/.jpg       <- figuras extraídas dos materiais
  codigo/
    exercicio-N-<tema>/   <- uma pasta por exercício de fixação
```

---

## 2. Fontes e ferramentas

- **Materiais:** `material-base/` por módulo; o plano de ensino fica na raiz. Não alterar os originais.
- **Rubro-Negra:** a referência dos casos é a **Wikipedia em inglês, versão 15/10/2019 (oldid 921353757)**, salva em `material-base/3-Árvores/Red–black tree - Wikipedia.htm`. Os slides `08rb.pdf` só citam "4 casos" (Cormen) e omitem detalhes — **para RB, não usar os slides como base dos casos**.
- **AVL:** `material-base/3-Árvores/Arvore AVL.pdf`; convenção dos exemplos: **`FB = Hd − He`** (altura direita menos esquerda), `nil = 0`, folha = 1, nó = `1 + max(He, Hd)`.
- **Complemento do aluno:** `material-base/5-complementar/EDA2.docx` (e PDF) — resumo de aula com os **casos A/B/C** da remoção RB e fotos do quadro. Usar como **apoio/confirmação**; a fonte primária de RB continua a Wikipedia (oldid 921353757).
- **Ferramentas:** PyMuPDF (`pymupdf`; `fitz` ainda funciona, mas está depreciado) para PDF; ODP é ZIP (`content.xml`); OCR com `pytesseract` + Tesseract (`C:\Program Files\Tesseract-OCR\tesseract.exe`, upscaling 3–6x); Pillow disponível. **Não há Graphviz nem Mermaid** no ambiente: as figuras são **SVG geradas por Python**. Para conferir visualmente, usar **Edge headless** (`msedge --headless=new --screenshot=...`); o Playwright pode dar timeout para `file://`.
- **Imagens:** vão para `resumos/img/` (ou subpastas `avl/`, `rb/` e `grafos/`) com nomes descritivos; nos `.md` de `resumos/` usar `img/...`; nos de `resumos/passo-a-passo/3-Árvores/` ou `4-Grafos/` usar `../../img/...`.

---

## 3. Resumos (`resumos/`)

1. Um arquivo `<N>-<nome>.md` por material ainda não resumido, com prefixo numérico na ordem de estudo. Novos resumos entram no fim (próximo número livre), salvo pedido do usuário.
2. Conteúdo em pt-BR, detalhado e fiel (terminologia, algoritmos, complexidades, exemplos).
3. Incluir os algoritmos em blocos de código, mantendo a forma original dos slides; se o código estiver só em imagem, transcrever via OCR e/ou incluir a imagem.
4. Ao fim de cada "conteúdo" (seção principal), adicionar `## Exercício para fixar` com a ideia e o caminho da pasta do código.
5. Para cada exercício, criar `resumos/codigo/exercicio-N-<tema>/` e referenciá-la no resumo.
6. Ao final, informar quais materiais ainda não foram resumidos.

---

## 4. Traços passo a passo (`resumos/passo-a-passo/`)

- Separados por módulo; um `.md` por algoritmo, numerados.
- **Só traço de execução (estilo debugar à mão), sem código**, com **pelo menos 2 exemplos** por algoritmo — usando os valores do professor quando existirem.
- Formato:
  - No topo, bloco **"Fórmulas importantes"** fora do traço.
  - Abaixo, os exemplos com o **estado a cada passo** (comparações, decisões, deslocamentos/trocas, rotações).
- Convenções dos traços de vetor:
  - `i`, `j` e números dentro de `V[...]` são **índices**; `c` e números depois do `=` são **valores**.
  - Mostrar a checagem `j >= h` (Shell Sort) sempre que o `j` muda.
  - Se valor e índice puderem se confundir, usar valores **×10** (didático) e anotar a convenção.
  - O primeiro exemplo pode ser detalhado; os demais ficam compactos, no mesmo pique.

### Arquivos de árvores (estado atual)

- `3-Árvores/1-arvore-avl.md` — Exemplos 1–5; o **Exemplo 5** é o exemplo completo do professor (`7, 31, 14, 8, 13, 21; rem 14, 8; i23, 58, 24; i5, 8, 17, 22; rem 31, 24; em ordem`) em **figuras SVG**.
- `3-Árvores/2-arvore-rubro-negra.md` — regras, inserção 1–5, remoção (C1…C6; R1–R5 em texto com a numeração da Wikipedia) e **exemplo gráfico do professor (35 figuras, predecessor, estilo do quadro: troca até folha + X + A/B/C)**. O consolidado completo com 52 figuras está no 2.1.
- `3-Árvores/2.1-arvore-rubro-negra.md` — **exercício completo** com a sequência do consolidado (`i25, i40, r25, r40, i77, i13, i30, i40, r30, r13, r77, i91, i34, i78, i97, i44, r34, r40, r97, r91, i90, i72, i68, i25, r90`), em **52 figuras** passo a passo, remoções com **predecessor** no **estilo do quadro**: troca a chave do alvo até folha, **X** no removido, **A/B/C** e, dentro de C, **C1…C6**; etiquetas `N/P/G/U` e `N/P/S/SL/SR`; em ordem final `25, 44, 68, 72, 78`.
- `3-Árvores/2.3-arvore-rubro-negra.md` — **exemplo do professor** (`i25, i40, r25, r40, i77, i13, i30, i42, r30, r77, i50, i22, i33, i48, i49, r13, r22, r42`) em **35 figuras** (`rb-prof-*`), predecessor, com as explicações “Por quê?”; em ordem final `33, 48, 49, 50`.
- `3-Árvores/2.4-padroes-rubro-negra.md` — **padrões antes/depois** de todos os casos (inserção 1–5 e remoção A/B/C1–C6), com **13 figuras** `rb-padrao-*`; não é sequência, é catálogo de reconhecimento.

---

## 5. AVL — convenções

- **`FB = Hd − He`** (altura direita menos esquerda), conforme os exemplos do material.
- Alturas: `nil = 0`, folha = 1, nó = `1 + max(He, Hd)`. (Em arestas: `nil = −1`, folha = 0; a diferença e o sinal não mudam.)
- AVL exige **FB ∈ {−1, 0, +1}** em todo nó; **|FB| ≥ 2** desbalanceou.
- Depois de inserir/remover, subir do nó alterado: o **primeiro** ancestral com |FB| ≥ 2 é o nó a corrigir.
- **FB = +2** (direita pesada): filho direito com FB ≥ 0 → **simples à esquerda**; FB < 0 → **dupla** (direita no filho, esquerda no nó).
- **FB = −2** (esquerda pesada): filho esquerdo com FB ≤ 0 → **simples à direita**; FB > 0 → **dupla** (esquerda no filho, direita no nó).
- Na dupla, quem sobe é o **neto** (mediano dos três); na simples, o **filho**.
- Inserção: uma rotação (simples ou dupla) no primeiro nó desbalanceado resolve. Remoção: pode precisar repetir em ancestrais.
- Remoções do exemplo do professor: **predecessor** (maior da subárvore esquerda).
- **Figuras:** círculo só com a chave; alturas das subárvores ao lado das linhas (esquerda/direita), perto do nó; acima **`Hd − He = FB`**; vermelho = desbalanceado, laranja = filho na direção do peso, verde = nova raiz local; pares antes/depois nas rotações. Imagens em `resumos/img/avl/avl-ex5-*`.
- Resumo: `resumos/8-Arvore AVL.md`.

---

## 6. Rubro-Negra — convenções e casos

### Regras (ordem do professor — decorar)

1. Todo nó é **vermelho ou preto**.
2. Toda folha **`nil` é preta**.
3. A **raiz é preta**.
4. **Vermelho não pode ter filho vermelho**.
5. Todo caminho de um nó até as folhas tem o **mesmo nº de nós pretos**.

> `nil` é o sentinela preto; **na prova, desenhe os `nil`**. O professor comentou que `null` é "ruim".

### Inserção (Wikipedia, 5 casos)

- **N = nó recém-inserido** (o `z`); ele entra **vermelho**.
- **1:** N é a raiz → pinta de preto.
- **2:** pai preto → nada.
- **3:** tio vermelho → pai/tio pretos, avô vermelho, sobe para o avô.
- **4:** tio preto e N é filho interno → rotação no pai → vira 5.
- **5:** tio preto e N é filho externo → pai preto, avô vermelho, rotação no avô → termina.
- Espelhados para pai à direita. A versão compacta do Cormen chama 3/4/5 de 1/2/3.

### Remoção (Wikipedia, 6 casos + simples)

- **N** = filho que sobe já na nova posição (muitas vezes `nil`, o "buraco"); **P** = pai; **S** = irmão; **SL/SR** = filhos de S. O nó removido é o que leva **X**.
- **Nó removido vermelho** → nada.
- **Nó removido preto + filho que sobe vermelho** → repinta o filho de preto.
- **Nó removido e filho pretos** → casos:

| Caso | Situação | Ação |
|---|---|---|
| **1-rem** | N é a nova raiz | termina |
| **2-rem** | S vermelho | troca cores P/S + rotação em P (esquerda se N filho esquerdo; direita se direito); **vai para 4/5/6** (P fica vermelho, então o 3-rem não se aplica) |
| **3-rem** | P, S e filhos de S pretos | S vira vermelho; o problema sobe para P e **recomeça no caso 1** com P |
| **4-rem** | S e filhos pretos, P vermelho | troca cores S/P → termina |
| **5-rem** | S preto, SL vermelho, SR preto (N filho esquerdo) | rotação à direita em S + troca cores de S com o novo pai (SL) → vira 6-rem |
| **6-rem** | S preto, SR vermelho (N filho esquerdo) | rotação à esquerda em P + troca cores P/S + SR vira preto → termina |

- **N filho direito:** casos 2/5/6 espelhados.
- O **caso 3 é o único que repete** (sobe o problema); no máximo 3 rotações no total.
- **Letras do professor (confirmadas no material do aluno):**
  - **A** = nó removido **vermelho** (remove; nada a fazer).
  - **B** = nó removido **preto** com **filho que sobe vermelho** (repinta o filho de preto).
  - **C** = nó removido e filho **pretos** (déficit de preto) → casos **C1…C6** (Wikipedia: 1-rem…6-rem).
  - O professor exige **numerar o caso** (A/B/C; dentro de C, C1…C6).
  - **Cuidado:** o **C6 isolado é uma rotação simples em P**; a “dupla” é a sequência **C5 → C6**. O material do aluno chama o conjunto de “rotação dupla”, mas o C6 sozinho não é duplo.
- **Convenção de remoção:** o exemplo consolidado (texto) em `2-` usa **sucessor**; o exemplo do professor e o `2.1` usam **predecessor**. Isso muda qual nó é removido fisicamente, **não** a definição dos casos.
- **Estilo do 2.1/2.2 (quadro):** a remoção **troca a chave** do alvo com o predecessor (ou com o filho, se houver um só) **até virar folha**, marca **X** no alvo e classifica **A** (folha vermelha) ou **C** (folha preta). Por isso **B não aparece** no exemplo (é teórico: nó removido preto + filho que sobe vermelho). Dentro de C, os sub-casos são **C1…C6** (sem “-rem”). As figuras levam etiquetas `N/P/G/U` na inserção e `N/P/S/SL/SR` na remoção, além da faixa do caso.
- **N na inserção** = nó inserido; **N na remoção** = substituto/déficit (o filho que sobe na nova posição; frequentemente `nil`). O removido é o nó com **X**.

### Exemplos e figuras

- **Exemplo do professor** (`2-`, seção "Exemplo do professor — trace gráfico"): `i25, i40, r25, r40, i77, i13, i30, i42, r30, r77, i50, i22, i33, i48, i49, r13, r22, r42`; remoções com **predecessor** e **estilo do quadro** (troca até folha + X + A/B/C); 35 figuras `resumos/img/rb/rb-prof-*`.
- **Exercício 2.1** (`2.1-arvore-rubro-negra.md`): sequência do consolidado; **predecessor**; 52 figuras `resumos/img/rb/rb-ex21-*`; **estilo do quadro**: troca do alvo até folha, X, A/B/C, C1…C6; em ordem final `25, 44, 68, 72, 78`.
- **Estilo das figuras RB:** círculo com a chave; **vermelho/preto** = cor; **`nil`** = bolinha preta "nil"; **borda azul** = nó recém-inserido; **borda verde** = nó que subiu na troca; **borda laranja** = nós do caso atual; **X vermelho** = nó removido; **etiquetas** `N/P/G/U` (inserção) e `N/P/S/SL/SR` (remoção); **faixa no topo** = caso. Passo a passo: primeiro o nó entrando **vermelho**, depois **cada caso** aplicado (não mostrar só o estado final).
- Resumo: `resumos/9-Árvore Vermelho e Preto.md` (§4.3 inserção, §5.1 remoção).

---

## 7. Figuras SVG — como gerar e validar

- As figuras são **SVG** (texto, nítido, escala). O preview do VS Code renderiza; o GitHub também.
- **Não editar SVG à mão**: se o traço mudar, regenerar a partir da simulação.
- **Como foram geradas:** simulador Python (AVL/RB) produz os estados; um renderizador Python desenha círculos/arestas/cores; salva em `resumos/img/avl/` ou `resumos/img/rb/`; o `.md` referencia as imagens.
- **Nomes:** `avl-ex5-XX-<passo>.svg`; `rb-prof-XX-<op>-<tag>.svg`; `rb-ex21-XX-<op>-<tag>.svg`.
- **Validação:** conferir XML (`xml.etree.ElementTree`), referências do `.md` (todas existem) e renderizar algumas com **Edge headless** (`msedge --headless=new --screenshot=... "file:///..."`) para inspeção visual. O Playwright pode falhar com `file://` neste ambiente.
- **Geradores:** os scripts usados ficaram em `C:\Users\lucas\AppData\Local\Temp\opencode\m3\` (não versionados). Para regenerar, recriar o simulador/renderizador seguindo as convenções acima; se o usuário quiser, versionar os scripts em `resumos/img/...` (adaptar caminhos absolutos).
- **Gerador do 1.1:** `C:\Users\Isaac\AppData\Local\Temp\opencode\gen_avl_11.py` (simulador AVL + renderer SVG no estilo do Exemplo 5; não versionado). O gerador antigo do Exemplo 5 não está nesta máquina.
- **Gerador do 2.1/2.2:** `C:\Users\Isaac\AppData\Local\Temp\opencode\rb_gen.py` (simulador RB com snapshots), `rb_render3.py` (renderer com etiquetas, X e faixa do caso) e `gen_rb_21.py` (sequência, nomes e manifest); não versionados. As 52 figuras `rb-ex21-*` são geradas nessa ordem; `rb-ex21-05-r25-fim.svg` substituiu o antigo `05-r25-repinta.svg`.
- **Gerador do 2- (35 figuras):** `gen_rb_prof.py` (mesma simulação/renderização, sequência do professor); `rb-prof-05-r25-fim.svg` e `rb-prof-33-r22-fim.svg` substituíram os antigos `repinta`.
- **Tamanho:** as figuras têm `nil` (RB) e podem ficar largas; é normal. Mantê-las em uma figura por operação/caso, não em painel único.

---

## 8. Exercícios (`resumos/codigo/`)

- Uma pasta `exercicio-N-<tema>/` por exercício, referenciada no resumo.
- Código só é escrito/ajustado quando o usuário pedir; preferir o estilo simples do usuário.
- Exercícios 1–24 referenciados nos resumos; `exercicio-24-grafos/` criado com `README.md` (roteiro, sem código); implementado pelo usuário: `exercicio-2-busca-sequencial/`.

---

## 9. Git

- Repositório privado: **https://github.com/IsaacLusca/EDA-2-Resumos** (`origin`, branch `main`).
- Fluxo: `git add ...` -> `git commit -m "..."` -> `git push` — **somente quando o usuário pedir**.
- Mensagens de commit curtas, em pt-BR sem acentos (estilo do repo), descrevendo o material.
- `.gitignore` ignora **binários compilados** (`*.exe`, `*.o`, `*.obj`, `*.out`, `*.class`), arquivos de sistema (`Thumbs.db`, `.DS_Store`) e `.playwright-mcp/` (logs locais). **Nada importante está ignorado**: os `.cpp` dos exercícios, os materiais, os `.md` e os SVGs são versionados; os `.exe` são apenas build local.
- **Vídeos:** o zip `material-base/4-Grafos/OneDrive_1_27-11-2026.zip` (~1,4 GB, 8 aulas de grafos) **não deve ser commitado** (acima do limite do GitHub); mantenha-o local. O `graphs.pdf` (~1,4 MB) é material normal e pode ser versionado.
- Antes de commitar: `git status --short`, conferir referências de imagens, fences dos `.md`, e validar os traços.
- Depois do push: conferir `git status` limpo e informar o hash.

---

## 10. Estado atual (nov/2026)

- **Resumos:** `1-ICC2_12_Busca.md` (completo), `2-Algoritmos de Ordenação 1.md`, `3-Algoritmos de Ordenação 2.md`, `4-Heap Sort.md`, `5-Merge Sort.md`, `6-Counting Sort.md`, `7-Radix Sort.md` (LSD + MSD complementar), `8-Arvore AVL.md`, `9-Árvore Vermelho e Preto.md`, `10-Grafos.md` (BFS, DFS, flood fill, SCC e ordenação topológica), `Prova 1.md`; o simulado de grafos foi movido para `passo-a-passo/4-Grafos/6-simulado-grafos.md`.
- **Passo-a-passo:** 5 de busca, 11 de ordenação, 5 de árvores e **5 de grafos + 1 simulado + 1 versão enxuta**:
  - `1-arvore-avl.md` — Exemplos 1–5; **23 SVGs** em `resumos/img/avl/` (`avl-ex5-*`).
  - `1.1-arvore-avl.md` — **3 exercícios mistos** (inserções + remoções; simples, dupla, FB 0, propagação) com sequências, gabarito passo a passo e **67 SVGs** (`avl-ex11-*`).
  - `2-arvore-rubro-negra.md` — tabela de inserção 1–5 e remoção C1…C6; R1–R5 em texto (numeração da Wikipedia); exemplo gráfico do professor (35 SVGs `rb-prof-*`, predecessor, estilo do quadro); o consolidado completo aponta para o 2.1.
  - `2.1-arvore-rubro-negra.md` — exercício completo (52 SVGs `rb-ex21-*`, predecessor; **estilo do quadro**: troca até folha, X, A/B/C, C1…C6, etiquetas; em ordem `25, 44, 68, 72, 78`).
  - `2.2-arvore-rubro-negra.md` — a mesma sequência do 2.1 em **3 blocos de treino**, com árvores iniciais limpas (`rb-ex22-inicial-2/3`, `rb-ex22-final`) e gabarito usando os 52 SVGs.
  - `2.3-arvore-rubro-negra.md` — **exemplo do professor** em passo a passo standalone (35 SVGs `rb-prof-*`, predecessor, explicações “Por quê?”; em ordem `33, 48, 49, 50`).
  - `2.4-padroes-rubro-negra.md` — **padrões antes/depois** de todos os casos, com **13 SVGs** `rb-padrao-*` (inserção 1–5; remoção A/B/C1–C6).
  - **RB — casos A/B/C:** confirmados (A = nó removido vermelho; B = nó removido preto + filho que sobe vermelho; C = nó removido e filho pretos → C1…C6). No exemplo do 2.1/2.2 só aparecem A e C (o alvo é trocado até folha); B é teórico. Foto do quadro em `resumos/img/rb/rb-casos-abc-quadro.jpg`.
  - **Padrão dos 5 traços de grafos (1–5):** título, **A ideia em uma frase**, **Exercício**, **Receita**, **Traço**, **Resposta** e **Se pedir**, com a **figura principal do exercício** (e as figuras de resultado quando existem), sem seções paralelas. O traço usa tabela na BFS/topológica, setas `↓`/`↑` na DFS, fila/pilha no flood fill e fases na SCC.
  - `4-Grafos/1-bfs.md` — BFS no grafo de 7 nós; exercícios a partir de 1 e 4; tabela da fila com `d[u]`/`entra (d)`, esquema `bfs-esquema.svg` e, no fim, o traço no estilo do DFS com `→` (entra na fila) e `←` (sai da fila).
  - `4-Grafos/2-dfs.md` — DFS no grafo de 7 nós e no exemplo do quadro (dirigido); traço em setas `↓`/`↑`; árvore, não utilizadas, floresta e `d/f` opcional.
  - `4-Grafos/3-flood-fill.md` — grade 7×5 do slide; traços BFS e DFS em fila/pilha; ordem de pintura e grade final.
  - `4-Grafos/4-ordenacao-topologica.md` — DAG v1–v7 (sem `v4→v7`); tabela de `count`/`S`; ciclo no bloco “Se pedir”; e as versões “fila de zeros” e “DFS + término” no fim.
  - `4-Grafos/5-grafos-fortemente-conectados.md` — Kosaraju no grafo a–h; 1ª DFS com `d/f`, `post`, `G^R`, 2ª DFS e grafo das SCCs.
  - `4-Grafos/6-simulado-grafos.md` — **simulado**: 5 questões de traço (BFS, DFS, topológica, SCC, flood fill) + 1 conceitual, com gabarito; o antigo `Prova 2 - Grafos.md` virou um ponteiro para ele.
  - `4-Grafos/6.1-grafos-enxuto.md` — **versão enxuta**: receita + exercício pequeno + traço + resposta de BFS, DFS, topológica, SCC e flood fill, sem excesso de figuras; a DFS usa o **exemplo do quadro** com setas `↓` (chamada) e `↑` (retorno).
- **Figuras:** 90 AVL (23 do Exemplo 5 + 67 dos exercícios 1.1) + **91 RB** (35 do professor, usadas no 2- e no 2.3, + 52 do 2.1, ambos com etiquetas/X/A-B-C, + 3 do 2.2 + 1 do caso 1-rem) + **13 padrões** (`rb-padrao-*`) em SVG, mais a foto `rb-casos-abc-quadro.jpg`; 9 PNGs em `resumos/img/grafos/` (`grafo-bfs-dfs`, `grafo-topologico`, `grafo-topologico-final`, `grafo-scc`, `grafo-scc-tempos`, `flood-fill-grade`, `flood-fill-grade-verde`, `bfs-camadas`, `grafo-13-componentes`) + 4 SVGs (`grafo-dfs-quadro`, `grafo-bfs-5`, `grafo-scc-6`, `bfs-esquema`); além das PNG/GIF/JPG extraídas em `resumos/img/`.
- **Exercícios:** `exercicio-24-grafos/` criado com `README.md` (roteiro, sem código); implementado: `exercicio-2-busca-sequencial/`.
- **Grafos:** `material-base/4-Grafos/graphs.pdf` disponível e resumido/traçado. **Bipartição (3.4)** e **Dijkstra (4.4)** existem no PDF, mas **não estão na lista da prova** e ficaram fora.
- **Vídeos de grafos:** zip `OneDrive_1_27-11-2026.zip` (8 aulas, ~1,4 GB) **transcrito e analisado**. Achados: BFS (16:20–29:00) e DFS (03:57–13:10) resolvem o **mesmo grafo de 7 nós** dos traços; topológica resolve o **mesmo DAG v1–v7** (três versões: indução, contadores e candidatos; **sem `v4→v7`**); flood fill e componentes são **conceituais** (sem traço numérico); SCC/Kosaraju **não** foi dado (Aula 08 só cobre conectividade forte/grafo reverso; **Aula 07 ausente**).
- **Pendente de material:** Radix Sort MSD (o professor só forneceu LSD); **Aula 07 de grafos** (provável SCC/Kosaraju) não está no zip.
- **Opcional (não pedido):** aplicar o estilo SVG aos Exemplos 1–4 do AVL e aos R1–R5 do RB; versionar os geradores.

---

## 11. Fluxo desta conversa (decisões)

1. O material começou pelos resumos e traços em texto; o foco da prova é o **traço à mão**.
2. Para o RB, o professor passou a usar a **Wikipedia (oldid 921353757)**; os slides têm só 4 casos e omitem detalhes. A tabela de remoção foi refeita com os **6 casos** da Wikipedia.
3. Foi criado um **exemplo consolidado** com todos os casos (inserção 1–5 e remoção 1-rem…6-rem, com espelhados), texto e validação por simulação.
4. O usuário pediu para trocar o texto por **figuras SVG** com bolinhas, cores e números — primeiro no AVL, depois no RB.
5. No AVL, o estilo final é: círculo só com a chave; alturas das subárvores nas arestas; `Hd − He = FB` acima; antes/depois nas rotações.
6. No RB, o estilo final é: círculo com a chave; vermelho/preto; `nil` como bolinha preta; borda azul no nó inserido; laranja nos nós do caso; **passo a passo** (insere vermelho → cada caso; remoção → cada caso).
7. O usuário pediu **predecessor** nas remoções do exemplo do professor e do 2.1; o consolidado em texto ficou com sucessor. A definição dos casos não muda.
8. Foi feito o **2.1** (`2.1-arvore-rubro-negra.md`) com a sequência do consolidado, 52 figuras e todos os casos.
9. Auditoria dos 6 casos contra a Wikipedia: corrigido o **caso 2 → 4/5/6** (não 3); explicitados o caso 3 (recomeça no 1), o caso 5 (troca S com o novo pai/SL) e o caso 6 (SR preto); removida a suposição da letra **B**.
10. O usuário pediu um `AGENTS.md` completo e o commit/push.
11. O repositório foi atualizado para o `origin/main` (`d593210`) e o novo `AGENTS.md` foi lido; as alterações locais antigas (fórmulas no `0-macetes.md`, que foi removido no remoto) foram descartadas.
12. O usuário pediu o material de **grafos** da próxima prova (BFS, DFS, flood fill, SCC e ordenação topológica), filtrando AVL/RB. Foram criados `10-Grafos.md`, os 5 traços em `4-Grafos/`, 9 figuras em `img/grafos/` e o `exercicio-24-grafos/` (roteiro, sem código). Bipartição e Dijkstra ficaram fora por não estarem na lista.
13. O usuário pediu para **transcrever os vídeos e localizar exemplos resolvidos**. As 8 aulas foram transcritas em paralelo (subagentes). BFS/DFS/topológica usam o **mesmo exemplo** dos traços; flood fill/componentes não têm traço; SCC não foi dado (Aula 07 ausente). Foram incorporados: legenda de cores, "abre/fecha DFS-Visit", "aresta não utilizada", as três versões da topológica (com a correção `v4→v5`), o teste de conectividade forte, a construção de `G^R`, a seção de componentes e a nota de que flood fill/componentes são conceituais.
14. O usuário pediu o **1.1 do AVL** com sequências **mistas** (inserções + remoções intercaladas). São 3 exercícios: (1) todas as rotações de inserção + remoções que pedem simples/dupla; (2) remoções de folha/1 filho/2 filhos com simples e dupla após a remoção; (3) raiz, propagação e dupla. O gabarito tem **67 SVGs** (`avl-ex11-*`) gerados por simulador/renderizador Python no estilo do Exemplo 5 (FB, He/Hd, cores).
15. O usuário pediu o mesmo formato para **RB** e **grafos**. RB: `2.2` divide a sequência do `2.1` em **3 blocos** (com árvores iniciais limpas e os 52 SVGs existentes). Grafos: o simulado com 5 questões de traço + 1 conceitual e gabarito (BFS, DFS, topológica, SCC e flood fill) está em `passo-a-passo/4-Grafos/6-simulado-grafos.md` (o antigo `Prova 2 - Grafos.md` aponta para ele).
16. O usuário trouxe o resumo de um aluno (`material-base/5-complementar/EDA2.docx/.pdf`). Dele foram confirmados os **casos A/B/C** da remoção RB: A = nó removido vermelho; B = nó removido preto + filho que sobe vermelho; C = nó removido e filho pretos (C1…C6). Corrigida a confusão “caso 6 = dupla”: o C6 é uma rotação simples em P; a dupla é C5 → C6. Foto do quadro extraída para `resumos/img/rb/rb-casos-abc-quadro.jpg`. O bloco **Consulta rápida — RB** (5 regras, inserção 1–5, A/B/C e C1…C6) foi replicado no topo de `2-`, `2.1` e `2.2`.
17. O usuário comparou o `2.1` com o quadro e pediu o **estilo do professor**: a remoção **troca a chave** do alvo com o predecessor (ou com o filho, se houver um só) **até virar folha**, marca **X**, escreve **A/B/C** e, dentro de C, **C1…C6** (sem “-rem”); também pediu etiquetas **N/P/G/U** (inserção) e **N/P/S/SL/SR** (remoção). As **52 figuras** do `2.1` foram regeneradas por simulador/renderizador Python (`rb_gen.py`/`rb_render3.py`, em `Temp/opencode`); o `2.2` usa as mesmas. No `r25`, o quadro mostra **Caso A** (25 desce vermelho após a troca com 40); no `r40`, **Caso C**. O **`2-` também foi atualizado**: as **35 figuras** `rb-prof-*` foram regeneradas no mesmo estilo (`gen_rb_prof.py`), e o exemplo consolidado em texto (sucessor/1-rem, que conflitava no `r30`) foi substituído por um ponteiro para o `2.1`.
18. O usuário pediu o **`2.3`**: o exemplo do professor (`i25, i40, r25, r40, i77, i13, i30, i42, r30, r77, i50, i22, i33, i48, i49, r13, r22, r42`) como **passo a passo standalone**, reutilizando as 35 figuras `rb-prof-*` e as explicações “Por quê?”; em ordem final `33, 48, 49, 50`. Também pediu linguagem mais simples nos “Por quê?”: “X entra vermelho. O pai (...) é vermelho e o tio (...) é ... → Caso N”, mantendo `P/G/U/N/S/SL/SR` **nas imagens** e **sem alterá-las**.
19. O usuário pediu o **`2.4`**: um catálogo de **padrões antes/depois** de todos os casos (inserção 1–5 e remoção A/B/C1–C6), sem sequência, com **13 figuras** `rb-padrao-*` geradas por `gen_padroes.py`. Cada figura tem os painéis **ANTES** e **DEPOIS** e mostra as cores/rotações; é o material de reconhecimento rápido.
20. O usuário pediu o **`6.1-grafos-enxuto.md`**: uma versão **enxuta** dos grafos (BFS, DFS, topológica, SCC e flood fill), com **exercício pequeno + receita + traço + resposta**, sem excesso de figuras, para seguir o exercício e entender a lógica. O foco é o traço mínimo do professor; as versões detalhadas e o simulado continuam nos arquivos 1–5 e 6.
21. O usuário pediu para trocar a indentação do traço de DFS por **setas**: `↓` para a chamada (`DFS.Visit(G,u)`) e `↑` para o retorno, no estilo do quadro. O `6.1` (seção 2) e o `2-dfs.md` (novo “Exemplo do quadro”, grafo dirigido `1→4, 4→5→2, 2→6, 7→3`) passaram a usar esse formato.
22. O usuário pediu para **simplificar e unificar** os 5 traços de grafos no padrão do `6.1`: título, **A ideia em uma frase**, **Exercício**, **Receita**, **Traço**, **Resposta** e **Se pedir**, com as figuras principais dos exercícios. BFS/topológica usam tabela; DFS usa setas `↓`/`↑`; flood fill usa fila/pilha; SCC usa fases. O gabarito do simulado também foi padronizado (tabela na BFS/topológica, setas na DFS, fila/pilha no flood fill).
23. O usuário questionou a remoção das imagens e pediu para restaurá-las; as figuras principais voltaram aos 5 traços e ao simulado. Foram criadas 3 SVGs novas: `grafo-dfs-quadro` (grafo dirigido `1→4, 4→5, 4→2, 2→6, 7→3`), `grafo-bfs-5` (grafo pequeno da BFS do `6.1`) e `grafo-scc-6` (as duas SCCs do exemplo do `6.1`).
24. O usuário pediu um traço de BFS **no estilo do DFS** para comparar. No fim de `1-bfs.md` foi adicionado o bloco “A BFS no estilo do DFS (fila)”: `→` = entra no fim da fila, `←` = sai do início, indentação = camada (`d`), com a coluna `Q`; a explicação destaca que `← 1` vem antes de `→ 4,5,2` (a BFS desenfileira o pai antes de enfileirar os filhos). Também foi criado o esquema `bfs-esquema.svg` (L0/L1/L2, árvore cheia, não usadas tracejadas, distâncias e floresta) e as tabelas da BFS ganharam `d[u]`/`entra (d)`.
25. O usuário pediu versões “sem tabela” no fim de `1-bfs` (fila desenhada), `3-flood-fill` (fila desenhada), `4-ordenacao-topologica` (fila de zeros e **DFS + término**) e `5-grafos-fortemente-conectados` (DFS com setas). Também foi corrigida a imagem `grafo-scc.png`, que estava sem a seta `f→e`; o texto já tinha `f→e` e a imagem de tempos também.

---

## 12. Checklist para o próximo agente

1. Ler este arquivo, a seção "Estado atual" e os arquivos que vai alterar.
2. Consultar `material-base/` e a fonte correta (Wikipedia para RB; PDF para AVL).
3. Simular o traço e conferir: AVL (FB/alturas), RB (5 regras após cada operação). No `2.1`/`2.2`, a remoção é **troca até folha** + X + A/B/C; não reintroduzir o “repinta o filho” no `r25`.
4. Não inventar casos/letras; se algo não estiver confirmado, perguntar.
5. Se for mexer em figuras, manter o estilo e regenerar a partir da simulação; conferir XML e referências.
6. Não implementar código de exercício sem pedido.
7. Não commitar/pushar sem pedido; quando pedido, seguir a seção 9.
8. Atualizar "Estado atual" e "Fluxo desta conversa" ao terminar.
