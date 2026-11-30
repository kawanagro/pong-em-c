#include "bibtela.h"
#include "src/fisica.h"
#include "src/adversario.h"

typedef char Matriz[ALTURA + 1][LARGURA + 1];

static const char *dificuldades[] = {
    "MULTIPLAYER",
    "FACIL",
    "NORMAL",
    "DIFICIL",
    "ULTRA HARD"
};

static void inserir_texto(Matriz m, int linha,
                         int coluna, const char *texto)
{
    int i;

    for (i = 0; texto[i] && coluna + i < LARGURA; i++)
        m[linha][coluna + i] = texto[i];
}

static void montar_arena(Matriz m, const Partida *p,
                        int modo)
{
    int i, j;
    char texto[40];

    memset(m, ' ', sizeof(Matriz));

    for (j = 0; j <= LARGURA; j++) {
        m[0][j] = '-';
        m[TOPO][j] = '-';
        m[ALTURA][j] = '-';
    }

    for (i = 1; i < ALTURA; i++) {
        if (i == TOPO)
            continue;

        m[i][0] = '|';
        m[i][LARGURA] = '|';
    }

    m[0][0] = '1';
    m[0][LARGURA] = '2';
    m[ALTURA][0] = '3';
    m[ALTURA][LARGURA] = '4';
    m[TOPO][0] = '5';
    m[TOPO][LARGURA] = '6';

    for (i = TOPO + 1; i < ALTURA; i++)
        m[i][LARGURA / 2] = ':';

    snprintf(texto, sizeof(texto),
             "JOGADOR 1: %02d", p->pontos1);

    inserir_texto(m, 1, 3, texto);
    inserir_texto(m, 1, 29, "X");

    snprintf(texto, sizeof(texto),
             modo ? "CPU: %02d" : "JOGADOR 2: %02d",
             p->pontos2);

    inserir_texto(m, 1, 40, texto);

    for (i = 0; i < RAQUETE; i++) {
        m[p->esquerda + i][2] = '#';
        m[p->direita + i][LARGURA - 2] = '#';
    }

    if (p->bola.x > 0 && p->bola.x < LARGURA)
        m[p->bola.y][p->bola.x] = 'O';
}

static const char *simbolo(char c)
{
    switch (c) {
        case '#': return "█";
        case 'O': return "●";
        case '-': return "═";
        case '|': return "║";
        case ':': return "┊";
        case '1': return "╔";
        case '2': return "╗";
        case '3': return "╚";
        case '4': return "╝";
        case '5': return "╠";
        case '6': return "╣";
        default: return NULL;
    }
}

static void renderizar(Matriz m)
{
    int i, j, cor;
    char c;
    const char *s;

    for (i = 0; i <= ALTURA; i++) {
        for (j = 0; j <= LARGURA; j++) {
            c = m[i][j];

            if (c == ' ')
                continue;

            if (i == 1 && j > 0 && j < LARGURA) {
                ativar_cor(COR_PLACAR);
                xyprintch(i, j, c);
                desativar_cor(COR_PLACAR);
                continue;
            }

            cor = COR_BORDA;

            if (c == '#')
                cor = j < LARGURA / 2 ?
                      COR_JOGADOR1 : COR_JOGADOR2;
            else if (c == 'O')
                cor = COR_BOLA;

            ativar_cor(cor);

            s = simbolo(c);

            if (s)
                xyprint(i, j, s);
            else
                xyprintch(i, j, c);

            desativar_cor(cor);
        }
    }
}

static void exibir_partida(const Partida *p,
                          int modo, int pausado)
{
    Matriz m;
    char painel[65];

    clear_screen();

    montar_arena(m, p, modo);
    renderizar(m);

    snprintf(painel, sizeof(painel),
             "%s | Rebotes: %d | Recorde: %d",
             dificuldades[modo],
             p->rebotes, p->recorde);

    ativar_cor(COR_PLACAR);
    xyprint(21, 2, painel);
    desativar_cor(COR_PLACAR);

    if (pausado)
        xyprint(22, 2, "PAUSADO | P: Continuar | Q: Menu");
    else
        xyprint(22, 2,
                modo ? "W/S: Mover | P: Pausa | Q: Menu" :
                "W/S: J1 | Setas: J2 | P: Pausa | Q: Menu");

    atualizar_tela();
}

static void contagem_regressiva(void)
{
    int i;

    for (i = 3; i > 0; i--) {
        ativar_cor(COR_PLACAR);
        xyprint(10, 25, "PREPARE-SE");
        xyprintint(11, 30, "%d", i);
        desativar_cor(COR_PLACAR);

        atualizar_tela();
        aguardar(700);
    }

    limpar_teclado();
}

