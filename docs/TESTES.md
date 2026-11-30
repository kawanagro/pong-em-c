# Relatorio de testes

Versao: 1.0.0-rc1

## Testes automatizados

Para executar:

    make test

Os testes verificam as funcoes de movimentacao
da biblioteca bibtela e seus respectivos limites.

## Resultado da execucao

```text
gcc -Wall -Wextra -std=c99 tests/test_movimentacao.c -o tests/test_movimentacao -L. -lbibtela -lncursesw
./tests/test_movimentacao

TESTES AUTOMATIZADOS DA BIBTELA

[OK] Movimentacao para cima
[OK] Movimentacao para baixo
[OK] Movimentacao para esquerda
[OK] Movimentacao para direita
[OK] Respeita limite superior
[OK] Respeita limite inferior
[OK] Respeita limite esquerdo
[OK] Respeita limite direito
[OK] Movimentos repetidos para cima
[OK] Movimentos repetidos para baixo
[OK] Movimentacao independente das raquetes

============================
Aprovados: 11
Reprovados: 0
============================
```

## Compilacao

- [x] Compilacao da biblioteca.
- [x] Compilacao do Pong.
- [x] Compilacao do programa de teste.
- [x] Execucao dos testes automatizados.

## Testes interativos

Os itens abaixo precisam ser confirmados manualmente.

- [ ] Menu inicial.
- [ ] Modo contra o computador.
- [ ] Modo para dois jogadores.
- [ ] Movimentacao com W e S.
- [ ] Movimentacao com as setas.
- [ ] Colisao com paredes.
- [ ] Colisao com raquetes.
- [ ] Atualizacao do placar.
- [ ] Sistema de cores.
- [ ] Vitoria com cinco pontos.
- [ ] Inicio de uma nova partida.
- [ ] Retorno ao menu.
- [ ] Encerramento do programa.
- [ ] Teste interativo da biblioteca original.

## Comandos

    make
    make test
    make run
    make debug
    make clean

## Testes da versao 2.0

Resultado da execucao automatizada:
```text
gcc -Wall -Wextra -std=c99 tests/test_movimentacao.c -o tests/test_movimentacao -L. -lbibtela -lncursesw
./tests/test_movimentacao

TESTES AUTOMATIZADOS DA BIBTELA

[OK] Movimentacao para cima
[OK] Movimentacao para baixo
[OK] Movimentacao para esquerda
[OK] Movimentacao para direita
[OK] Respeita limite superior
[OK] Respeita limite inferior
[OK] Respeita limite esquerdo
[OK] Respeita limite direito
[OK] Movimentos repetidos para cima
[OK] Movimentos repetidos para baixo
[OK] Movimentacao independente das raquetes

============================
Aprovados: 11
Reprovados: 0
============================
```

## Validacao da versao 2.0.0-rc1

Data: 30/11/2026

Resultado: 22 testes aprovados.

```text
./tests/test_movimentacao

TESTES AUTOMATIZADOS DA BIBTELA

[OK] Movimentacao para cima
[OK] Movimentacao para baixo
[OK] Movimentacao para esquerda
[OK] Movimentacao para direita
[OK] Respeita limite superior
[OK] Respeita limite inferior
[OK] Respeita limite esquerdo
[OK] Respeita limite direito
[OK] Movimentos repetidos para cima
[OK] Movimentos repetidos para baixo
[OK] Movimentacao independente das raquetes

============================
Aprovados: 11
Reprovados: 0
============================
./tests/test_fisica
[OK] Inicializacao da partida
[OK] Colisao superior
[OK] Colisao inferior
[OK] Colisao com raquete esquerda
[OK] Colisao com raquete direita
[OK] Pontuacao do jogador 1
[OK] Pontuacao do jogador 2
[OK] Previsao de trajetoria direta
[OK] Previsao considerando rebote
[OK] Limite de velocidade
[OK] Aceleracao progressiva

11 testes de fisica aprovados.
```

## Validacao final da versao 2.0

Resultados obtidos no ambiente local:

```text
gcc -Wall -Wextra -std=c99 tests/test_movimentacao.c -o tests/test_movimentacao -L. -lbibtela -lncursesw
gcc -Wall -Wextra -std=c99 tests/test_fisica.c src/fisica.c -o tests/test_fisica
./tests/test_movimentacao

TESTES AUTOMATIZADOS DA BIBTELA

[OK] Movimentacao para cima
[OK] Movimentacao para baixo
[OK] Movimentacao para esquerda
[OK] Movimentacao para direita
[OK] Respeita limite superior
[OK] Respeita limite inferior
[OK] Respeita limite esquerdo
[OK] Respeita limite direito
[OK] Movimentos repetidos para cima
[OK] Movimentos repetidos para baixo
[OK] Movimentacao independente das raquetes

============================
Aprovados: 11
Reprovados: 0
============================
./tests/test_fisica
[OK] Inicializacao da partida
[OK] Colisao superior
[OK] Colisao inferior
[OK] Colisao com raquete esquerda
[OK] Colisao com raquete direita
[OK] Pontuacao do jogador 1
[OK] Pontuacao do jogador 2
[OK] Previsao de trajetoria direta
[OK] Previsao considerando rebote
[OK] Limite de velocidade
[OK] Aceleracao progressiva

11 testes de fisica aprovados.
```
