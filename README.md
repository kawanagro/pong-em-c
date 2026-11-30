
# Pong em C

## Sobre o projeto

Este projeto consiste na implementação do clássico jogo Pong,
desenvolvido na linguagem C utilizando a biblioteca ncurses
para interface gráfica no terminal.

O jogo permite que dois jogadores disputem uma partida,
controlando suas raquetes pelo teclado.

O objetivo do projeto é praticar lógica de programação,
estruturas de repetição, estruturas condicionais, funções,
manipulação de variáveis e versionamento de código com Git.

## Funcionalidades

- Menu inicial interativo.
- Modo multiplayer local.
- Movimentação das raquetes.
- Movimentação automática da bola.
- Colisões com as paredes.
- Colisões com as raquetes.
- Sistema de pontuação.
- Condição de vitória.
- Tela de instruções.
- Possibilidade de iniciar novas partidas.

## Tecnologias utilizadas

- Linguagem C
- Biblioteca ncurses
- GCC
- Ubuntu / WSL
- Visual Studio Code
- Git
- GitHub

## Como executar

### 1. Instalar as dependências

```bash
sudo apt update
sudo apt install gcc libncurses-dev git
```

### 2. Clonar o repositório

```bash
git clone https://github.com/kawanagro/pong-em-c.git
```

### 3. Acessar a pasta do projeto

```bash
cd pong-em-c
```

### 4. Compilar o código

```bash
gcc pong.c -o pong -lncurses
```

### 5. Executar o jogo

```bash
./pong
```

## Controles

| Jogador | Tecla | Ação |
|---|---|---|
| Jogador 1 | W | Subir |
| Jogador 1 | S | Descer |
| Jogador 2 | ↑ | Subir |
| Jogador 2 | ↓ | Descer |
| Ambos | Q | Voltar ao menu |

## Regras do jogo

- Cada jogador controla uma raquete.
- A bola rebate nas paredes superior e inferior.
- Os jogadores devem impedir que a bola ultrapasse suas raquetes.
- Quando a bola atinge uma lateral, o adversário recebe um ponto.
- O primeiro jogador a atingir 5 pontos vence a partida.

## Estrutura do projeto

```text
pong-em-c/
├── pong.c
├── README.md
└── .gitignore
```

## Etapas de desenvolvimento

1. Estrutura inicial do projeto.
2. Configuração da biblioteca ncurses.
3. Desenho do campo.
4. Criação das raquetes.
5. Movimentação das raquetes.
6. Criação da bola.
7. Movimentação da bola.
8. Colisões com as paredes.
9. Colisões com as raquetes.
10. Sistema de pontuação.
11. Condição de vitória.
12. Menu inicial.
13. Documentação final.

## Autor

Desenvolvido por Kawan.

GitHub: https://github.com/kawanagro

## Status do projeto

Concluído.