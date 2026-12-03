#include "editor.h"

int main(void) {
    Editor      *editor = NULL;
    Historico   *historico = NULL;
    int     op=0;

    do {
        printf("\t\033[1;34m======== EDITOR DE TEXTO ========\n\n");
        printf("1 - Inserir nova linha.\n");
        printf("2 - Mover cursor.\n");
        printf("3 - Apagar linha.\n");
        printf("4 - Editar linha.\n");
        printf("5 - Duplicar linha.\n");
        printf("6 - Trocar linha.\n");
        printf("7 - Desfazer.\n");
        printf("8 - Apresentar.\n");
        printf("9 - Sair!\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &op);
        switch (op)
        {
        case 1:
            editor = inserirNovaLinha(editor, &historico);
            break;
        // case 2:
        //     editor = moverCursor(editor);
        //     break;
        case 3:
            editor = apagarLinha(editor, &historico);
            break;
        case 4:
            editor = editarLinha(editor);
            break;
        // case 5:
        //     editor = duplicarLinha(editor);
        //     break;
        // case 6:
        //     editor = moverCursor(editor);
        //     break;
        // case 7:
        //     editor = apagarLinha(editor, cmd, &index);
        //     break;
        case 8:
            apresentar(editor);
            break;
        // [CORRIGIR] sem o case 8, escolher 8 cai no default e imprime "Opcao invalida"
        //            antes de sair. Versao correta (o remover fica para quando existir):
        //
        //     case 9:
        //         printf("Saindo...\n");
        //         break;
        //
        // case 9:
        //     printf("Saindo...\n");
        //     remover(editor, cmd);
        default:
            printf("Opcao inválida\n");
            break;
        }
    } while (op != 9);
    editor = NULL;
    return 0;
}