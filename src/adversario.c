#include "../bibtela.h"
#include "adversario.h"

void mover_adversario(Partida *p, int dificuldade,
                     int quadro)
{
    const int frequencias[] = {3, 5, 3, 2, 1};
    int alvo;
    int centro;

    if (dificuldade < 1 || dificuldade > 4)
        return;

    if (quadro % frequencias[dificuldade] != 0)
        return;

    alvo = p->bola.y;

    if (dificuldade == 4)
        alvo = prever_trajetoria(p->bola);

    centro = p->direita + RAQUETE / 2;

    if (alvo < centro)
        mover_cima(&p->direita, TOPO + 1);
    else if (alvo > centro)
        mover_baixo(&p->direita, ALTURA - RAQUETE);
}
