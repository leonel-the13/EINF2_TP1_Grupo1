#include "editor.h"

int main(void) {
    Editor      *editor = NULL;
    Historico   *historico = NULL;
    int     op=0;

    do {
        mensagem(AZUL, "\t======== EDITOR DE TEXTO ========\n\n");
        mensagem(BRANCO, "1 - Inserir nova linha.\n");
        mensagem(BRANCO, "2 - Mover cursor.\n");
        mensagem(BRANCO, "3 - Apagar linha.\n");
        mensagem(BRANCO, "4 - Editar linha.\n");
        mensagem(BRANCO, "5 - Duplicar linha.\n");
        mensagem(BRANCO, "6 - Trocar linha.\n");
        mensagem(BRANCO, "7 - Desfazer.\n");
        mensagem(BRANCO, "8 - Apresentar.\n");
        mensagem(BRANCO, "9 - Sair!\n\n");
        mensagem(BRANCO, "Escolha uma opcao: ");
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
        // 
        //     break;
        case 6:
            editor = trocarLinhas(editor);
            break;
        case 7:
            editor = desfazer(editor, &historico);
            break;
        case 8:
            apresentar(editor);
            break;
        case 9:
            mensagem(AZUL, "Saindo...\n");
            exit(remover(&editor, &historico));
            break;
        default:
            printf(LIMPAR);
            mensagem(VERMELHO, "Opcao inválida\n");
            break;
        }
    } while (op != 9);
    editor = NULL;
    return 0;
}