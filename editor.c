
#include "editor.h"

typedef struct cmd
{
    char    *texto;
    int     type;
    CMD     *prox;
} CMD;


typedef struct editor
{
    char    *texto;
    int     index;
    CMD     *ultimoCmd;
    Editor  *prox;
    Editor  *ant;
} Editor;

static Editor *atualizarIndex(Editor *editor) {
    Editor *aux = editor->prox;
    while(aux != NULL) {
        aux->index = aux->index + 1;
        aux = aux->prox;
    }
    return editor;
}

Editor *inserirNovaLinaAntes(Editor *editor, char *texto, int *index) {
    Editor *novo = (Editor *)malloc(sizeof(Editor));
    if (!novo) {
        printf("Erro ao alocar memoria!\n");
        return editor;
    }
    novo->texto = strdup(texto);
    // [CORRIGIR] acrescentar aqui (ultimoCmd fica com lixo):
    //     novo->ultimoCmd = NULL;
    if (editor==NULL) {
        *index = 1;
        novo->prox= NULL;
        novo->ant = NULL;
        novo->index = *index;
        editor = novo;
    } else if (editor->ant == NULL) {
        (*index)++;
        novo->index = editor->index;
        novo->ant = NULL;
        novo->prox = editor;
        // [CORRIGIR] falta a seta de volta do antigo primeiro no -> novo.
        //            Tem de ficar AQUI, antes de "editor = novo":
        //     editor->ant = novo;
        editor = novo;
        editor = atualizarIndex(editor);
    } else {
        // [CORRIGIR] este bloco todo. "editor = novo->ant" perde a referencia ao no atual,
        //            e faltam as ligacoes dos vizinhos. Versao correta (A <-> N <-> B):
        //
        //     (*index)++;
        //     novo->index = editor->index;   // N fica com o numero de B
        //     novo->ant   = editor->ant;     // N -> A
        //     novo->prox  = editor;          // N -> B
        //     editor->ant->prox = novo;      // A -> N
        //     editor->ant       = novo;      // B -> N
        //     atualizarIndex(novo);          // soma +1 a B e a todos os seguintes
        //
        //            (o editor continua a apontar para B, que e o que se devolve)
        (*index)++;
        novo->index = editor->index;
        novo->ant = editor->ant;
        editor = novo->ant;
        novo->prox = editor;
        editor = atualizarIndex(editor);
    }
    return editor;
}

Editor *inserirNovaLinhaDepis(Editor *editor, char *texto, int *index){
    Editor *novo = (Editor *)malloc(sizeof(Editor));
    if (!novo) {
        printf("Erro ao alocar memoria!\n");
        return editor;
    }
    novo->texto = strdup(texto);
    // [CORRIGIR] acrescentar aqui (ultimoCmd fica com lixo):
    //     novo->ultimoCmd = NULL;
    if (editor==NULL) {
        *index = 1;
        novo->prox= NULL;
        novo->ant = NULL;
        novo->index = *index;
        editor = novo;
    }
    else if (editor->prox == NULL) {   // este caso (fim) ja esta correto
        (*index)++;
        novo->index = editor->index;
        editor->prox = novo;
        novo->ant = editor;
        novo->prox = NULL;
        editor = atualizarIndex(editor);
    }
    else {
        // [CORRIGIR] este bloco todo. "editor->prox = novo" apaga a referencia ao seguinte
        //            antes de a guardar, e novo->prox fica com lixo (atualizarIndex rebenta).
        //            Versao correta (B <-> N <-> C), a ORDEM importa:
        //
        //     (*index)++;
        //     novo->index = editor->index;   // atualizarIndex soma +1 -> fica B+1
        //     novo->prox  = editor->prox;    // N -> C
        //     novo->ant   = editor;          // N -> B
        //     editor->prox->ant = novo;      // C -> N
        //     editor->prox      = novo;      // B -> N  (so no fim!)
        //     editor = atualizarIndex(editor);
        //
        (*index)++;
        novo->index = editor->index;
        editor->prox = novo;
        novo->ant = editor;
        editor = atualizarIndex(editor);
    }
    return editor;
}
// [CORRIGIR] estas 8 linhas podem ser apagadas: os prototipos ja estao no editor.h.
//            Sao elas que geram os avisos "Function definition not found" no IDE.
Editor *moverParaCima(Editor *editor);
Editor *moverParaBaixo(Editor *editor);
Editor *apagarLinha(Editor *editor, CMD *cmd, int *index);
Editor *editarLinha(Editor *editor, char *texto);
Editor *duplicarLinha(Editor *editor);
Editor *trocarLinasCima(Editor *editor);
Editor *trocarLinhaBaixo(Editor *editor);
Editor *defaser(Editor *editor, CMD *cmd, int *index);


Editor *inserirNovaLinha(Editor *editor, int *index) {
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
            // [CORRIGIR] gralha nos dois printf: "texo" -> "texto"
            printf("Digite o texo: ");
            scanf(" %1000[^\n]", texto);
            editor = inserirNovaLinaAntes(editor, texto, index);
            break;
        case 2:
            printf("Digite o texo: ");
            scanf(" %1000[^\n]", texto);
            editor = inserirNovaLinhaDepis(editor, texto, index);
            break;
        default:
            printf("Opcao Invalida!\n");
            break;
    }
    return editor;
}

void    apresentar(Editor *editor) {
    Editor *aux = editor;
    // [CORRIGIR] o editor pode estar a apontar para o meio da lista (cursor),
    //            e entao as linhas de cima nao aparecem. Recuar ate ao inicio primeiro:
    //     while (aux != NULL && aux->ant != NULL)
    //         aux = aux->ant;
    while (aux) {
        printf ("%d | %s\n", aux->index, aux->texto);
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
    editor->ultimoCmd = NULL;
    return editor;
}