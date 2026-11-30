
/*
 * Projeto Pong em C
 * Programacao Estruturada e Interface TUI
 * Utilizando a biblioteca bibtela4 adaptada.
 */

#include "bibtela.h"

/* ==================================================
 * CONSTANTES DO JOGO
 * ================================================== */

#define LARGURA 60
#define ALTURA 20
#define RAQUETE 4
#define PONTOS_VITORIA 5
#define TOPO 2

/* ==================================================
 * MOVIMENTACAO DO COMPUTADOR
 * ================================================== */

// Movimentacao automatica da raquete adversaria
void mover_computador(int *raquete, int bola_y) {
    int centro = *raquete + RAQUETE / 2;

    if (bola_y < centro) {
        mover_cima(raquete, TOPO + 1);
    } else if (bola_y > centro) {
        mover_baixo(raquete, ALTURA - RAQUETE);
    }
}

/* ==================================================
 * FUNCAO PRINCIPAL DA PARTIDA
 * ================================================== */

void jogar(int modo) {

    // Posicoes iniciais das raquetes
    int raquete1 = 10;
    int raquete2 = 10;

    // Pontuacao inicial
    int pontos1 = 0;
    int pontos2 = 0;

    // Posicao inicial da bola
    int bola_x = LARGURA / 2;
    int bola_y = (TOPO + ALTURA) / 2;

    // Direcao da bola
    int dx = 1;
    int dy = 1;

    // Variaveis auxiliares
    int tecla;
    int i;
    int contador = 0;

    // Ativar interatividade e otimizacao
    ativar_interatividade();
    ativar_modo_buffer();

    /* ==============================================
     * LOOP PRINCIPAL DO JOGO
     * ============================================== */

    while (pontos1 < PONTOS_VITORIA &&
           pontos2 < PONTOS_VITORIA) {

        /* ==========================================
         * CAPTURA DO TECLADO
         * ========================================== */

        tecla = ler_tecla();

        if (tecla == 'q' || tecla == 'Q') {
            break;
        }

        /* ==========================================
         * MOVIMENTACAO DOS JOGADORES
         * ========================================== */

        // Jogador 1
        if (tecla == 'w' || tecla == 'W') {
            mover_cima(&raquete1, TOPO + 1);
        }

        if (tecla == 's' || tecla == 'S') {
            mover_baixo(&raquete1, ALTURA - RAQUETE);
        }

        // Modo de dois jogadores
        if (modo == 2) {
            if (tecla == KEY_UP) {
                mover_cima(&raquete2, TOPO + 1);
            }

            if (tecla == KEY_DOWN) {
                mover_baixo(&raquete2,
                            ALTURA - RAQUETE);
            }
        }

        // Modo contra o computador
        if (modo == 1) {
            contador++;

            if (contador >= 3) {
                mover_computador(&raquete2, bola_y);
                contador = 0;
            }
        }

        /* ==========================================
         * MOVIMENTACAO DA BOLA
         * ========================================== */

        bola_x += dx;
        bola_y += dy;

        /* ==========================================
         * SISTEMA DE COLISOES
         * ========================================== */

        // Colisao com as paredes horizontais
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

        /* ==========================================
         * SISTEMA DE PONTUACAO
         * ========================================== */

        // Ponto do jogador 2 ou computador
        if (bola_x <= 0) {
            pontos2++;

            bola_x = LARGURA / 2;
            bola_y = (TOPO + ALTURA) / 2;

            dx = 1;
        }

        // Ponto do jogador 1
        if (bola_x >= LARGURA) {
            pontos1++;

            bola_x = LARGURA / 2;
            bola_y = (TOPO + ALTURA) / 2;

            dx = -1;
        }

        /* ==========================================
         * RENDERIZACAO DO JOGO
         * ========================================== */

        // Limpar o quadro anterior
        clear_screen();

        // Desenhar as bordas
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

        /* ==========================================
         * PLACAR SUPERIOR
         * ========================================== */

        ativar_cor(COR_PLACAR);

        xyprint(1, 3, "JOGADOR 1:");
        xyprintint(1, 14, "%d", pontos1);

        xyprint(1, 29, "X");

        if (modo == 1) {
            xyprint(1, 38, "COMPUTADOR:");
        } else {
            xyprint(1, 38, "JOGADOR 2:");
        }

        xyprintint(1, 51, "%d", pontos2);

        desativar_cor(COR_PLACAR);

        /* ==========================================
         * DESENHO DAS RAQUETES
         * ========================================== */

        // Raquete do jogador 1
        ativar_cor(COR_JOGADOR1);

        for (i = 0; i < RAQUETE; i++) {
            xyprintch(raquete1 + i, 2, '#');
        }

        desativar_cor(COR_JOGADOR1);

        // Raquete do jogador 2 ou computador
        ativar_cor(COR_JOGADOR2);

        for (i = 0; i < RAQUETE; i++) {
            xyprintch(raquete2 + i,
                      LARGURA - 2, '#');
        }

        desativar_cor(COR_JOGADOR2);

        /* ==========================================
         * DESENHO DA BOLA
         * ========================================== */

        ativar_cor(COR_BOLA);

        xyprintch(bola_y, bola_x, 'O');

        desativar_cor(COR_BOLA);

        /* ==========================================
         * EXIBICAO DOS CONTROLES
         * ========================================== */

        if (modo == 1) {
            xyprint(22, 2,
                    "W/S: Jogador | Q: Sair");
        } else {
            xyprint(22, 2,
                    "W/S: J1 | Setas: J2 | Q: Sair");
        }

        /* ==========================================
         * ATUALIZACAO DO QUADRO
         * ========================================== */

        atualizar_tela();

        aguardar(80);
    }

    // Restaurar o funcionamento normal da tela
    desativar_modo_buffer();
    desativar_interatividade();
    limpar_teclado();

    /* ==============================================
     * TELA DE VITORIA
     * ============================================== */

    if (pontos1 == PONTOS_VITORIA ||
        pontos2 == PONTOS_VITORIA) {

        clear_screen();

        // Vitoria do jogador 1
        if (pontos1 == PONTOS_VITORIA) {
            ativar_cor(COR_JOGADOR1);

            xyprint(5, 18, "JOGADOR 1 VENCEU!");

            desativar_cor(COR_JOGADOR1);

        } else {

            // Vitoria do jogador 2 ou computador
            ativar_cor(COR_JOGADOR2);

            if (modo == 1) {
                xyprint(5, 18,
                        "COMPUTADOR VENCEU!");
            } else {
                xyprint(5, 18,
                        "JOGADOR 2 VENCEU!");
            }

            desativar_cor(COR_JOGADOR2);
        }

        // Exibir placar final
        ativar_cor(COR_PLACAR);

        xyprint(8, 18, "Placar final:");

        xyprintint(10, 23, "%d", pontos1);
        xyprint(10, 25, "X");
        xyprintint(10, 27, "%d", pontos2);

        desativar_cor(COR_PLACAR);

        xyprint(13, 10,
                "Pressione uma tecla para continuar.");

        atualizar_tela();

        limpar_teclado();
        ler_tecla();
    }
}

