#include "editor.h"

int main(void) {
    Editor  *editor = initEditor();
    // CMD     *cmd = initCmd();
    int     index = 0;
    int     op=0;

    do {
        printf("\t\033[1;34m======== EDITOR DE TEXTO ========\n\n");
        printf("1 - Inserir nova linha.\n");
        printf("2 - Mover cursor.\n");
        printf("3 - Apagar linha.\n");
        printf("4 - Duplicar linha.\n");
        printf("5 - Trocar linha.\n");
        printf("6 - Desfazer.\n");
        printf("7 - Apresentar.\n");
        printf("8 - Sair!\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &op);
        switch (op)
        {
        case 1:
            editor = inserirNovaLinha(editor, &index);
            break;
        // case 2:
        //     editor = moverCursor(editor);
        //     break;
        // case 3:
        //     editor = apagarLinha(editor, cmd, &index);
        //     break;
        // case 4:
        //     editor = duplicarLinha(editor);
        //     break;
        // case 5:
        //     editor = moverCursor(editor);
        //     break;
        // case 6:
        //     editor = apagarLinha(editor, cmd, &index);
        //     break;
        case 7:
            apresentar(editor);
            break;
        // [CORRIGIR] sem o case 8, escolher 8 cai no default e imprime "Opcao invalida"
        //            antes de sair. Versao correta (o remover fica para quando existir):
        //
        //     case 8:
        //         printf("Saindo...\n");
        //         break;
        //
        // case 8:
        //     printf("Saindo...\n");
        //     remover(editor, cmd);
        default:
            printf("Opcao inválida\n");
            break;
        }
    } while (op != 8);
    editor = NULL;
    // cmd = NULL;
    return 0;
}