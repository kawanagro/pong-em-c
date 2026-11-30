
#include <ncurses.h>

#define LARGURA 60
#define ALTURA 20
#define RAQUETE 4
#define PONTOS_VITORIA 5

// Funcao responsavel pela partida
void jogar() {

    // Posicao inicial das raquetes
    int jogador1 = (ALTURA - RAQUETE) / 2;
    int jogador2 = (ALTURA - RAQUETE) / 2;
    int tecla;

    // Pontuacao dos jogadores
    int pontos1 = 0;
    int pontos2 = 0;

    // Posicao inicial da bola
    int bolaX = LARGURA / 2;
    int bolaY = ALTURA / 2;

    // Direcao da bola
    int dx = 1;
    int dy = 1;

    nodelay(stdscr, TRUE);

    // Loop principal da partida
    while (pontos1 < PONTOS_VITORIA &&
           pontos2 < PONTOS_VITORIA) {

        erase();

        tecla = getch();

        // Voltar ao menu
        if (tecla == 'q')
            break;

        // Movimentar jogador 1
        if (tecla == 'w' && jogador1 > 1)
            jogador1--;

        if (tecla == 's' && jogador1 < ALTURA - RAQUETE)
            jogador1++;

        // Movimentar jogador 2
        if (tecla == KEY_UP && jogador2 > 1)
            jogador2--;

        if (tecla == KEY_DOWN && jogador2 < ALTURA - RAQUETE)
            jogador2++;

        // Movimentar a bola
        bolaX += dx;
        bolaY += dy;

        // Colisao com as paredes
        if (bolaY <= 1 || bolaY >= ALTURA - 1) {
            dy = -dy;
        }

        // Colisao com a raquete esquerda
        if (bolaX == 3 && dx < 0 &&
            bolaY >= jogador1 &&
            bolaY < jogador1 + RAQUETE) {

            dx = -dx;
        }

        // Colisao com a raquete direita
        if (bolaX == LARGURA - 3 && dx > 0 &&
            bolaY >= jogador2 &&
            bolaY < jogador2 + RAQUETE) {

            dx = -dx;
        }

        // Ponto para o jogador 2
        if (bolaX <= 0) {
            pontos2++;

            bolaX = LARGURA / 2;
            bolaY = ALTURA / 2;
            dx = 1;
        }

        // Ponto para o jogador 1
        else if (bolaX >= LARGURA) {
            pontos1++;

            bolaX = LARGURA / 2;
            bolaY = ALTURA / 2;
            dx = -1;
        }

        // Desenhar bordas horizontais
        for (int x = 0; x <= LARGURA; x++) {
            mvaddch(0, x, '-');
            mvaddch(ALTURA, x, '-');
        }

        // Desenhar bordas verticais
        for (int y = 1; y < ALTURA; y++) {
            mvaddch(y, 0, '|');
            mvaddch(y, LARGURA, '|');
        }

        // Desenhar linha central
        for (int y = 1; y < ALTURA; y++) {
            mvaddch(y, LARGURA / 2, ':');
        }

        // Desenhar as raquetes
        for (int i = 0; i < RAQUETE; i++) {
            mvaddch(jogador1 + i, 2, ACS_CKBOARD);
            mvaddch(jogador2 + i, LARGURA - 2, ACS_CKBOARD);
        }

        // Desenhar a bola
        mvaddch(bolaY, bolaX, 'O');

        // Exibir placar
        mvprintw(ALTURA + 1, 0,
                 "Jogador 1: %d | Jogador 2: %d",
                 pontos1, pontos2);

        // Exibir controles
        mvprintw(ALTURA + 2, 0,
                 "W/S | Setas | Q para voltar ao menu");

        refresh();

        napms(80);
    }

    nodelay(stdscr, FALSE);

    // Verificar se existe um vencedor
    if (pontos1 >= PONTOS_VITORIA ||
        pontos2 >= PONTOS_VITORIA) {

        erase();

        mvprintw(5, 20, "FIM DE JOGO!");

        if (pontos1 >= PONTOS_VITORIA) {
            mvprintw(8, 20, "Jogador 1 venceu!");
        } else {
            mvprintw(8, 20, "Jogador 2 venceu!");
        }

        mvprintw(10, 20, "Placar: %d x %d",
                 pontos1, pontos2);

        mvprintw(13, 5,
                 "Pressione qualquer tecla para voltar ao menu.");

        flushinp();
        refresh();
        getch();
    }
}

// Funcao responsavel pelas instrucoes
void instrucoes() {

    erase();

    mvprintw(3, 20, "INSTRUCOES");

    mvprintw(6, 5, "Jogador 1:");
    mvprintw(7, 5, "W - Subir");
    mvprintw(8, 5, "S - Descer");

    mvprintw(10, 5, "Jogador 2:");
    mvprintw(11, 5, "Seta para cima - Subir");
    mvprintw(12, 5, "Seta para baixo - Descer");

    mvprintw(14, 5, "Vence quem atingir %d pontos.",
             PONTOS_VITORIA);

    mvprintw(15, 5, "Q - Voltar ao menu durante a partida");

    mvprintw(18, 5,
             "Pressione qualquer tecla para voltar.");

    refresh();
    getch();
}

// Funcao principal
int main() {

    int opcao;

    // Configurar o terminal
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);

    // Loop do menu principal
    while (1) {

        nodelay(stdscr, FALSE);

        erase();

        // Titulo do jogo
        mvprintw(3, 25, "P O N G");
        mvprintw(5, 17, "Jogo desenvolvido em C");

        // Opcoes do menu
        mvprintw(8, 20, "1 - Jogar");
        mvprintw(10, 20, "2 - Instrucoes");
        mvprintw(12, 20, "3 - Sair");

        mvprintw(15, 20, "Escolha uma opcao:");

        refresh();

        opcao = getch();

        // Verificar opcao escolhida
        switch (opcao) {

            case '1':
                jogar();
                break;

            case '2':
                instrucoes();
                break;

            case '3':
                endwin();
                return 0;
        }
    }

    return 0;
}