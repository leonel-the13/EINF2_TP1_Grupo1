#ifndef EDITOR_H
#define EDITOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cmd CMD;
typedef struct editor Editor;


// Funções principais
Editor *inserirNovaLinaAntes(Editor *editor, char *texto, int *index);
Editor *inserirNovaLinhaDepis(Editor *editor, char *texto, int *index);
Editor *moverParaCima(Editor *editor);
Editor *moverParaBaixo(Editor *editor);
Editor *apagarLinha(Editor *editor, CMD *cmd, int *index);
Editor *editarLinha(Editor *editor, char *texto);
Editor *duplicarLinha(Editor *editor);
Editor *trocarLinasCima(Editor *editor);
Editor *trocarLinhaBaixo(Editor *editor);
Editor *defaser(Editor *editor, CMD *cmd, int *index);

// Funções auxiliares
Editor  *initEditor(void);
Editor  *inserirNovaLinha(Editor *editor, int *index);
Editor  *moverCursor(Editor *editor);
void    apresentar(Editor *editor);
void    remover(Editor *editor, CMD *cmd);

#endif