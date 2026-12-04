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

Editor *desfazer(Editor *editor, Historico **historico) {
    if(!historico || !*historico) {
        printf("Nao existe nenhuma historico na fila.\n_");
        return NULL;
    }
    Historico *aux = *historico;
    *historico = aux->prox;
    removerEditor(editor);
    Editor *restuarado = aux->versao;
    free(aux);
    return restuarado;
}



Historico   *adicionarHistorico(Historico *h, Editor *editor)
{
    if (!editor) return h;
    Historico *novo = (Historico *)malloc(sizeof(Historico));
    if (!novo) {
        printf("Erro ao alocar memoria!\n");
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
            printf("Erro ao alocar memoria!\n");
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
        printf("Erro ao alocar memoria!\n");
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

    return editor;
}

Editor *inserirNovaLinhaDepois(Editor *editor, char *texto){
    Editor *novo = (Editor *)malloc(sizeof(Editor));
    if (!novo) {
        printf("Erro ao alocar memoria!\n");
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
    printf("\t========== INSERIR NOVA LINHA =========\n\n");
    printf("1 - Antes.\n");
    printf("2 - Depois.\n");
    printf("Escolha uma opcao: ");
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
            printf("Opcao Invalida!\n");
            return editor;
    }
    return editor;
}

Editor  *apagarLinha(Editor *editor, Historico **historico){
    if(!editor){
        printf("ERRO: Nenhuma linha existe ou foi selecionada.");
    }else{
        *historico = adicionarHistorico(*historico, editor);
        Editor *aux = editor;
        if(editor->ant) {
            editor = editor->ant;
            editor->prox = aux->prox;
        }
        else  editor = editor->prox;
        editor->prox->ant = editor->ant;
        free(aux->texto);
        free(aux);
        printf("Linha apagada com sucesso!\n");
    }
    return editor;
}
Editor  *editarLinha(Editor *editor){
    if(!editor) printf("ERRO: Nenhuma linha existe ou foi selecionada.");
    else{
        char texto[1001];
        printf("Digite o novo texto: ");
        scanf(" %1000[^\n]", texto);
        editor->texto = strdup(texto);
        printf("Linha editada com sucesso!\n");
    }
    return editor;
}

void    apresentar(Editor *editor) {
    Editor *aux = editor;
    while (aux != NULL && aux->ant != NULL) aux = aux->ant;
    int i = 1;
    while (aux != NULL)
    {
        if(aux==editor)  printf("%d || %s\n", i, aux->texto);
        else  printf("%d | %s\n", i, aux->texto);
        i++;
        aux = aux->prox;
    }
}