# Instruções do projeto (EDA-2)

Disciplina **Estruturas de Dados 2** (EDA2/UnB, Prof. Maurício Serrano). O projeto guarda **resumos** do material de aula, **traços "passo a passo"** (foco da prova) e **pastas de exercícios** de código.

## Workflow geral

- A pasta `material-base/` contém os materiais originais das aulas (PDF, ODP, ZIP), **organizados por módulo** (`1-Algoritmos-de-Busca/`, `2-Algoritmos-de-Ordenação/`, `3-Árvores/`; o plano de ensino fica na raiz). Ela é **constantemente atualizada** pelo usuário. **Sempre consultá-la** antes de gerar qualquer resumo, para saber o que já existe e o que ainda falta.
- A prova do professor **não cobra código**: ele escolhe um algoritmo, dá valores e pede o **processo completo à mão** (como "debugar o código"). Por isso, os arquivos de `passo-a-passo/` são o material principal de estudo.
- Responder sempre em **português (pt-BR)**.
- **NUNCA implementar o código dos exercícios sem o usuário pedir.** Apenas descrever a ideia e criar a pasta.
- **NUNCA commitar/pushar sem o usuário pedir.**

## Estrutura de pastas

```
AGENTS.md            <- este arquivo (instruções do projeto)
.gitignore           <- ignora binários compilados (*.exe, *.o, ...)
material-base/       <- materiais originais das aulas (conteúdo nunca modificado), por módulo:
  1-Algoritmos-de-Busca/
  2-Algoritmos-de-Ordenação/
  3-Árvores/
  Plano_de_Ensino... <- administrativo (raiz)
resumos/
  <N>-<nome>.md      <- um resumo por material, prefixo numérico na ordem de estudo
  passo-a-passo/     <- traços (debug/execução passo a passo) para a prova, sem código
    1-Algoritmos-de-Busca/
    2-Algoritmos-de-Ordenação/
    3-Árvores/
  img/               <- imagens extraídas dos materiais, referenciadas nos resumos
  codigo/
    exercicio-N-<tema>/   <- uma pasta por exercício de fixação
```

## Como ler os materiais (ferramentas)

- **PDF:** extrair texto com **PyMuPDF (`fitz`)** — o modelo **não lê PDF/imagem diretamente**. Extrair texto página a página para um arquivo temporário (UTF-8) e, se necessário, imagens com `page.get_images(full=True)` + `Pixmap` para PNG. Páginas podem ser renderizadas com `page.get_pixmap(dpi=150)`.
- **ODP (LibreOffice Impress):** é um ZIP; ler `content.xml` e iterar `draw:page` (slides), extraindo `text:p` (textos) e as imagens de `Pictures/`.
- **ZIP com HTML** (artigos antigos de algoritmos): extrair e converter com `html.parser`; links antigos podem estar mortos.
- **Código que está em imagem** (screenshot de slide): usar **OCR** (`pytesseract` + Tesseract em `C:\Program Files\Tesseract-OCR\tesseract.exe`, com upscaling 3–6x).
- **GIFs de execução** animam no preview de Markdown do VS Code — ótimos para incluir nos resumos.
- Imagens extraídas vão para `resumos/img/` com **nomes descritivos** e são referenciadas com `![descricao](img/<arquivo>)`.
- Traços devem ser **validados por simulação** (Python) antes de escrever no md.

## Resumos (`resumos/`)

1. Criar um arquivo `<N>-<nome>.md` para cada material de `material-base/` ainda não resumido, com **prefixo numérico indicando a ordem de estudo** (ex.: `1-ICC2_12_Busca.md`, `2-Algoritmos de Ordenação 1.md`, `3-Algoritmos de Ordenação 2.md`, `4-Heap Sort.md`, `5-Merge Sort.md`, `6-Counting Sort.md`, `7-Radix Sort.md`). Novos resumos entram no fim (próximo número livre), salvo pedido do usuário.
2. Conteúdo em pt-BR, detalhado e fiel ao material (terminologia, algoritmos, complexidades, exemplos).
3. Incluir os algoritmos em blocos de código, mantendo a forma original dos slides; se o código estiver só em imagem, transcrever via OCR e/ou incluir a imagem.
4. Ao fim de cada "conteúdo" (seção principal), adicionar `## Exercício para fixar` com a ideia e o caminho da pasta do código.
5. Para cada exercício, criar a pasta `resumos/codigo/exercicio-N-<tema>/` e referenciá-la no resumo.
6. Ao final da tarefa, informar quais materiais ainda não foram resumidos.

