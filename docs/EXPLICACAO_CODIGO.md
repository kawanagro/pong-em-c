# Explicacao tecnica do projeto

## Objetivo

Desenvolver um jogo Pong utilizando programacao
estruturada, matrizes e interfaces TUI em C.

## Biblioteca bibtela

A biblioteca original foi adaptada para permitir
movimentacao, interatividade, cores e renderizacao.

## Funcoes adicionadas

- ativar_interatividade
- desativar_interatividade
- ler_tecla
- atualizar_tela
- aguardar
- mover_cima
- mover_baixo
- mover_esquerda
- mover_direita
- iniciar_cores
- ativar_cor
- desativar_cor
- ativar_modo_buffer
- desativar_modo_buffer
- limpar_teclado

## Matriz bidimensional

A matriz representa o campo do jogo.

Cada elemento armazena um caractere que representa
uma borda, raquete, bola, texto ou espaco vazio.

O placar fica na parte superior da matriz.

## Movimentacao

As funcoes de movimentacao recebem ponteiros
para alterar as coordenadas das raquetes.

## Colisoes

A direcao horizontal da bola e representada por dx.

A direcao vertical e representada por dy.

As colisoes com paredes alteram a direcao vertical.

As colisoes com raquetes alteram a direcao horizontal.

## Pontuacao

Quando a bola ultrapassa uma lateral do campo,
o adversario recebe um ponto.

Vence quem atingir cinco pontos.

## Interatividade

A leitura nao bloqueante permite movimentar
a bola mesmo quando nenhuma tecla e pressionada.

## Inovacoes

- Cores.
- Modo contra o computador.
- Modo para dois jogadores.
- Menu inicial.
- Tela de instrucoes.
- Tela de vitoria.
- Renderizacao com buffer.
- Validacao das dimensoes do terminal.
