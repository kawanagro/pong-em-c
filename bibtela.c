
/*
 * Biblioteca bibtela4
 * Biblioteca original adaptada para o projeto Pong em C.
 */

#include "bibtela.h"

/* ==================================================
 * VARIAVEIS GLOBAIS
 * ================================================== */

WINDOW *my_screen;

// Controle de atualizacao automatica da tela
static int modo_buffer = 0;

// Atualizar somente quando o buffer estiver desativado
static void atualizar_se_necessario(void) {
    if (!modo_buffer) {
        wrefresh(my_screen);
    }
}

/* ==================================================
 * FUNCOES ORIGINAIS DE CONTROLE DA TELA
 * ================================================== */

// Inicializar a tela
void init_screen(int x, int y) {
    initscr();

    if (x <= 0 || y <= 0 || LINES < x || COLS < y) {
        endwin();
        fprintf(stderr,
                "Terminal muito pequeno ou dimensoes invalidas.\n");
        exit(EXIT_FAILURE);
    }

    my_screen = newwin(x, y, 0, 0);

    if (my_screen == NULL) {
        endwin();
        fprintf(stderr, "Erro ao criar a janela.\n");
        exit(EXIT_FAILURE);
    }

    cbreak();
    echo();
    wrefresh(my_screen);
}

// Encerrar a tela
void end_screen(void) {
    if (my_screen != NULL) {
        delwin(my_screen);
        my_screen = NULL;
    }

    endwin();
}

// Limpar a tela sem solicitar redesenho completo
void clear_screen(void) {
    werase(my_screen);
}

// Posicionar o cursor
void xygoto(int x, int y) {
    wmove(my_screen, x, y);
    atualizar_se_necessario();
}

/* ==================================================
 * FUNCOES ORIGINAIS DE SAIDA DE DADOS
 * ================================================== */

// Exibir uma string
int xyprint(int x, int y, const char* str) {
    mvwprintw(my_screen, x, y, "%s", str);
    atualizar_se_necessario();

    return strlen(str);
}

// Exibir um caractere
void xyprintch(int x, int y, const char ch) {
    mvwaddch(my_screen, x, y, ch);
    atualizar_se_necessario();
}

// Exibir um numero inteiro
void xyprintint(int x, int y,
                const char* mask, const int num) {

    mvwprintw(my_screen, x, y, mask, num);
    atualizar_se_necessario();
}

// Exibir um numero real
void xyprintfloat(int x, int y,
                  const char* mask, const float num) {

    mvwprintw(my_screen, x, y, mask, num);
    atualizar_se_necessario();
}

/* ==================================================
 * FUNCOES ORIGINAIS DE ENTRADA DE DADOS
 * ================================================== */

// Ler uma string
void xyscanfstr(int x, int y,
                const char* mask, char* str) {

    xygoto(x, y);
    wscanw(my_screen, mask, str);
}

// Ler um numero inteiro
void xyscanfint(int x, int y,
                const char* mask, int* number) {

    xygoto(x, y);
    wscanw(my_screen, mask, number);
}

// Ler um numero real
void xyscanfloat(int x, int y,
                 const char* mask, float* number) {

    xygoto(x, y);
    wscanw(my_screen, mask, number);
}

// Ler um caractere
char xygetch(int x, int y) {
    char ch[1] = {0};

    mvwscanw(my_screen, x, y, "%c", ch);

    return ch[0];
}

/* ==================================================
 * FUNCOES ORIGINAIS DE DESENHO
 * ================================================== */

// Desenhar uma linha horizontal
void xyhline(int x, int y1, int y2,
             const char *ch) {

    for (int y = y1; y <= y2; y++) {
        xyprint(x, y, ch);
    }
}

// Desenhar uma linha vertical
void xyvline(int y, int x1, int x2,
             const char *ch) {

    for (int x = x1; x <= x2; x++) {
        xyprint(x, y, ch);
    }
}

