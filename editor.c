#include "editor.h"

typedef struct editor
{
    char    *texto;
    Editor  *prox;
    Editor  *ant;
} Editor;

typedef struct ht
{
    Editor      *hitorico;
    Historico   *prox;
} Historico;


Editor *inserirNovaLinaAntes(Editor *editor, char *texto) {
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

Editor *inserirNovaLinhaDepis(Editor *editor, char *texto){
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
    return editor;
}


Editor *inserirNovaLinha(Editor *editor, Historico *historico) {
    (void)historico;
    char texto[1001];
    int op=0;
    printf("\t========== INSERIR NOVA LINHA =========\n\n");
    printf("1 - Antes.\n");
    printf("2 - Depois.\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &op);
    
    switch (op)
    {
        case 1:
            printf("Digite o texo: ");
            scanf(" %1000[^\n]", texto);
            editor = inserirNovaLinaAntes(editor, texto);
            break;
        case 2:
            printf("Digite o texo: ");
            scanf(" %1000[^\n]", texto);
            editor = inserirNovaLinhaDepois(editor, texto);
            break;
        default:
            printf("Opcao Invalida!\n");
            return editor;
    }
    historico = adicionarHistorico(editor);
    return editor;
}

void    apresentar(Editor *editor) {
    Editor *aux = editor;
    while (aux != NULL && aux->ant != NULL) aux = aux->ant;
    int i = 1;
    while (aux != NULL)
    {
        printf("%d | %s\n", i, aux->texto);
        i++;
        aux = aux->prox;
    }
}

// [CORRIGIR] esta funcao rebenta (segfault): editor e NULL, e editor->texto
//            escreve num sitio que nao existe. Lista vazia = so o ponteiro a NULL.
//            Versao correta:
//
//     Editor *initEditor(void) {
//         return NULL;
//     }
Editor *initEditor(void) {
    Editor *editor = NULL;
    editor->texto = NULL;
    return editor;
}