## Traços passo a passo (`resumos/passo-a-passo/`)

- Separados por módulo: `1-Algoritmos-de-Busca/` e `2-Algoritmos-de-Ordenação/`; um md por algoritmo, numerados.
- **Só traço de execução (estilo debugar à mão), sem código**, com **pelo menos 2 exemplos** por algoritmo — usando os **valores dos exemplos do professor** quando existirem.
- Formato estabelecido:
  - No topo, bloco **"Fórmulas importantes"** **fora do traço** (fórmulas/regras de cada passo).
  - Abaixo, os exemplos em blocos de código com o **estado do vetor a cada passo** (comparações, decisões, deslocamentos/trocas e inserções).
- Convenções dos traços:
  - `i`, `j` e números dentro de `V[...]` são **índices**; `c` e números depois do `=` são **valores**.
  - Mostrar a checagem `j >= h` (Shell Sort) sempre que o `j` muda.
  - Se valor e índice puderem se confundir, usar valores **×10** (didático) e anotar a convenção.
  - O primeiro exemplo pode ser detalhado (derivação de subvetores etc.); os demais ficam compactos, no mesmo pique.

## Exercícios (`resumos/codigo/`)

- Uma pasta `exercicio-N-<tema>/` por exercício de fixação, referenciada no resumo correspondente.
- Código só é escrito (ou ajustado) quando o usuário pedir; ao criar exemplos, preferir o estilo simples do usuário.

## Git

- Repositório privado: **https://github.com/IsaacLusca/EDA-2-Resumos** (remote `origin`, branch `main`).
- Fluxo: `git add .` -> `git commit -m "..."` -> `git push` — **somente quando o usuário pedir**.
- `.gitignore` ignora binários compilados; executáveis de teste não devem ser versionados.

## Estado atual (out/2026)

- Resumos prontos:
  - `1-ICC2_12_Busca.md` — completo (sequencial, binária, interpolação, árvores, hashing)
  - `2-Algoritmos de Ordenação 1.md` — selection, insertion, bubble
  - `3-Algoritmos de Ordenação 2.md` — shell, bucket, quick
  - `4-Heap Sort.md`, `5-Merge Sort.md`, `6-Counting Sort.md`, `7-Radix Sort.md` (LSD + seção MSD complementar)
  - `8-Arvore AVL.md` — AVL (definição, FB, rotações, casos 1 e 2)
  - `9-Árvore Vermelho e Preto.md` — rubro-negra (propriedades, rotações, inserção com casos 1–3, remoção resumida)
  - `Prova 1.md` — questões da prova resolvidas (hashing com remoção; shell 16 simplificado)
- Passo-a-passo: 5 arquivos de busca, 11 de ordenação e 2 de árvores (pasta `3-Árvores/`), **todos com bloco "Fórmulas importantes"** e traços validados por simulação.
  - Hashing: inserção com colisão, string, **busca+remoção (lápide)**, busca mal-sucedida, **hash duplo**, **encadeamento** e **dinâmico/extensível**.
  - Interpolação: exemplo de chave **fora do intervalo** (`x < V[inf]`).
  - Busca em árvores: BST, fator AVL e **busca em árvore-B**.
  - Heap: build, ordenação e **inserção (subir)**.
  - Árvores AVL: rotação simples (casos espelhados) e dupla. Rubro-negra: inserção com casos 1, 2 e 3 (incluindo espelhados).
- Exercícios 1–23 com pastas criadas; implementados pelo usuário até agora: `exercicio-2-busca-sequencial/`.
- **Pendente de material:** Radix Sort MSD (o professor só forneceu LSD); Módulo 4 (Grafos) do plano de ensino.
