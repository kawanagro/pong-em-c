#include <assert.h>
#include <stdio.h>
#include "../src/fisica.h"

int main(void)
{
    Partida p;
    Bola b;

    iniciar_partida(&p);

    assert(p.pontos1 == 0 && p.pontos2 == 0);
    puts("[OK] Inicializacao da partida");

    b = (Bola){20, 2, 1, -1};
    rebater_parede(&b);

    assert(b.y == 3 && b.dy == 1);
    puts("[OK] Colisao superior");

    b = (Bola){20, 20, 1, 1};
    rebater_parede(&b);

    assert(b.y == 19 && b.dy == -1);
    puts("[OK] Colisao inferior");

    p.bola = (Bola){4, p.esquerda, -1, 0};
    atualizar_partida(&p);

    assert(p.bola.dx == 1);
    assert(p.rebotes == 1);
    puts("[OK] Colisao com raquete esquerda");

    p.bola = (Bola){56, p.direita, 1, 0};
    atualizar_partida(&p);

    assert(p.bola.dx == -1);
    puts("[OK] Colisao com raquete direita");

    p.bola = (Bola){59, 10, 1, 0};
    assert(atualizar_partida(&p) == 1);
    assert(p.pontos1 == 1);
    puts("[OK] Pontuacao do jogador 1");

    p.bola = (Bola){1, 10, -1, 0};
    assert(atualizar_partida(&p) == 2);
    assert(p.pontos2 == 1);
    puts("[OK] Pontuacao do jogador 2");

    b = (Bola){50, 10, 1, 1};

    assert(prever_trajetoria(b) == 17);
    puts("[OK] Previsao de trajetoria direta");

    b = (Bola){50, 17, 1, 1};

    assert(prever_trajetoria(b) == 14);
    puts("[OK] Previsao considerando rebote");

    assert(intervalo_jogo(4, 100) == 22);
    puts("[OK] Limite de velocidade");

    assert(intervalo_jogo(4, 5) <
           intervalo_jogo(4, 0));
    puts("[OK] Aceleracao progressiva");

    puts("\n11 testes de fisica aprovados.");

    return 0;
}
