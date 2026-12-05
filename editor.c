#include "editor.h"

typedef struct editor
{
    char    *texto;
    Editor  *prox;
    Editor  *ant;
} Editor;

typedef struct ht
{
    Editor      *versao;
    Historico   *prox;
} Historico;

void mensagem(char *cor, char *msg) {
    printf("%s%s%s", cor, msg, REPOR);
}

int lerOpcao(void) {
    int op = 0;
    if (scanf("%d", &op) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        op = 0;
    }
    return op;
}

static void removerEditor(Editor *editor) {
    Editor *aux = editor;
    if (!editor) return;
    while (aux->ant != NULL) aux = aux->ant;
    while (aux != NULL)
    {
        Editor *prox = aux->prox;
        free(aux->texto);
        free(aux);
        aux = prox;
    }
}

static void removerHistorico(Historico *h) {
    Historico *aux = h;
    while (aux != NULL)
    {
        Historico *prox = aux->prox;
        removerEditor(aux->versao);
        free(aux);
        aux = prox;
    }
}

int remover(Editor **editor, Historico **h) {
    removerHistorico(*h);
    removerEditor(*editor);
    return 0;
}

Editor *desfazer(Editor *editor, Historico **historico) {
    if(!historico || !*historico) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Nao existe nenhuma historico na fila.\n");
        return editor;
    }
    Historico *aux = *historico;
    *historico = aux->prox;
    removerEditor(editor);
    Editor *restuarado = aux->versao;
    free(aux);
    printf(LIMPAR);
    mensagem(VERDE, "SUCESSO: Acao desfeita com sucesso!\n");
    return restuarado;
}



Historico   *adicionarHistorico(Historico *h, Editor *editor)
{
    Historico *novo = (Historico *)malloc(sizeof(Historico));
    if (!novo) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Erro ao alocar memoria!\n");
        return h;
    }
    novo->versao = NULL;
    novo->prox = h;
    if (!editor) return novo;
    Editor *aux = editor;
    Editor *ant = NULL;

    while (aux->ant != NULL) aux = aux->ant;
    while (aux != NULL) {
        Editor *novoEditor = (Editor *)malloc(sizeof(Editor));
        if (!novoEditor) {
            printf(LIMPAR);
            mensagem(VERMELHO, "ERRO: Erro ao alocar memoria!\n");
            return novo;
        }
        
        novoEditor->texto = aux->texto ? strdup(aux->texto) : NULL;
        novoEditor->prox = NULL;
        novoEditor->ant = ant;
        if(ant)  ant->prox = novoEditor;
        if(aux==editor) novo->versao = novoEditor;
        ant = novoEditor;
        aux = aux->prox;
    }
    return novo;
}

Editor *inserirNovaLinhaAntes(Editor *editor, char *texto) {
    Editor *novo = (Editor *)malloc(sizeof(Editor));
    if (!novo) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Erro ao alocar memoria!\n");
        return editor;
    }
    novo->texto = strdup(texto);
    if (editor==NULL) {
        novo->prox= NULL;
        novo->ant = NULL;
        editor = novo;
    } else if (editor->ant == NULL) {
        novo->ant = NULL;
        novo->prox = editor;
        editor->ant = novo;
    } else {
        novo->ant = editor->ant;
        novo->prox = editor;
        editor->ant->prox = novo;
        editor->ant = novo;
    }
    editor = novo;
    return editor;
}

Editor *inserirNovaLinhaDepois(Editor *editor, char *texto){
    Editor *novo = (Editor *)malloc(sizeof(Editor));
    if (!novo) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Erro ao alocar memoria!\n");
        return editor;
    }
    novo->texto = strdup(texto);
    if (editor==NULL) {
        novo->prox= NULL;
        novo->ant = NULL;
    }
    else if (editor->prox == NULL) {
        editor->prox = novo;
        novo->ant = editor;
        novo->prox = NULL;
    }
    else {
        novo->prox = editor->prox;
        novo->ant = editor;
        editor->prox->ant = novo;
        editor->prox = novo;
    }
    editor = novo;
    return editor;
}


Editor *inserirNovaLinha(Editor *editor, Historico **historico) {
    char texto[1001];
    int op=0;
    mensagem(AZUL, "\t========== INSERIR NOVA LINHA =========\n\n");
    mensagem(BRANCO, "1 - Antes.\n");
    mensagem(BRANCO, "2 - Depois.\n");
    mensagem(BRANCO, "Escolha uma opcao: ");
    op = lerOpcao();
    switch (op)
    {
        case 1:
            printf("%sDigite o texto: ", BRANCO);
            scanf(" %1000[^\n]", texto);
            *historico = adicionarHistorico(*historico, editor);
            editor = inserirNovaLinhaAntes(editor, texto);
            break;
        case 2:
            printf("%sDigite o texto: ", BRANCO);
            scanf(" %1000[^\n]", texto);
            *historico = adicionarHistorico(*historico, editor);
            editor = inserirNovaLinhaDepois(editor, texto);
            break;
        default:
            printf(LIMPAR);
            mensagem(VERMELHO, "ERRO: Opcao Invalida!\n");
            return editor;
    }
    printf(LIMPAR);
    mensagem(VERDE, "SUCESSO: Linha incerida com sucesso\n");
    return editor;
}

