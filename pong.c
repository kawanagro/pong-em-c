
#include "bibtela.h"

#define LARGURA 60
#define ALTURA 20
#define RAQUETE 4
#define PONTOS_VITORIA 5
#define TOPO 2

// Funcao principal da partida
void jogar(void) {
    int raquete1 = 10;
    int raquete2 = 10;

    int pontos1 = 0;
    int pontos2 = 0;

    int bola_x = LARGURA / 2;
    int bola_y = (TOPO + ALTURA) / 2;

    int dx = 1;
    int dy = 1;

    int tecla;
    int i;

    ativar_interatividade();

    while (pontos1 < PONTOS_VITORIA &&
           pontos2 < PONTOS_VITORIA) {

        clear_screen();

        // Captura do teclado
        tecla = ler_tecla();

        if (tecla == 'q' || tecla == 'Q') {
            break;
        }

        // Movimentacao do jogador 1
        if (tecla == 'w' || tecla == 'W') {
            mover_cima(&raquete1, TOPO + 1);
        }

        if (tecla == 's' || tecla == 'S') {
            mover_baixo(&raquete1, ALTURA - RAQUETE);
        }

        // Movimentacao do jogador 2
        if (tecla == KEY_UP) {
            mover_cima(&raquete2, TOPO + 1);
        }

        if (tecla == KEY_DOWN) {
            mover_baixo(&raquete2, ALTURA - RAQUETE);
        }

        // Movimentacao da bola
        bola_x += dx;
        bola_y += dy;

        // Colisao com as paredes
        if (bola_y <= TOPO + 1 ||
            bola_y >= ALTURA - 1) {
            dy = -dy;
        }

        // Colisao com a raquete esquerda
        if (bola_x == 3 && dx < 0 &&
            bola_y >= raquete1 &&
            bola_y < raquete1 + RAQUETE) {
            dx = -dx;
        }

        // Colisao com a raquete direita
        if (bola_x == LARGURA - 3 && dx > 0 &&
            bola_y >= raquete2 &&
            bola_y < raquete2 + RAQUETE) {
            dx = -dx;
        }

        // Pontuacao do jogador 2
        if (bola_x <= 0) {
            pontos2++;

            bola_x = LARGURA / 2;
            bola_y = (TOPO + ALTURA) / 2;

            dx = 1;
        }

        // Pontuacao do jogador 1
        if (bola_x >= LARGURA) {
            pontos1++;

            bola_x = LARGURA / 2;
            bola_y = (TOPO + ALTURA) / 2;

            dx = -1;
        }

        // Desenhar as bordas em branco
        ativar_cor(COR_BORDA);

        xyhline(0, 0, LARGURA, "-");

        xyprintch(1, 0, '|');
        xyprintch(1, LARGURA, '|');

        xyhline(TOPO, 0, LARGURA, "-");
        xyhline(ALTURA, 0, LARGURA, "-");

        xyvline(0, TOPO + 1, ALTURA - 1, "|");

        xyvline(LARGURA, TOPO + 1,
                ALTURA - 1, "|");

        xyvline(LARGURA / 2, TOPO + 1,
                ALTURA - 1, ":");

        desativar_cor(COR_BORDA);

        // Desenhar o placar em verde
        ativar_cor(COR_PLACAR);

        xyprint(1, 3, "JOGADOR 1:");
        xyprintint(1, 14, "%d", pontos1);

        xyprint(1, 29, "X");

        xyprint(1, 40, "JOGADOR 2:");
        xyprintint(1, 51, "%d", pontos2);

        desativar_cor(COR_PLACAR);

        // Desenhar a primeira raquete em ciano
        ativar_cor(COR_JOGADOR1);

        for (i = 0; i < RAQUETE; i++) {
            xyprintch(raquete1 + i, 2, '#');
        }

        desativar_cor(COR_JOGADOR1);

        // Desenhar a segunda raquete em vermelho
        ativar_cor(COR_JOGADOR2);

        for (i = 0; i < RAQUETE; i++) {
            xyprintch(raquete2 + i,
                      LARGURA - 2, '#');
        }

        desativar_cor(COR_JOGADOR2);

        // Desenhar a bola em amarelo
        ativar_cor(COR_BOLA);

        xyprintch(bola_y, bola_x, 'O');

        desativar_cor(COR_BOLA);

        // Exibir os controles
        xyprint(22, 2,
                "W/S: J1 | Setas: J2 | Q: Sair");

        atualizar_tela();

        aguardar(80);
    }

    desativar_interatividade();

    // Exibir o vencedor
    if (pontos1 == PONTOS_VITORIA ||
        pontos2 == PONTOS_VITORIA) {

        clear_screen();

        if (pontos1 == PONTOS_VITORIA) {
            ativar_cor(COR_JOGADOR1);

            xyprint(5, 18, "JOGADOR 1 VENCEU!");

            desativar_cor(COR_JOGADOR1);
        } else {
            ativar_cor(COR_JOGADOR2);

            xyprint(5, 18, "JOGADOR 2 VENCEU!");

            desativar_cor(COR_JOGADOR2);
        }

        ativar_cor(COR_PLACAR);

        xyprint(8, 18, "Placar final:");

        xyprintint(10, 23, "%d", pontos1);
        xyprint(10, 25, "X");
        xyprintint(10, 27, "%d", pontos2);

        desativar_cor(COR_PLACAR);

        xyprint(13, 10,
                "Pressione uma tecla para continuar.");

        atualizar_tela();
        flushinp();
        ler_tecla();
    }
}

// Tela de instrucoes
void instrucoes(void) {
    clear_screen();

    ativar_cor(COR_PLACAR);
    xyprint(2, 20, "INSTRUCOES");
    desativar_cor(COR_PLACAR);

    ativar_cor(COR_JOGADOR1);

    xyprint(5, 5, "Jogador 1:");
    xyprint(6, 5, "W - Subir");
    xyprint(7, 5, "S - Descer");

    desativar_cor(COR_JOGADOR1);

    ativar_cor(COR_JOGADOR2);

    xyprint(9, 5, "Jogador 2:");
    xyprint(10, 5, "Seta para cima - Subir");
    xyprint(11, 5, "Seta para baixo - Descer");

    desativar_cor(COR_JOGADOR2);

    xyprint(13, 5, "Q - Voltar ao menu");

    xyprint(15, 5, "Vence quem fizer 5 pontos.");

    xyprint(18, 5,
            "Pressione uma tecla para voltar.");

    atualizar_tela();
    ler_tecla();
}

// Menu principal
int main(void) {
    int opcao;

    setlocale(LC_ALL, "");

    init_screen(24, 65);

    iniciar_cores();

    while (1) {
        clear_screen();

        ativar_cor(COR_PLACAR);
        xyprint(2, 23, "PONG EM C");
        desativar_cor(COR_PLACAR);

        xyprint(6, 20, "1 - Novo jogo");
        xyprint(8, 20, "2 - Instrucoes");
        xyprint(10, 20, "3 - Sair");

        xyprint(13, 20, "Escolha uma opcao:");

        atualizar_tela();

        opcao = ler_tecla();

        switch (opcao) {
            case '1':
                jogar();
                break;

            case '2':
                instrucoes();
                break;

            case '3':
                end_screen();
                return 0;
        }
    }
}
