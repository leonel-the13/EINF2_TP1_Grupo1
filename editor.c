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
        return NULL;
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
    if (!editor) return h;
    Historico *novo = (Historico *)malloc(sizeof(Historico));
    if (!novo) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Erro ao alocar memoria!\n");
        return h;
    }
    novo->versao = NULL;
    novo->prox = h;
    Editor *aux = editor;
    Editor *ant = NULL;

    while (aux->ant != NULL) aux = aux->ant;
    while (aux != NULL) {
        Editor *novoEditor = (Editor *)malloc(sizeof(Editor));
        if (!novo) {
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
    scanf("%d", &op);
    *historico = adicionarHistorico(*historico, editor);
    switch (op)
    {
        case 1:
            printf("Digite o texto: ");
            scanf(" %1000[^\n]", texto);
            editor = inserirNovaLinhaAntes(editor, texto);
            break;
        case 2:
            printf("Digite o texto: ");
            scanf(" %1000[^\n]", texto);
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
        printf("ERRO: Nenhuma linha existe ou foi selecionada.");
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
        printf("Digite o novo texto: ");
        scanf(" %1000[^\n]", texto);
        editor->texto = strdup(texto);
        printf(LIMPAR);
        mensagem(VERDE, "SUCESSO: Linha editada com sucesso!\n");
    }
    return editor;
}

Editor *moverParaCima(Editor *editor){
    if(editor->ant) return editor->ant;
    else {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Não existe nenhuma linha acima da atual.\n");
    }
    return editor;
}
Editor      *moverParaBaixo(Editor *editor){
    if(editor->prox) return editor->prox;
    else {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Não existe nenhuma linha acima da atual.\n");
    }
    return editor;
}
Editor  *moverCursor(Editor *editor){
    if(!editor) {
        printf(LIMPAR);
        mensagem(VERMELHO, "ERRO: Nenhuma linha existe ou foi selecionada.");
    }else{
        int op=0;
        mensagem(AZUL, "\t========== MOVER CURSOR =========\n\n");
        mensagem(BRANCO, "1 - Mover para cima.\n");
        mensagem(BRANCO, "2 - Mover para baixo.\n");
        mensagem(BRANCO, "Escolha uma opcao: ");
        scanf("%d", &op);
        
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
    printf(LIMPAR);
    mensagem(VERDE, "SUCESSO: Linha movida com sucesso!\n");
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
        return aux;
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
        return aux;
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
        mensagem(BRANCO, "1 - Antes.\n");
        mensagem(BRANCO, "2 - Depois.\n");
        mensagem(BRANCO, "Escolha uma opcao: ");
        scanf("%d", &op);
        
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
        printf("**Editor vazio.\n");
        return;
    }
    while (aux != NULL && aux->ant != NULL) aux = aux->ant;
    int i = 1;
    while (aux != NULL)
    {
        if(aux==editor)  printf("%s%d | %s%s\n",HILIHGT , i, aux->texto, REPOR);
        else  printf("%s%d | %s%s\n", BRANCO, i, aux->texto, REPOR);
        i++;
        aux = aux->prox;
    }
    printf("\n");
}