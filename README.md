# Pong em C — Ultra Hard Edition

Projeto acadêmico desenvolvido em linguagem C
com programação estruturada, matrizes
bidimensionais e interfaces TUI.

## Integrantes

- Kawan Bezerra
- Carlos Vinicius

Professor: Eleudson.

## Funcionalidades

- Biblioteca bibtela4 adaptada.
- Matriz bidimensional.
- Raquetes sólidas e coloridas.
- Bola circular e bordas contínuas.
- Placar na parte superior.
- Colisões com paredes e raquetes.
- Multiplayer local.
- Quatro níveis de dificuldade.
- Adversário com previsão de trajetória.
- Aceleração progressiva.
- Contagem regressiva.
- Pausa e retomada.
- Estatísticas de rebotes.
- Tela de vitória.
- Início de novas partidas.
- 22 casos de testes automatizados.

## Dependências

    sudo apt update
    sudo apt install build-essential git libncurses-dev unzip

## Clonagem

    git clone https://github.com/kawanagro/pong-em-c.git
    cd pong-em-c

## Compilação

    make clean
    make

## Execução

    ./pong

## Testes automatizados

    make test

## Teste da biblioteca

    ./tstbibtela

## Controles

| Tecla | Ação |
|---|---|
| W | Jogador 1 sobe |
| S | Jogador 1 desce |
| Seta para cima | Jogador 2 sobe |
| Seta para baixo | Jogador 2 desce |
| P | Pausar ou continuar |
| Q | Retornar ao menu |

Vence quem atingir cinco pontos.

## Dificuldades

- Fácil.
- Normal.
- Difícil.
- Ultra Hard.

## Dimensões mínimas

- Pong: 24 linhas e 65 colunas.
- Teste da biblioteca: 25 linhas e 80 colunas.

Verifique utilizando:

    stty size

## Estrutura

    pong-em-c/
    |-- pong.c
    |-- bibtela.c
    |-- bibtela.h
    |-- tstbibtela.c
    |-- Makefile
    |-- VERSION
    |-- CHANGELOG.md
    |-- src/
    |   |-- fisica.c
    |   |-- fisica.h
    |   |-- adversario.c
    |   |-- adversario.h
    |-- tests/
    |-- docs/

## Documentação

- [Integrantes](docs/INTEGRANTES.md)
- [Configuração do ambiente](docs/CONFIGURACAO_AMBIENTE.md)
- [Diário de desenvolvimento](docs/DIARIO_DESENVOLVIMENTO.md)
- [Diário de IA](docs/DIARIO_IA.md)
- [Registro de prompts](docs/PROMPTS_COMPLETOS.md)
- [Explicação técnica](docs/EXPLICACAO_CODIGO.md)
- [Modo Ultra Hard](docs/ULTRA_HARD.md)
- [Testes](docs/TESTES.md)
- [Avaliação oral](docs/AVALIACAO_ORAL.md)

## Créditos

Biblioteca bibtela4 original disponibilizada
pelo professor e adaptada para o projeto.
