#ifndef EDITOR_H
#define EDITOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct ht Historico;
typedef struct editor Editor;


// Funções auxilizares
Editor      *inserirNovaLinhaAntes(Editor *editor, char *texto);
Editor      *inserirNovaLinhaDepois(Editor *editor, char *texto);
Editor      *moverParaCima(Editor *editor);
Editor      *moverParaBaixo(Editor *editor);
Editor      *trocarLinhasCima(Editor *editor);
Editor      *trocarLinhaBaixo(Editor *editor);
Historico   *adicionarHistorico(Historico *h, Editor *editor);

// Funções principais
Editor  *initEditor(void);
Editor  *inserirNovaLinha(Editor *editor, Historico **historico);
Editor  *moverCursor(Editor *editor);
Editor  *editarLinha(Editor *editor);
Editor  *apagarLinha(Editor *editor, Historico **historico);
Editor  *trocarLinhas(Editor *editor);
Editor  *duplicarLinha(Editor *editor);
Editor  *defaser(Editor *editor, Historico *historico);
void    remover(Editor *editor, Historico *historico);
void    apresentar(Editor *editor);

#endif