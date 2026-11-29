
#include <ncurses.h>

#define LARGURA 60
#define ALTURA 20
#define RAQUETE 4

int main() {

    // Posicao inicial das raquetes
    int jogador1 = (ALTURA - RAQUETE) / 2;
    int jogador2 = (ALTURA - RAQUETE) / 2;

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

    // Desenhar a raquete do jogador 1
    for (int i = 0; i < RAQUETE; i++) {
        mvaddch(jogador1 + i, 2, ACS_CKBOARD);
    }

    // Desenhar a raquete do jogador 2
    for (int i = 0; i < RAQUETE; i++) {
        mvaddch(jogador2 + i, LARGURA - 2, ACS_CKBOARD);
    }

    // Exibir mensagem
    mvprintw(ALTURA + 2, 0,
             "Pressione qualquer tecla para sair.");

    refresh();
    getch();

    endwin();

    return 0;
}