Editor  *apagarLinha(Editor *editor, Historico **historico){
    if(!editor) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Nenhuma linha existe ou foi selecionada.\n");
    }else{
        *historico = adicionarHistorico(*historico, editor);
        Editor *aux = editor;
        if(editor->ant) {
            editor = editor->ant;
            editor->prox = aux->prox;
            if(aux->prox)  aux->prox->ant = editor;
        } else if(editor->prox){
            editor->prox->ant = editor->ant;
            editor = editor->prox;
        }else editor=NULL;
        free(aux->texto);
        free(aux);
        printf(LIMPAR);
        mensagem(VERDE, "SUCESSO: Linha apagada com sucesso!\n");
    }
    return editor;
}
Editor  *editarLinha(Editor *editor){
    if(!editor) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Nenhuma linha existe ou foi selecionada.\n");
    }
    else{
        char texto[1001];
        printf("%sLinha atual: %s\n", BRANCO, editor->texto),
        printf("%sDigite o novo texto: ", BRANCO);
        scanf(" %1000[^\n]", texto);
        free(editor->texto);
        editor->texto = strdup(texto);
        printf(LIMPAR);
        mensagem(VERDE, "SUCESSO: Linha editada com sucesso!\n");
    }
    return editor;
}

Editor  *duplicarLinha(Editor *editor, Historico **historico){
    if(!editor) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Nenhuma linha existe ou foi selecionada.\n");
        return editor;
    }
    *historico = adicionarHistorico(*historico, editor);
    editor = inserirNovaLinhaDepois(editor, editor->texto);
    printf(LIMPAR);
    mensagem(VERDE, "SUCESSO: Linha duplicada com sucesso!\n");
    return editor;
}

Editor *moverParaCima(Editor *editor){
    printf(LIMPAR);
    if(editor->ant){
        mensagem(VERDE, "SUCESSO: Cursor movido com sucesso!\n");
        return editor->ant;
    }
    mensagem(VERMELHO, "ERRO: Não existe nenhuma linha acima da atual.\n");
    return editor;
}
Editor      *moverParaBaixo(Editor *editor){
    printf(LIMPAR);
    if(editor->prox){
        mensagem(VERDE, "SUCESSO: Cursor movido com sucesso!\n");
        return editor->prox;
    }
    mensagem(VERMELHO, "ERRO: Não existe nenhuma linha abaixo da atual.\n");
    return editor;
}
Editor  *moverCursor(Editor *editor){
    if(!editor) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Nenhuma linha existe ou foi selecionada.\n");
    }else{
        int op=0;
        mensagem(AZUL, "\t========== MOVER CURSOR =========\n\n");
        mensagem(BRANCO, "1 - Mover para cima.\n");
        mensagem(BRANCO, "2 - Mover para baixo.\n");
        mensagem(BRANCO, "Escolha uma opcao: ");
        op = lerOpcao();
        
        switch (op)
        {
            case 1:
                editor = moverParaCima(editor);
                break;
            case 2:
                editor = moverParaBaixo(editor);
                break;
            default:
                printf(LIMPAR);
                mensagem(VERMELHO, "ERRO: Opcao Invalida!\n");
                return editor;
        }
    }
    return editor;
}

Editor  *trocarLinhasCima(Editor *editor){
    if(!editor->ant){
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Não existe nenhuma linha acima para fazer a troca.\n");
    }else{
        Editor *aux=editor->ant;
        if(aux->ant) aux->ant->prox=editor;
        if(editor->prox) editor->prox->ant=aux;
        editor->ant=aux->ant;
        aux->prox=editor->prox;
        editor->prox=aux;
        aux->ant=editor;
        printf(LIMPAR);
        mensagem(VERDE, "SUCESSO: Linhas trocadas com sucesso!\n");
        return editor;
    }
    return editor;
}
Editor *trocarLinhasBaixo(Editor *editor){
    if(!editor->prox){
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Não existe nenhuma linha abaixo para fazer a troca.\n");
    }else{
        Editor *aux=editor->prox;
        if(editor->ant) editor->ant->prox=aux;
        if(aux->prox) aux->prox->ant=editor;
        aux->ant=editor->ant;
        editor->prox=aux->prox;
        aux->prox=editor;
        editor->ant=aux;
        printf(LIMPAR);
        mensagem(VERDE, "SUCESSO: Linhas trocadas com sucesso!\n");
        return editor;
    }
    return editor;
}
Editor  *trocarLinhas(Editor *editor){
    if(!editor){
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Nenhuma linha existe ou foi selecionada.\n");
    }else{
        int op=0;
        mensagem(AZUL,"\t========== TROCAR LINHAS =========\n\n");
        mensagem(BRANCO, "1 - Trocar com a linha acima.\n");
        mensagem(BRANCO, "2 - Trocar com a linha abaixo.\n");
        mensagem(BRANCO, "Escolha uma opcao: ");
        op = lerOpcao();
        
        switch (op)
        {
            case 1:
                editor = trocarLinhasCima(editor);
                break;
            case 2:
                editor = trocarLinhasBaixo(editor);
                break;
            default:
                printf(LIMPAR);
                mensagem(VERMELHO, "ERRO: Opcao Invalida!\n");
                return editor;
        }
    }
    return editor;
}

void    apresentar(Editor *editor) {
    Editor *aux = editor;
    if(!editor){
        printf("%s**Editor vazio.\n", BRANCO);
        return;
    }
    while (aux != NULL && aux->ant != NULL) aux = aux->ant;
    int i = 1;
    while (aux != NULL)
    {
        if(aux==editor)  printf("%s%d | %s%s\n", HIGHLIGHT, i, aux->texto, REPOR);
        else  printf("%s%d | %s%s\n", BRANCO, i, aux->texto, REPOR);
        i++;
        aux = aux->prox;
    }
    printf("\n");
}