/* ==================================================
 * TELA DE INSTRUCOES
 * ================================================== */

void instrucoes(void) {
    clear_screen();

    ativar_cor(COR_PLACAR);

    xyprint(2, 20, "INSTRUCOES");

    desativar_cor(COR_PLACAR);

    // Modos de jogo
    xyprint(4, 5, "MODOS DE JOGO:");
    xyprint(5, 5, "1 jogador: contra o computador");
    xyprint(6, 5, "2 jogadores: multiplayer local");

    // Controles do jogador 1
    ativar_cor(COR_JOGADOR1);

    xyprint(8, 5, "Jogador 1:");
    xyprint(9, 5, "W - Subir");
    xyprint(10, 5, "S - Descer");

    desativar_cor(COR_JOGADOR1);

    // Controles do jogador 2
    ativar_cor(COR_JOGADOR2);

    xyprint(12, 5, "Jogador 2:");
    xyprint(13, 5, "Seta para cima - Subir");
    xyprint(14, 5, "Seta para baixo - Descer");

    desativar_cor(COR_JOGADOR2);

    // Regras gerais
    xyprint(16, 5, "Q - Voltar ao menu");
    xyprint(17, 5, "Vence quem fizer 5 pontos.");

    xyprint(20, 5,
            "Pressione uma tecla para voltar.");

    atualizar_tela();

    limpar_teclado();
    ler_tecla();
}

/* ==================================================
 * MENU PRINCIPAL
 * ================================================== */

int main(void) {
    int opcao;

    // Configurar localizacao
    setlocale(LC_ALL, "");

    // Inicializar a biblioteca bibtela
    init_screen(24, 65);

    // Inicializar o sistema de cores
    iniciar_cores();

    while (1) {

        clear_screen();

        // Titulo do jogo
        ativar_cor(COR_PLACAR);

        xyprint(2, 23, "PONG EM C");

        desativar_cor(COR_PLACAR);

        // Opcoes do menu
        xyprint(6, 15, "1 - Jogar contra o computador");
        xyprint(8, 15, "2 - Jogar com dois jogadores");
        xyprint(10, 15, "3 - Instrucoes");
        xyprint(12, 15, "4 - Sair");

        xyprint(15, 15, "Escolha uma opcao:");

        atualizar_tela();

        opcao = ler_tecla();

        // Processar a opcao selecionada
        switch (opcao) {

            case '1':
                jogar(1);
                break;

            case '2':
                jogar(2);
                break;

            case '3':
                instrucoes();
                break;

            case '4':
                end_screen();
                return 0;
        }
    }
}
