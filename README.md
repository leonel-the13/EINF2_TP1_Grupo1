# EINF2_TP1_Grupo1

Editor de texto em linha de comandos feito em C, para o TP1 de Estruturas de Dados.

Turma: EINF3_T2 – Engenharia Informática

Grupo:

- Hercules Vanda – 20250168
- Irene Perez – 20250460
- Victor Kangombe – 20221987

## Compilar e executar

```bash
gcc -Wall -Wextra -o editor main.c editor.c
./editor
```

## Ficheiros

- `main.c` – menu principal
- `editor.h` – cores e declaração dos tipos e funções
- `editor.c` – estruturas e implementação das operações

## Como funciona

Cada linha do texto é um nó de uma lista duplamente ligada (`Editor`), com o texto e as ligações para a linha anterior e a seguinte. O ponteiro `editor` aponta para a linha atual, que serve de cursor.

Para o Desfazer usamos uma pilha (`Historico`). Antes de inserir ou apagar, guardamos uma cópia de todo o texto no topo da pilha. Desfazer tira essa cópia e repõe-na.

As estruturas estão definidas em `editor.c`, por isso o `main.c` só mexe no editor através das funções de `editor.h`.

## Menu

1. Inserir nova linha, antes ou depois da atual. O cursor passa para a linha nova.
2. Mover cursor uma linha para cima ou para baixo.
3. Apagar linha. O cursor vai para a linha anterior ou, se não houver, para a seguinte.
4. Editar linha.
5. Duplicar linha (ainda não implementado, está comentado no `main.c`).
6. Trocar a linha atual com a de cima ou a de baixo. O cursor fica na mesma posição.
7. Desfazer.
8. Apresentar o texto. As linhas aparecem numeradas e a atual fica realçada a azul.
9. Sair. Liberta a memória do editor e do histórico.

## Cores

As cores são códigos ANSI definidos em `editor.h`: vermelho para erros, verde para sucesso, azul para títulos e branco para as opções. A linha atual usa `HILIHGT` (branco sobre azul).

As mensagens são escritas com `mensagem(cor, texto)`. A cor vai sempre primeiro.

## Problemas conhecidos

- Desfazer com o histórico vazio devolve `NULL` e perde o texto atual.
- A primeira linha inserida não fica no histórico, por isso não pode ser desfeita.
- Uma opção inválida em Inserir cria na mesma uma entrada no histórico.
- Editar e trocar linhas não ficam no histórico.
- `editarLinha` não liberta o texto antigo.
- `adicionarHistorico` verifica `novo` em vez de `novoEditor` depois do `malloc`.
- Ao mover o cursor para além da primeira ou da última linha, a mensagem de erro é apagada e aparece "Linha movida com sucesso". A mensagem de `moverParaBaixo` diz "acima" em vez de "abaixo".
