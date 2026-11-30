# Preparacao para avaliacao oral

## 1. O que e a biblioteca bibtela?

Uma biblioteca que encapsula operacoes de interface
textual utilizando ncurses.

## 2. Por que utilizar ncurses?

Para controlar a tela, posicionar caracteres,
reconhecer teclas e utilizar cores.

## 3. O que e uma matriz bidimensional?

Uma estrutura de dados organizada em linhas e colunas.

## 4. Como a matriz e utilizada no Pong?

Para representar visualmente o campo, as raquetes,
a bola, as bordas e o placar.

## 5. O que sao ponteiros?

Variaveis que armazenam enderecos de memoria.

## 6. Por que utilizar ponteiros na movimentacao?

Para modificar a coordenada original de uma raquete
dentro de uma funcao.

## 7. O que representam dx e dy?

As direcoes horizontal e vertical da bola.

## 8. Como ocorre uma colisao?

O programa compara as coordenadas da bola com
os limites do campo e as posicoes das raquetes.

## 9. Como funciona a pontuacao?

Quando a bola ultrapassa uma lateral, o jogador
adversario recebe um ponto.

## 10. O que e leitura nao bloqueante?

Uma leitura que permite continuar executando
o programa mesmo sem uma tecla pressionada.

## 11. Como funciona o computador?

A raquete automatica acompanha a coordenada
vertical da bola em intervalos definidos.

## 12. O que e renderizacao com buffer?

Atualizar os elementos da janela antes de realizar
a atualizacao visual completa da tela.

## 13. Para que serve o Makefile?

Automatizar a compilacao e a limpeza dos arquivos.

## 14. O que e uma biblioteca estatica?

Um conjunto de codigo objeto que pode ser ligado
ao executavel durante a compilacao.

## 15. Para que serve o Git?

Registrar alteracoes e manter o historico do projeto.

## 16. Para que serve o GitHub?

Hospedar o repositorio e permitir colaboracao.

## 17. Como iniciar uma nova partida?

Retornar ao menu e selecionar um modo de jogo.
As variaveis locais da partida sao inicializadas novamente.

## 18. Quais foram as inovacoes?

Cores, computador, multiplayer local, menu,
instrucoes e tela de vitoria.

## Questões sobre a versão 2.0

### O que é modularização?

É a divisão do programa em partes com
responsabilidades específicas.

### Por que separar a física da interface?

Para permitir testar as regras do jogo
sem precisar abrir uma janela ncurses.

### O que é uma struct?

Um tipo de dado que reúne diferentes
informações relacionadas.

### Por que utilizar a estrutura Bola?

Para reunir posição e direção em uma
única variável.

### Como funciona o Ultra Hard?

Simula a trajetória futura da bola,
considerando os rebotes nas paredes.

### Por que a função recebe uma cópia da bola?

Para calcular a previsão sem modificar
o estado real da partida.

### Como funciona a aceleração?

O intervalo entre quadros diminui
3 ms a cada rebote consecutivo.

### Por que existe um intervalo mínimo?

Para impedir que o jogo fique rápido
demais ou utilize um intervalo inválido.

### Como são exibidos os blocos sólidos?

A matriz armazena caracteres simples.
A renderização converte esses caracteres
em símbolos gráficos.

### Como funciona a pausa?

Enquanto a partida está pausada,
a atualização física da bola e das
raquetes fica suspensa.

### O que é assert?

Uma macro utilizada para verificar
se uma condição esperada é verdadeira
durante os testes.

### Quantos testes foram implementados?

22 casos: 11 de movimentação e
11 de física.
