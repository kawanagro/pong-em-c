#include <stdio.h>
#include <stdlib.h>
#include "../bibtela.h"

static int aprovados = 0;
static int reprovados = 0;

void verificar(int resultado, const char *descricao) {

    if (resultado) {
        printf("[OK] %s\n", descricao);
        aprovados++;
    } else {
        printf("[ERRO] %s\n", descricao);
        reprovados++;
    }
}

int main(void) {

    int x;
    int y;
    int i;

    printf("\nTESTES AUTOMATIZADOS DA BIBTELA\n\n");

    /* Teste de movimento para cima. */
    x = 10;
    mover_cima(&x, 3);

    verificar(x == 9,
              "Movimentacao para cima");

    /* Teste de movimento para baixo. */
    x = 10;
    mover_baixo(&x, 16);

    verificar(x == 11,
              "Movimentacao para baixo");

    /* Teste de movimento para esquerda. */
    y = 10;
    mover_esquerda(&y, 1);

    verificar(y == 9,
              "Movimentacao para esquerda");

    /* Teste de movimento para direita. */
    y = 10;
    mover_direita(&y, 59);

    verificar(y == 11,
              "Movimentacao para direita");

    /* Limite superior. */
    x = 3;
    mover_cima(&x, 3);

    verificar(x == 3,
              "Respeita limite superior");

    /* Limite inferior. */
    x = 16;
    mover_baixo(&x, 16);

    verificar(x == 16,
              "Respeita limite inferior");

    /* Limite esquerdo. */
    y = 1;
    mover_esquerda(&y, 1);

    verificar(y == 1,
              "Respeita limite esquerdo");

    /* Limite direito. */
    y = 59;
    mover_direita(&y, 59);

    verificar(y == 59,
              "Respeita limite direito");

    /* Movimentos repetidos para cima. */
    x = 10;

    for (i = 0; i < 100; i++) {
        mover_cima(&x, 3);
    }

    verificar(x == 3,
              "Movimentos repetidos para cima");

    /* Movimentos repetidos para baixo. */
    x = 10;

    for (i = 0; i < 100; i++) {
        mover_baixo(&x, 16);
    }

    verificar(x == 16,
              "Movimentos repetidos para baixo");

    /* Independencia das raquetes. */
    int raquete1 = 10;
    int raquete2 = 10;

    mover_cima(&raquete1, 3);
    mover_baixo(&raquete2, 16);

    verificar(raquete1 == 9 && raquete2 == 11,
              "Movimentacao independente das raquetes");

    printf("\n============================\n");
    printf("Aprovados: %d\n", aprovados);
    printf("Reprovados: %d\n", reprovados);
    printf("============================\n");

    return reprovados == 0 ?
           EXIT_SUCCESS : EXIT_FAILURE;
}
