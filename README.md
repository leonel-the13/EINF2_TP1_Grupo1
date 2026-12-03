# EINF2_TP1_Grupo1

Editor de texto em linha de comandos, escrito em C, para o TP1 da disciplina de Estruturas de Dados (EINF2).

As linhas do texto são guardadas numa **lista duplamente ligada**. Cada nó tem o texto da linha, o número da linha e ligações para a linha anterior e a seguinte. Há também uma **pilha de comandos** (`CMD`), que vai servir para implementar a opção _Desfazer_.

## Estrutura do projeto

| Ficheiro   | Conteúdo                                                    |
| ---------- | ----------------------------------------------------------- |
| `main.c`   | Menu principal e ciclo de interação com o utilizador        |
| `editor.h` | Tipos (`Editor`, `CMD`) e protótipos das funções            |
| `editor.c` | Estruturas de dados e implementação das operações do editor |

## Compilar e executar

```bash
gcc -Wall -Wextra -o editor main.c editor.c
./editor
```

## Funcionalidades

| Opção | Operação                                           | Estado             |
| :---: | -------------------------------------------------- | ------------------ |
|   1   | Inserir nova linha (antes / depois da linha atual) | Em desenvolvimento |
|   2   | Mover cursor                                       | Por implementar    |
|   3   | Apagar linha                                       | Por implementar    |
|   4   | Duplicar linha                                     | Por implementar    |
|   5   | Trocar linha                                       | Por implementar    |
|   6   | Desfazer                                           | Por implementar    |
|   7   | Apresentar                                         | Implementado       |
|   8   | Sair                                               | Implementado       |

## Estruturas de dados

```c
typedef struct editor {
    char    *texto;      // conteúdo da linha
    int     index;       // número da linha
    CMD     *ultimoCmd;  // último comando aplicado
    Editor  *prox;       // linha seguinte
    Editor  *ant;        // linha anterior
} Editor;

typedef struct cmd {
    char    *texto;      // texto guardado para poder desfazer
    int     type;        // tipo de operação
    CMD     *prox;       // comando anterior na pilha
} CMD;
```

## Notas

O código tem comentários `[CORRIGIR]` nos pontos que ainda têm erros conhecidos, cada um com a correção proposta:

- `initEditor` acede a um ponteiro `NULL` e o programa termina com _segfault_.
- As ligações da inserção a meio da lista estão incompletas.
- Falta o `case 8` no menu, por isso a opção Sair mostra "Opção inválida".
