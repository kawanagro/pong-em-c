#include "fisica.h"

void reiniciar_bola(Bola *b, int direcao)
{
    b->x = LARGURA / 2;
    b->y = (TOPO + ALTURA) / 2;
    b->dx = direcao;
    b->dy = b->dy < 0 ? 1 : -1;
}

void iniciar_partida(Partida *p)
{
    *p = (Partida){0};

    p->esquerda = 9;
    p->direita = 9;

    reiniciar_bola(&p->bola, 1);
}

void rebater_parede(Bola *b)
{
    if (b->y <= TOPO + 1) {
        b->y = TOPO + 1;
        b->dy = 1;
    } else if (b->y >= ALTURA - 1) {
        b->y = ALTURA - 1;
        b->dy = -1;
    }
}

static int atingiu_raquete(int y, int raquete)
{
    return y >= raquete && y < raquete + RAQUETE;
}

static void rebater_raquete(Bola *b, int raquete)
{
    int impacto = b->y - raquete;

    b->dx = -b->dx;

    if (impacto == 0)
        b->dy = -1;
    else if (impacto == RAQUETE - 1)
        b->dy = 1;
    else
        b->dy = 0;
}

int prever_trajetoria(Bola b)
{
    if (b.dx <= 0)
        return (TOPO + ALTURA) / 2;

    while (b.x < LARGURA - 3) {
        b.x += b.dx;
        b.y += b.dy;

        rebater_parede(&b);
    }

    return b.y;
}

int atualizar_partida(Partida *p)
{
    Bola *b = &p->bola;

    b->x += b->dx;
    b->y += b->dy;

    rebater_parede(b);

    if (b->dx < 0 && b->x == 3 &&
        atingiu_raquete(b->y, p->esquerda)) {

        rebater_raquete(b, p->esquerda);
        p->rebotes++;
    }

    if (b->dx > 0 && b->x == LARGURA - 3 &&
        atingiu_raquete(b->y, p->direita)) {

        rebater_raquete(b, p->direita);
        p->rebotes++;
    }

    if (p->rebotes > p->recorde)
        p->recorde = p->rebotes;

    if (b->x <= 0) {
        p->pontos2++;
        p->rebotes = 0;

        reiniciar_bola(b, 1);
        return 2;
    }

    if (b->x >= LARGURA) {
        p->pontos1++;
        p->rebotes = 0;

        reiniciar_bola(b, -1);
        return 1;
    }

    return 0;
}

int intervalo_jogo(int dificuldade, int rebotes)
{
    const int velocidades[] = {80, 110, 80, 60, 45};
    int intervalo;

    if (dificuldade < 0 || dificuldade > 4)
        dificuldade = 2;

    intervalo = velocidades[dificuldade];
    intervalo -= rebotes * 3;

    return intervalo < 22 ? 22 : intervalo;
}
