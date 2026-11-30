# Modo Ultra Hard

## Objetivo

Implementar um adversário automático capaz
de antecipar a posição futura da bola.

## Funcionamento

A função prever_trajetoria recebe uma cópia
da estrutura Bola e simula seu deslocamento.

Durante a simulação, são consideradas
as colisões com as paredes horizontais.

A simulação termina quando a bola alcança
a região da raquete direita.

A coordenada vertical resultante é utilizada
como alvo pelo computador.

## Exemplo

Considere uma bola com:

    x = 50
    y = 10
    dx = 1
    dy = 1

A região de colisão da raquete direita
está na coluna 57.

Após sete deslocamentos, a coordenada
vertical prevista será 17.

O computador procura posicionar sua
raquete nessa região.

## Diferença entre os modos

Nos modos Fácil, Normal e Difícil,
o computador acompanha a posição atual
da bola em frequências diferentes.

No Ultra Hard, o computador utiliza
a posição futura prevista e pode
movimentar-se a cada quadro.

## Limitações

O algoritmo não utiliza aprendizado
de máquina e não aprende com o jogador.

O adversário segue regras determinísticas.

A previsão considera o estado atual
da bola e os rebotes nas paredes.

A dificuldade elevada pode tornar
o adversário muito difícil de vencer.