static void resultado(const Partida *p, int modo)
{
    char texto[60];

    clear_screen();

    ativar_cor(COR_PLACAR);
    xyprint(3, 22, "FIM DE PARTIDA");
    desativar_cor(COR_PLACAR);

    if (p->pontos1 == PONTOS_VITORIA)
        xyprint(7, 19, "JOGADOR 1 VENCEU!");
    else
        xyprint(7, 19, modo ?
                "COMPUTADOR VENCEU!" :
                "JOGADOR 2 VENCEU!");

    snprintf(texto, sizeof(texto),
             "Placar final: %d x %d",
             p->pontos1, p->pontos2);

    xyprint(10, 20, texto);

    snprintf(texto, sizeof(texto),
             "Maior sequencia: %d rebotes", p->recorde);

    xyprint(12, 17, texto);
    xyprint(17, 12, "Pressione uma tecla para voltar.");

    atualizar_tela();
    limpar_teclado();
    ler_tecla();
}

static void jogar(int modo)
{
    Partida p;
    int tecla;
    int quadro = 0;
    int pausado = 0;
    int sair = 0;
    int i;

    iniciar_partida(&p);

    ativar_interatividade();
    ativar_modo_buffer();

    exibir_partida(&p, modo, 0);
    contagem_regressiva();

    while (!sair &&
           p.pontos1 < PONTOS_VITORIA &&
           p.pontos2 < PONTOS_VITORIA) {

        for (i = 0; i < 16; i++) {
            tecla = ler_tecla();

            if (tecla == ERR)
                break;

            if (tecla == 'q' || tecla == 'Q') {
                sair = 1;
                break;
            }

            if (tecla == 'p' || tecla == 'P') {
                pausado = !pausado;
                continue;
            }

            if (pausado)
                continue;

            switch (tecla) {
                case 'w':
                case 'W':
                    mover_cima(&p.esquerda, TOPO + 1);
                    break;

                case 's':
                case 'S':
                    mover_baixo(&p.esquerda,
                                ALTURA - RAQUETE);
                    break;

                case KEY_UP:
                    if (!modo)
                        mover_cima(&p.direita, TOPO + 1);
                    break;

                case KEY_DOWN:
                    if (!modo)
                        mover_baixo(&p.direita,
                                    ALTURA - RAQUETE);
                    break;
            }
        }

        if (sair)
            break;

        if (!pausado) {
            quadro++;

            if (modo)
                mover_adversario(&p, modo, quadro);

            atualizar_partida(&p);
        }

        exibir_partida(&p, modo, pausado);

        aguardar(pausado ? 80 :
                 intervalo_jogo(modo, p.rebotes));
    }

    desativar_modo_buffer();
    desativar_interatividade();
    limpar_teclado();

    if (!sair)
        resultado(&p, modo);
}

static int escolher_dificuldade(void)
{
    int tecla;

    while (1) {
        clear_screen();

        ativar_cor(COR_PLACAR);
        xyprint(2, 18, "NIVEL DE DIFICULDADE");
        desativar_cor(COR_PLACAR);

        xyprint(6, 15, "1 - Facil");
        xyprint(8, 15, "2 - Normal");
        xyprint(10, 15, "3 - Dificil");

        ativar_cor(COR_JOGADOR2);
        xyprint(12, 15, "4 - ULTRA HARD");
        desativar_cor(COR_JOGADOR2);

        xyprint(15, 8, "Adversario com previsao matematica");
        xyprint(19, 15, "Q - Voltar");

        atualizar_tela();

        tecla = ler_tecla();

        if (tecla >= '1' && tecla <= '4')
            return tecla - '0';

        if (tecla == 'q' || tecla == 'Q')
            return 0;
    }
}

static void instrucoes(void)
{
    clear_screen();

    ativar_cor(COR_PLACAR);
    xyprint(2, 23, "COMO JOGAR");
    desativar_cor(COR_PLACAR);

    xyprint(5, 5, "W/S     - Jogador 1");
    xyprint(7, 5, "Setas   - Jogador 2");
    xyprint(9, 5, "P       - Pausar");
    xyprint(11, 5, "Q       - Voltar ao menu");
    xyprint(14, 5, "Vence quem marcar cinco pontos.");
    xyprint(16, 5, "A bola acelera a cada rebote.");
    xyprint(18, 5, "Ultra Hard preve a trajetoria da bola.");
    xyprint(21, 5, "Pressione uma tecla para voltar.");

    atualizar_tela();
    limpar_teclado();
    ler_tecla();
}

int main(void)
{
    int opcao, modo;

    setlocale(LC_ALL, "");

    init_screen(24, 65);
    iniciar_cores();

    while (1) {
        clear_screen();

        ativar_cor(COR_PLACAR);
        xyprint(2, 20, "P O N G   2.0");
        xyprint(4, 18, "ULTRA HARD EDITION");
        desativar_cor(COR_PLACAR);

        xyprint(8, 15, "1 - Jogar contra o computador");
        xyprint(10, 15, "2 - Multiplayer local");
        xyprint(12, 15, "3 - Instrucoes");
        xyprint(14, 15, "4 - Sair");

        xyprint(19, 15, "Selecione uma opcao:");

        atualizar_tela();

        opcao = ler_tecla();

        switch (opcao) {
            case '1':
                modo = escolher_dificuldade();

                if (modo)
                    jogar(modo);

                break;

            case '2':
                jogar(0);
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
