# EINF2_TP1_Grupo1

Editor de texto em linha de comandos, escrito em C, para o TP1 da disciplina de Estruturas de Dados (EINF2).

As linhas do texto são guardadas numa **lista duplamente ligada**, em que cada nó guarda o texto de uma linha e as ligações para a linha anterior e a seguinte. O ponteiro `editor` aponta para a linha atual, que funciona como cursor.

Para a opção _Desfazer_ existe um **histórico em pilha** (`Historico`). Antes de cada inserção ou remoção é guardada no topo da pilha uma cópia completa do texto. Desfazer tira a última cópia da pilha e repõe-na.

## Estrutura do projeto

| Ficheiro     | Conteúdo                                                   |
| ------------ | ---------------------------------------------------------- |
| `main.c`     | Menu principal e ciclo de interação com o utilizador       |
| `editor.h`   | Declaração dos tipos (`Editor`, `Historico`) e das funções |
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
|   5   | Duplicar linha                                     | Por implementar |
|   6   | Trocar linha                                       | Implementado    |
|   7   | Desfazer                                           | Implementado    |
|   8   | Apresentar                                         | Implementado    |
|   9   | Sair                                               | Implementado    |

Na opção **Apresentar**, as linhas aparecem numeradas e a linha atual (cursor) aparece marcada com `||`:

```
1 | primeira linha
2 || linha atual
3 | terceira linha
```

Comportamento do cursor:

- **Inserir antes**: o cursor fica na linha onde estava.
- **Inserir depois**: o cursor passa para a nova linha.
- **Apagar**: o cursor passa para a linha anterior ou, se não houver, para a seguinte.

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
| `apresentar`                                       | Mostra todas as linhas, a começar pela primeira                   |

Estão declaradas em `editor.h` mas ainda não estão implementadas: `moverCursor`, `moverParaCima`, `moverParaBaixo`, `duplicarLinha`, `trocarLinhas`, `trocarLinhasCima`, `trocarLinhaBaixo` e `remover`.

## Problemas conhecidos

- **Desfazer com o histórico vazio termina o programa com _segfault_.** Em `desfazer`, a condição `!historico && !*historico` devia ser `!historico || !*historico`. Além disso, a função devia devolver o `editor` atual em vez de `NULL`.
- **A opção Sair mostra também "Opcao inválida".** Falta um `break` no `case 9` de `main.c`.
- **`apagarLinha` deixa a lista inconsistente.** Não atualiza `prox->ant` da linha seguinte e não liberta `aux->texto`.
- **Fugas de memória.**
  - `editarLinha` não liberta o texto antigo.
  - Ao sair, o editor e o histórico não são libertados: `removerHistorico` existe mas ainda não é usado.
- **`adicionarHistorico` verifica a alocação errada.** Testa `novo` em vez de `novoEditor`.
- **`adicionarHistorico` ainda tem uma mensagem de depuração (`printf`)** que deve ser removida.
- **Inserir a primeira linha não fica no histórico**, porque com o editor vazio não é guardada nenhuma versão. Por isso, essa inserção não pode ser desfeita.
