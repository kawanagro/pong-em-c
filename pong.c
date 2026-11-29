
#include <ncurses.h>

#define LARGURA 60
#define ALTURA 20

int main() {

    // Configurar o terminal
    initscr();
    noecho();
    cbreak();
    curs_set(0);

    // Desenhar as bordas horizontais
    for (int x = 0; x <= LARGURA; x++) {
        mvaddch(0, x, '-');
        mvaddch(ALTURA, x, '-');
    }

    // Desenhar as bordas verticais
    for (int y = 1; y < ALTURA; y++) {
        mvaddch(y, 0, '|');
        mvaddch(y, LARGURA, '|');
    }

    // Desenhar a linha central
    for (int y = 1; y < ALTURA; y++) {
        mvaddch(y, LARGURA / 2, ':');
    }

    // Exibir mensagem
    mvprintw(ALTURA + 2, 0,
             "Pressione qualquer tecla para sair.");

    refresh();
    getch();

    endwin();

    return 0;
}
