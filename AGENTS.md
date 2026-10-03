# Instruções do projeto (EDA-2)

## Workflow de resumos de material de aula

- A pasta `material-base/` contém os PDFs das aulas (slides). Ela é constantemente atualizada pelo usuário: **sempre consultá-la** antes de gerar qualquer resumo, para saber quais materiais já existem e quais ainda não foram resumidos.
- PDFs são lidos extraindo o texto com PyMuPDF (`fitz`) via Python. O modelo não lê PDF/imagem diretamente; extrair texto página a página para um arquivo temporário e, se necessário, extrair as imagens com `page.get_images(full=True)` + `Pixmap` para arquivos PNG.

## Estrutura de pastas

```
AGENTS.md            <- este arquivo
material-base/       <- PDFs originais (nunca modificar)
resumos/
  <N>-<nome>.md      <- um resumo em Markdown por material, com prefixo numérico na ordem de estudo
  passo-a-passo/     <- traços (debug/execução passo a passo) para a prova, sem código, separados por módulo:
    1-Algoritmos-de-Busca/
    2-Algoritmos-de-Ordenação/
  img/               <- imagens extraídas dos PDFs, referenciadas nos resumos
  codigo/
    exercicio-N-<tema>/   <- uma pasta por exercício de fixação
```

## Regras para gerar resumos

1. Criar um arquivo `.md` em `resumos/` para cada material de `material-base/` ainda não resumido, usando o nome base do material com **prefixo numérico indicando a ordem de estudo** (ex.: `1-ICC2_12_Busca.md`, `2-Algoritmos de Ordenação 1.md`, `3-Algoritmos de Ordenação 2.md`, `4-Heap Sort.md`, `5-Merge Sort.md`, `6-Counting Sort.md`, `7-Radix Sort.md`). Ao adicionar um novo resumo, escolher o próximo número livre respeitando a sequência de estudo (novos materiais entram no fim, salvo pedido do usuário).
2. Resumo em português (pt-BR), detalhado, fiel ao conteúdo do PDF (terminologia, algoritmos, complexidades, exemplos).
3. Incluir os algoritmos do PDF em blocos de código, mantendo a forma original dos slides.
4. Se o PDF tiver figuras relevantes, extraí-las para `resumos/img/` com nomes descritivos e referenciá-las no Markdown com `![descricao](img/<arquivo>.png)`.
5. Ao fim de cada "conteúdo" (seção principal do resumo), adicionar um bloco `## Exercício para fixar` com a **ideia** de um exercício de código.
6. Para cada exercício, criar uma pasta em `resumos/codigo/exercicio-N-<tema>/` e referenciá-la no resumo como o local onde o código deve ser escrito.
7. **NUNCA implementar o código dos exercícios sem o usuário pedir.** Apenas descrever a ideia e criar a pasta.
8. Ao final da tarefa, informar ao usuário quais materiais ainda não foram resumidos, se houver.
9. Os arquivos de `resumos/passo-a-passo/` são **só traço de execução** (estilo "debugar à mão"), **sem código**, com **pelo menos 2 exemplos** por algoritmo — usando os **valores dos exemplos do professor** quando existirem. Ficam separados por módulo em subpastas (`1-Algoritmos-de-Busca/`, `2-Algoritmos-de-Ordenação/`).