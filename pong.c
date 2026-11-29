
#include <ncurses.h>

int main() {

    // Inicializar a biblioteca ncurses
    initscr();

    // Desativar a exibicao das teclas digitadas
    noecho();

    // Capturar as teclas imediatamente
    cbreak();

    // Esconder o cursor
    curs_set(0);

    // Exibir mensagem inicial
    printw("Bem-vindo ao jogo Pong!");
    printw("\nPressione qualquer tecla para sair.");

    refresh();

    // Aguardar uma tecla
    getch();

    // Encerrar a biblioteca ncurses
    endwin();

    return 0;
}