// Desenhar uma janela com bordas
// 1 - Simples
// 2 - Dupla
// 3 - Grossa
void xywindow(int x1, int y1,
              int x2, int y2, int border) {

    const char *b[18] = {
        "┌", "┐", "┘", "└", "─", "│",
        "╔", "╗", "╝", "╚", "═", "║",
        "█", "█", "█", "█", "█", "█"
    };

    // Validar o tipo de borda
    if (border < 1 || border > 3) {
        return;
    }

    int z = (border - 1) * 6;

    // Canto superior esquerdo
    xygoto(x1, y1);
    wprintw(my_screen, "%s", b[z]);

    // Canto superior direito
    xygoto(x1, y2);
    wprintw(my_screen, "%s", b[z + 1]);

    // Canto inferior esquerdo
    xygoto(x2, y1);
    wprintw(my_screen, "%s", b[z + 3]);

    // Canto inferior direito
    xygoto(x2, y2);
    wprintw(my_screen, "%s", b[z + 2]);

    // Bordas horizontais
    xyhline(x1, y1 + 1, y2 - 1, b[z + 4]);
    xyhline(x2, y1 + 1, y2 - 1, b[z + 4]);

    // Bordas verticais
    xyvline(y1, x1 + 1, x2 - 1, b[z + 5]);
    xyvline(y2, x1 + 1, x2 - 1, b[z + 5]);

    atualizar_se_necessario();
}

/* ==================================================
 * FUNCOES DE INTERATIVIDADE
 * Adicionadas pela equipe - Commit 15
 * ================================================== */

// Ativar interatividade em tempo real
void ativar_interatividade(void) {
    noecho();
    cbreak();
    curs_set(0);
    keypad(my_screen, TRUE);
    nodelay(my_screen, TRUE);
}

// Desativar interatividade em tempo real
void desativar_interatividade(void) {
    nodelay(my_screen, FALSE);
    keypad(my_screen, FALSE);
    echo();
    curs_set(1);
}

// Capturar tecla pressionada
int ler_tecla(void) {
    return wgetch(my_screen);
}

// Atualizar a tela explicitamente
void atualizar_tela(void) {
    wrefresh(my_screen);
}

// Controlar o intervalo de atualizacao
void aguardar(int ms) {
    napms(ms);
}

/* ==================================================
 * FUNCOES DE MOVIMENTACAO
 * Adicionadas pela equipe - Commit 16
 * ================================================== */

// Movimentar para cima
void mover_cima(int *x, int limite) {
    if (*x > limite) {
        (*x)--;
    }
}

// Movimentar para baixo
void mover_baixo(int *x, int limite) {
    if (*x < limite) {
        (*x)++;
    }
}

// Movimentar para esquerda
void mover_esquerda(int *y, int limite) {
    if (*y > limite) {
        (*y)--;
    }
}

// Movimentar para direita
void mover_direita(int *y, int limite) {
    if (*y < limite) {
        (*y)++;
    }
}

/* ==================================================
 * FUNCOES DE COLORACAO
 * Adicionadas pela equipe - Commit 19
 * ================================================== */

// Configurar as cores do jogo
void iniciar_cores(void) {
    if (has_colors()) {
        start_color();

        init_pair(COR_JOGADOR1,
                  COLOR_CYAN, COLOR_BLACK);

        init_pair(COR_JOGADOR2,
                  COLOR_RED, COLOR_BLACK);

        init_pair(COR_BOLA,
                  COLOR_YELLOW, COLOR_BLACK);

        init_pair(COR_PLACAR,
                  COLOR_GREEN, COLOR_BLACK);

        init_pair(COR_BORDA,
                  COLOR_WHITE, COLOR_BLACK);
    }
}

// Ativar uma cor
void ativar_cor(int cor) {
    if (has_colors()) {
        wattron(my_screen, COLOR_PAIR(cor));
    }
}

// Desativar uma cor
void desativar_cor(int cor) {
    if (has_colors()) {
        wattroff(my_screen, COLOR_PAIR(cor));
    }
}

/* ==================================================
 * FUNCOES DE OTIMIZACAO
 * Adicionadas pela equipe - Commit 21
 * ================================================== */

// Desativar atualizacoes individuais
void ativar_modo_buffer(void) {
    modo_buffer = 1;
}

// Restaurar atualizacoes individuais
void desativar_modo_buffer(void) {
    modo_buffer = 0;
    atualizar_tela();
}

// Limpar teclas acumuladas
void limpar_teclado(void) {
    flushinp();
}
