#include "bibtela.h"

#define LARGURA 60
#define ALTURA 20
#define TOPO 2
#define RAQUETE 4
#define PONTOS_VITORIA 5
#define INTERVALO 80

/* Inicializa a matriz bidimensional. */
void inicializar_matriz(char matriz[ALTURA+1][LARGURA+1]) {
    int i, j;

    for (i = 0; i <= ALTURA; i++) {
        for (j = 0; j <= LARGURA; j++) {
            matriz[i][j] = ' ';
        }
    }
}

/* Desenha as bordas do campo. */
void desenhar_bordas(char matriz[ALTURA+1][LARGURA+1]) {
    int i, j;

    for (j = 0; j <= LARGURA; j++) {
        matriz[0][j] = '-';
        matriz[TOPO][j] = '-';
        matriz[ALTURA][j] = '-';
    }

    for (i = 1; i < ALTURA; i++) {
        if (i != TOPO) {
            matriz[i][0] = '|';
            matriz[i][LARGURA] = '|';
        }
    }

    for (i = TOPO+1; i < ALTURA; i++) {
        matriz[i][LARGURA/2] = ':';
    }
}

/* Insere textos na matriz. */
void inserir_texto(
    char matriz[ALTURA+1][LARGURA+1],
    int linha, int coluna, const char *texto
) {
    int i;

    if (linha < 0 || linha > ALTURA ||
        coluna < 0 || coluna > LARGURA) {
        return;
    }

    for (i = 0; texto[i] != '\0' &&
         coluna+i < LARGURA; i++) {
        matriz[linha][coluna+i] = texto[i];
    }
}

/* Insere o placar na parte superior. */
void inserir_placar(
    char matriz[ALTURA+1][LARGURA+1],
    int pontos1, int pontos2, int modo
) {
    char texto[60];

    snprintf(texto, sizeof(texto),
             "JOGADOR 1: %d", pontos1);

    inserir_texto(matriz, 1, 3, texto);
    inserir_texto(matriz, 1, 29, "X");

    snprintf(texto, sizeof(texto),
             modo == 1 ? "COMPUTADOR: %d" :
                         "JOGADOR 2: %d",
             pontos2);

    inserir_texto(matriz, 1, 38, texto);
}

/* Insere as duas raquetes. */
void inserir_raquetes(
    char matriz[ALTURA+1][LARGURA+1],
    int raquete1, int raquete2
) {
    int i;

    for (i = 0; i < RAQUETE; i++) {
        matriz[raquete1+i][2] = '#';
        matriz[raquete2+i][LARGURA-2] = '#';
    }
}

/* Insere a bola. */
void inserir_bola(
    char matriz[ALTURA+1][LARGURA+1],
    int bola_x, int bola_y
) {
    if (bola_x > 0 && bola_x < LARGURA &&
        bola_y > TOPO && bola_y < ALTURA) {
        matriz[bola_y][bola_x] = 'O';
    }
}

/* Exibe a matriz com a biblioteca bibtela. */
void exibir_matriz(
    char matriz[ALTURA+1][LARGURA+1]
) {
    int i, j, cor;
    char elemento;

    clear_screen();

    for (i = 0; i <= ALTURA; i++) {
        for (j = 0; j <= LARGURA; j++) {

            elemento = matriz[i][j];

            if (elemento == ' ') {
                continue;
            }

            if (i == 1 && j > 0 && j < LARGURA) {
                cor = COR_PLACAR;
            } else if (elemento == 'O') {
                cor = COR_BOLA;
            } else if (elemento == '#') {
                cor = j < LARGURA/2 ?
                      COR_JOGADOR1 : COR_JOGADOR2;
            } else {
                cor = COR_BORDA;
            }

            ativar_cor(cor);
            xyprintch(i, j, elemento);
            desativar_cor(cor);
        }
    }
}

/* Movimentacao do adversario automatico. */
void mover_computador(int *raquete, int bola_y) {
    int centro = *raquete + RAQUETE/2;

    if (bola_y < centro) {
        mover_cima(raquete, TOPO+1);
    } else if (bola_y > centro) {
        mover_baixo(raquete, ALTURA-RAQUETE);
    }
}

/* Reinicia a bola depois de um ponto. */
void reiniciar_bola(
    int *bola_x, int *bola_y,
    int *dx, int *dy, int direcao
) {
    *bola_x = LARGURA/2;
    *bola_y = (TOPO+ALTURA)/2;
    *dx = direcao;
    *dy = -*dy;
}

/* Tela de vitoria. */
void exibir_vitoria(int pontos1, int pontos2, int modo) {

    clear_screen();

    if (pontos1 == PONTOS_VITORIA) {
        ativar_cor(COR_JOGADOR1);
        xyprint(5, 18, "JOGADOR 1 VENCEU!");
        desativar_cor(COR_JOGADOR1);
    } else {
        ativar_cor(COR_JOGADOR2);

        xyprint(5, 18, modo == 1 ?
                "COMPUTADOR VENCEU!" :
                "JOGADOR 2 VENCEU!");

        desativar_cor(COR_JOGADOR2);
    }

    ativar_cor(COR_PLACAR);

    xyprint(8, 18, "PLACAR FINAL");
    xyprintint(10, 23, "%d", pontos1);
    xyprint(10, 25, "X");
    xyprintint(10, 27, "%d", pontos2);

    desativar_cor(COR_PLACAR);

    xyprint(13, 10,
            "Pressione uma tecla para voltar.");

    atualizar_tela();
    limpar_teclado();
    ler_tecla();
}

