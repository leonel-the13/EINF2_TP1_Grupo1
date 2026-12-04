# EINF2_TP1_Grupo1

Editor de texto em linha de comandos, escrito em C, para o TP1 da disciplina de Estruturas de Dados (EINF2).

As linhas do texto são guardadas numa **lista duplamente ligada**, em que cada nó guarda o texto de uma linha e as ligações para a linha anterior e a seguinte. O ponteiro `editor` aponta para a linha atual, que funciona como cursor.

Para a opção _Desfazer_ existe um **histórico em pilha** (`Historico`). Antes de cada inserção ou remoção é guardada no topo da pilha uma cópia completa do texto. Desfazer tira a última cópia da pilha e repõe-na.

## Estrutura do projeto

| Ficheiro     | Conteúdo                                                   |
| ------------ | ---------------------------------------------------------- |
| `main.c`     | Menu principal e ciclo de interação com o utilizador       |
| `editor.h`   | Cores ANSI, declaração dos tipos (`Editor`, `Historico`) e das funções |
| `editor.c`   | Definição das estruturas e implementação das operações     |
| `.gitignore` | Ignora binários compilados e ficheiros de IDE/sistema      |

## Compilar e executar

```bash
gcc -Wall -Wextra -o editor main.c editor.c
./editor
```

## Funcionalidades

| Opção | Operação                                           | Estado          |
| :---: | -------------------------------------------------- | --------------- |
|   1   | Inserir nova linha (antes / depois da linha atual) | Implementado    |
|   2   | Mover cursor                                       | Implementado    |
|   3   | Apagar linha                                       | Implementado    |
|   4   | Editar linha                                       | Implementado    |
|   5   | Duplicar linha                                     | Por implementar (opção comentada no `main.c`) |
|   6   | Trocar linha                                       | Implementado    |
|   7   | Desfazer                                           | Implementado    |
|   8   | Apresentar                                         | Implementado    |
|   9   | Sair                                               | Implementado    |

Na opção **Apresentar**, as linhas aparecem numeradas. A linha atual (cursor) aparece realçada a branco sobre fundo azul, e as restantes a branco. Com o editor vazio aparece `**Editor vazio.`:

```
1 | primeira linha
2 | linha atual        <- realçada a azul
3 | terceira linha
```

Comportamento do cursor:

- **Inserir antes / depois**: o cursor passa para a nova linha.
- **Mover cursor**: sobe (`1 - Antes`) ou desce (`2 - Depois`) uma linha.
- **Apagar**: o cursor passa para a linha anterior ou, se não houver, para a seguinte.
- **Trocar linha**: troca o conteúdo da linha atual com a de cima (`1 - Antes`) ou a de baixo (`2 - Depois`). O cursor fica na mesma posição, por isso deixa de apontar para o texto que foi movido.

## Cores e mensagens

As cores são códigos de escape ANSI definidos em `editor.h`:

| Macro      | Código           | Uso                                     |
| ---------- | ---------------- | --------------------------------------- |
| `VERMELHO` | `\033[1;31m`     | Mensagens de erro                       |
| `VERDE`    | `\033[1;32m`     | Mensagens de sucesso                    |
| `AZUL`     | `\033[1;34m`     | Títulos dos menus                       |
| `BRANCO`   | `\033[1;37m`     | Opções dos menus e linhas do texto      |
| `HILIHGT`  | `\033[1;37;44m`  | Realce da linha atual (branco sobre azul) |
| `REPOR`    | `\033[0m`        | Repõe a cor original do terminal        |
| `LIMPAR`   | `\033c`          | Limpa o ecrã antes de mostrar o resultado de uma operação |

As mensagens coloridas são escritas com `mensagem(cor, texto)`, que imprime a cor, o texto e no fim `REPOR`. A cor é sempre o **primeiro** argumento.

## Estruturas de dados

```c
typedef struct editor {
    char      *texto;   // conteúdo da linha
    Editor    *prox;    // linha seguinte
    Editor    *ant;     // linha anterior
} Editor;

typedef struct ht {
    Editor    *versao;  // cópia do texto, com o cursor na linha que estava ativa
    Historico *prox;    // versão anterior na pilha
} Historico;
```

As estruturas estão definidas em `editor.c` e o `editor.h` só as declara (tipos opacos). Assim, o `main.c` só pode manipular o editor através das funções públicas.

## Funções

| Função                                             | Descrição                                                         |
| -------------------------------------------------- | ----------------------------------------------------------------- |
| `inserirNovaLinha`                                 | Pergunta a posição e o texto, guarda o histórico e insere a linha |
| `inserirNovaLinhaAntes` / `inserirNovaLinhaDepois` | Inserem um nó antes / depois da linha atual                       |
| `apagarLinha`                                      | Guarda o histórico e remove a linha atual                         |
| `editarLinha`                                      | Substitui o texto da linha atual                                  |
| `desfazer`                                         | Repõe a última versão guardada no histórico                       |
| `adicionarHistorico`                               | Faz uma cópia completa da lista e coloca-a no topo da pilha       |
| `moverCursor`                                      | Pergunta a direção e move o cursor                                |
| `moverParaCima` / `moverParaBaixo`                 | Devolvem a linha anterior / seguinte, se existir                  |
| `trocarLinhas`                                     | Pergunta a direção e troca a linha atual com a vizinha            |
| `trocarLinhasCima` / `trocarLinhasBaixo`           | Trocam os nós da linha atual e da anterior / seguinte             |
| `apresentar`                                       | Mostra todas as linhas, a começar pela primeira, com a atual realçada |
| `mensagem`                                         | Imprime uma mensagem com a cor indicada                           |
| `remover`                                          | Liberta o editor e o histórico ao sair                            |

Só `duplicarLinha` está declarada em `editor.h` mas ainda não está implementada.

## Problemas conhecidos

- **Desfazer com o histórico vazio apaga o texto atual.** `desfazer` devolve `NULL` em vez do `editor` atual, por isso o `main.c` perde a lista (e a memória fica por libertar).
- **Inserir a primeira linha não fica no histórico**, porque com o editor vazio não é guardada nenhuma versão. Por isso, essa inserção não pode ser desfeita.
- **`inserirNovaLinha` guarda o histórico antes de validar a opção.** Uma opção inválida cria uma entrada no histórico sem que nada tenha mudado.
- **Editar e trocar linhas não ficam no histórico**, por isso não podem ser desfeitos.
- **`editarLinha` tem uma fuga de memória:** não liberta o texto antigo antes do `strdup`.
- **`adicionarHistorico` verifica a alocação errada.** Testa `novo` em vez de `novoEditor`.
- **Mensagens inconsistentes.**
  - `moverParaBaixo` diz "acima" em vez de "abaixo".
  - `moverCursor`, `moverParaCima`, `moverParaBaixo` e o erro de `apagarLinha` usam `printf` sem cor (e o de `apagarLinha` não tem `\n`).
  - "incerida" devia ser "inserida".
