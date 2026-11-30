/*
 * Projeto Pong em C
 * Programa de teste da biblioteca bibtela4.
 */

#include "bibtela.h"

int main(void) {

    char ch;
    char palavra[70] = {0};

    int num_int = 0;
    float num_dec = 0.0f;

    /* Configuracao do idioma */
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");

    /* Inicializacao da tela */
    init_screen(25, 80);

    clear_screen();

    /* Desenho da janela */
    xywindow(0, 0, 24, 79, 2);

    /* Teste de leitura de string */
    xyprint(1, 3, "Digite uma palavra:");
    xyscanfstr(2, 3, "%69s", palavra);
    xyprint(13, 10, palavra);

    /* Teste de leitura de caractere */
    xyprint(4, 3, "Digite uma letra:");
    ch = xygetch(5, 3);
    xyprintch(14, 10, ch);

    /* Teste de leitura de inteiro */
    xyprint(7, 3, "Digite um numero inteiro:");
    xyscanfint(8, 3, "%d", &num_int);
    xyprintint(15, 10, "%d", num_int);

    /* Teste de leitura de decimal */
    xyprint(10, 3, "Digite um numero decimal:");
    xyscanfloat(11, 3, "%f", &num_dec);
    xyprintfloat(16, 10, "%.2f", num_dec);

    /* Teste de operacao matematica */
    xyprint(17, 10, "Soma dos numeros:");
    xyprintfloat(18, 10, "%.2f",
                 num_int + num_dec);

    /* Encerramento do programa */
    xyprint(22, 3,
            "Pressione uma tecla para sair.");

    atualizar_tela();
    limpar_teclado();
    ler_tecla();

    end_screen();

    return 0;
}