/* Funcao principal da partida. */
void jogar(int modo) {

    char matriz[ALTURA+1][LARGURA+1];

    int raquete1 = 10;
    int raquete2 = 10;

    int pontos1 = 0;
    int pontos2 = 0;

    int bola_x = LARGURA/2;
    int bola_y = (TOPO+ALTURA)/2;

    int dx = 1;
    int dy = 1;

    int tecla;
    int contador = 0;
    int sair = 0;
    int teclas_lidas;

    ativar_interatividade();
    ativar_modo_buffer();
    limpar_teclado();

    while (pontos1 < PONTOS_VITORIA &&
           pontos2 < PONTOS_VITORIA &&
           !sair) {

        teclas_lidas = 0;

        /* Interatividade pelo teclado. */
        while (teclas_lidas < 16 &&
               (tecla = ler_tecla()) != ERR) {

            teclas_lidas++;

            switch (tecla) {

                case 'q':
                case 'Q':
                    sair = 1;
                    break;

                case 'w':
                case 'W':
                    mover_cima(&raquete1, TOPO+1);
                    break;

                case 's':
                case 'S':
                    mover_baixo(&raquete1,
                                ALTURA-RAQUETE);
                    break;

                case KEY_UP:
                    if (modo == 2) {
                        mover_cima(&raquete2, TOPO+1);
                    }
                    break;

                case KEY_DOWN:
                    if (modo == 2) {
                        mover_baixo(&raquete2,
                                    ALTURA-RAQUETE);
                    }
                    break;
            }

            if (sair) {
                break;
            }
        }

        if (sair) {
            break;
        }

        /* Modo contra o computador. */
        if (modo == 1 && ++contador >= 3) {
            mover_computador(&raquete2, bola_y);
            contador = 0;
        }

        /* Movimentacao da bola. */
        bola_x += dx;
        bola_y += dy;

        /* Colisao com paredes. */
        if (bola_y <= TOPO+1) {
            bola_y = TOPO+1;
            dy = 1;
        } else if (bola_y >= ALTURA-1) {
            bola_y = ALTURA-1;
            dy = -1;
        }

        /* Colisao com raquete esquerda. */
        if (bola_x == 3 && dx < 0 &&
            bola_y >= raquete1 &&
            bola_y < raquete1+RAQUETE) {
            dx = 1;
        }

        /* Colisao com raquete direita. */
        if (bola_x == LARGURA-3 && dx > 0 &&
            bola_y >= raquete2 &&
            bola_y < raquete2+RAQUETE) {
            dx = -1;
        }

        /* Pontuacao. */
        if (bola_x <= 0) {
            pontos2++;

            reiniciar_bola(&bola_x, &bola_y,
                           &dx, &dy, 1);

        } else if (bola_x >= LARGURA) {
            pontos1++;

            reiniciar_bola(&bola_x, &bola_y,
                           &dx, &dy, -1);
        }

        /* Montagem da matriz bidimensional. */
        inicializar_matriz(matriz);
        desenhar_bordas(matriz);
        inserir_placar(matriz, pontos1, pontos2, modo);
        inserir_raquetes(matriz, raquete1, raquete2);
        inserir_bola(matriz, bola_x, bola_y);
        exibir_matriz(matriz);

        xyprint(22, 2, modo == 1 ?
                "W/S: Jogador | Q: Sair" :
                "W/S: J1 | Setas: J2 | Q: Sair");

        atualizar_tela();
        aguardar(INTERVALO);
    }

    desativar_modo_buffer();
    desativar_interatividade();
    limpar_teclado();

    if (!sair &&
        (pontos1 == PONTOS_VITORIA ||
         pontos2 == PONTOS_VITORIA)) {

        exibir_vitoria(pontos1, pontos2, modo);
    }
}

/* Tela de instrucoes. */
void instrucoes(void) {

    clear_screen();

    ativar_cor(COR_PLACAR);
    xyprint(2, 20, "INSTRUCOES");
    desativar_cor(COR_PLACAR);

    xyprint(4, 5, "MODOS DE JOGO:");
    xyprint(5, 5, "1 jogador: contra o computador");
    xyprint(6, 5, "2 jogadores: multiplayer local");

    ativar_cor(COR_JOGADOR1);

    xyprint(8, 5, "JOGADOR 1");
    xyprint(9, 5, "W - Subir");
    xyprint(10, 5, "S - Descer");

    desativar_cor(COR_JOGADOR1);
    ativar_cor(COR_JOGADOR2);

    xyprint(12, 5, "JOGADOR 2");
    xyprint(13, 5, "Seta para cima - Subir");
    xyprint(14, 5, "Seta para baixo - Descer");

    desativar_cor(COR_JOGADOR2);

    xyprint(16, 5, "Q - Voltar ao menu");
    xyprint(17, 5, "Vence quem fizer 5 pontos.");

    xyprint(20, 5,
            "Pressione uma tecla para voltar.");

    atualizar_tela();
    limpar_teclado();
    ler_tecla();
}

/* Menu principal. */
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

        xyprint(6, 15, "1 - Jogar contra o computador");
        xyprint(8, 15, "2 - Jogar com dois jogadores");
        xyprint(10, 15, "3 - Instrucoes");
        xyprint(12, 15, "4 - Sair");
        xyprint(15, 15, "Escolha uma opcao:");

        atualizar_tela();

        opcao = ler_tecla();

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
