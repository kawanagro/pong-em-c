# Pong em C

Projeto academico de programacao estruturada,
matrizes e interfaces TUI com a biblioteca
bibtela4 adaptada e ncurses.

## Funcionalidades

- Matriz bidimensional.
- Placar superior.
- Movimentacao das duas raquetes.
- Colisoes com paredes e raquetes.
- Sistema de pontuacao.
- Menu interativo.
- Modo contra o computador.
- Modo para dois jogadores.
- Sistema de cores.
- Tela de instrucoes.
- Tela de vitoria.
- Inicio de novas partidas.

## Tecnologias

- Linguagem C.
- Bibtela4.
- Ncursesw.
- GCC.
- GNU Make.
- Git e GitHub.
- Ubuntu e WSL.

## Dependencias

    sudo apt update
    sudo apt install build-essential git libncurses-dev

## Clonagem

    git clone https://github.com/kawanagro/pong-em-c.git
    cd pong-em-c

## Compilacao

    make clean
    make

## Execucao

    ./pong

## Teste da biblioteca

    ./tstbibtela

## Controles

| Tecla | Acao |
|---|---|
| W | Jogador 1 sobe |
| S | Jogador 1 desce |
| Seta para cima | Jogador 2 sobe |
| Seta para baixo | Jogador 2 desce |
| Q | Retorna ao menu |

Vence quem atingir cinco pontos.

## Dimensoes minimas

- Pong: 24 linhas e 65 colunas.
- Teste da biblioteca: 25 linhas e 80 colunas.

Verificacao:

    stty size

## Estrutura do projeto

    pong-em-c/
    |-- pong.c
    |-- bibtela.c
    |-- bibtela.h
    |-- tstbibtela.c
    |-- Makefile
    |-- README.md
    |-- .gitignore
    |-- docs/

## Documentacao

- [Integrantes](docs/INTEGRANTES.md)
- [Configuracao do ambiente](docs/CONFIGURACAO_AMBIENTE.md)
- [Diario de IA](docs/DIARIO_IA.md)
- [Prompts completos](docs/PROMPTS_COMPLETOS.md)
- [Explicacao tecnica](docs/EXPLICACAO_CODIGO.md)
- [Testes](docs/TESTES.md)
- [Preparacao oral](docs/AVALIACAO_ORAL.md)

## Professor

Eleudson.

## Creditos

Biblioteca bibtela4 original disponibilizada
pelo professor e adaptada pela equipe.


## Integrantes

- Kawan Bezerra
- Carlos Vinicius]

## Versao do projeto

1.0.0-rc1 - Candidata a versao final.

## Testes automatizados

Executar:

    make test

## Compilacao para depuracao

    make debug

## Executar diretamente pelo Makefile

    make run

## Arquivos adicionais

- [Historico de versoes](CHANGELOG.md)
- [Versao atual](VERSION)
- [Testes automatizados](tests/README.md)
- [Relatorio de testes](docs/TESTES.md)
