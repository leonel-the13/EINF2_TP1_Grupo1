#ifndef EDITOR_H
#define EDITOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// cores 
#define REPOR "\033[0m"
#define LIMPAR "\033c"
#define VERMELHO "\033[1;31m"
#define VERDE "\033[1;32m"
#define AZUL "\033[1;34m"
#define BRANCO "\033[1;37m"
#define HIGHLIGHT "\033[1;37;44m"

typedef struct ht Historico;
typedef struct editor Editor;


// Funções auxilizares
Editor      *inserirNovaLinhaAntes(Editor *editor, char *texto);
Editor      *inserirNovaLinhaDepois(Editor *editor, char *texto);
Editor      *moverParaCima(Editor *editor);
Editor      *moverParaBaixo(Editor *editor);
Editor      *trocarLinhasCima(Editor *editor);
Editor      *trocarLinhasBaixo(Editor *editor);
Historico   *adicionarHistorico(Historico *h, Editor *editor);

// Funções principais
Editor  *inserirNovaLinha(Editor *editor, Historico **historico);
Editor  *moverCursor(Editor *editor);
Editor  *editarLinha(Editor *editor);
Editor  *apagarLinha(Editor *editor, Historico **historico);
Editor  *trocarLinhas(Editor *editor);
Editor  *duplicarLinha(Editor *editor, Historico **historico);
Editor  *desfazer(Editor *editor, Historico **historico);
int     remover(Editor **editor, Historico **historico);
void    apresentar(Editor *editor);

void    mensagem(char *cor, char *msg);
int     lerOpcao(void);

#endif
