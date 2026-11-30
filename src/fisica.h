#ifndef FISICA_H
#define FISICA_H

#define LARGURA 60
#define ALTURA 20
#define TOPO 2
#define RAQUETE 4
#define PONTOS_VITORIA 5

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Bola;

typedef struct {
    int esquerda;
    int direita;
    int pontos1;
    int pontos2;
    int rebotes;
    int recorde;
    Bola bola;
} Partida;

void iniciar_partida(Partida *p);
void reiniciar_bola(Bola *b, int direcao);
void rebater_parede(Bola *b);
int prever_trajetoria(Bola b);
int atualizar_partida(Partida *p);
int intervalo_jogo(int dificuldade, int rebotes);

#endif
