# Pong em C

## Sobre o projeto

Implementação do clássico jogo Pong utilizando a linguagem C, programação estruturada e interface textual (TUI), por meio da biblioteca bibtela4 adaptada e da biblioteca ncurses.

O projeto foi desenvolvido como atividade acadêmica, aplicando conceitos de funções, estruturas condicionais, estruturas de repetição, ponteiros, coordenadas de tela, movimentação e interação com o usuário.

## Funcionalidades

- Menu principal interativo.
- Modo de um jogador contra o computador.
- Modo de dois jogadores.
- Movimentação das raquetes em tempo real.
- Movimentação automática da bola.
- Colisão com paredes e raquetes.
- Sistema de pontuação.
- Placar na parte superior da matriz.
- Interface colorida.
- Tela de instruções.
- Tela de vitória.
- Possibilidade de iniciar novas partidas.
- Otimização da atualização da tela.

## Tecnologias utilizadas

- Linguagem C
- Biblioteca bibtela4
- Biblioteca ncurses
- GCC
- GNU Make
- Ubuntu
- WSL
- Visual Studio Code
- Git
- GitHub

## Adaptação da biblioteca bibtela4

A biblioteca original disponibilizada pelo professor foi adaptada para permitir a implementação de jogos interativos em tempo real.

### Funções de interatividade

| Função | Finalidade |
|---|---|
| ativar_interatividade() | Configurar a interação em tempo real. |
| desativar_interatividade() | Restaurar o funcionamento normal do teclado. |
| ler_tecla() | Capturar teclas pressionadas. |
| atualizar_tela() | Atualizar a interface. |
| aguardar() | Controlar o intervalo de atualização. |

### Funções de movimentação

| Função | Finalidade |
|---|---|
| mover_cima() | Movimentar para cima. |
| mover_baixo() | Movimentar para baixo. |
| mover_esquerda() | Movimentar para a esquerda. |
| mover_direita() | Movimentar para a direita. |

### Funções de coloração

| Função | Finalidade |
|---|---|
| iniciar_cores() | Configurar as combinações de cores. |
| ativar_cor() | Ativar uma cor. |
| desativar_cor() | Desativar uma cor. |

### Funções de otimização

| Função | Finalidade |
|---|---|
| ativar_modo_buffer() | Suspender atualizações individuais da tela. |
| desativar_modo_buffer() | Restaurar as atualizações individuais. |
| limpar_teclado() | Limpar as teclas acumuladas. |

## Modos de jogo

### Um jogador

O jogador controla a raquete esquerda e enfrenta o computador, que movimenta automaticamente a raquete direita com base na posição vertical da bola.

### Dois jogadores

Dois jogadores disputam uma partida utilizando o mesmo teclado.

## Controles

| Tecla | Ação |
|---|---|
| W | Subir a raquete do jogador 1 |
| S | Descer a raquete do jogador 1 |
| ↑ | Subir a raquete do jogador 2 |
| ↓ | Descer a raquete do jogador 2 |
| Q | Retornar ao menu principal |

## Regras

- Cada jogador deve defender seu lado do campo.
- A bola rebate nas paredes horizontais e nas raquetes quando ocorre uma colisão válida.
- Quando a bola ultrapassa um dos lados do campo, o adversário recebe um ponto.
- O primeiro jogador a atingir cinco pontos vence a partida.

## Interface visual

| Elemento | Cor |
|---|---|
| Jogador 1 | Ciano |
| Jogador 2 ou computador | Vermelho |
| Bola | Amarelo |
| Placar | Verde |
| Bordas | Branco |

## Instalação das dependências

No Ubuntu, executar:

```bash
sudo apt update
sudo apt install build-essential make git libncurses-dev -y
```

## Clonagem do repositório

```bash
git clone https://github.com/kawanagro/pong-em-c.git
cd pong-em-c
```

## Compilação

```bash
make
```

## Execução

```bash
./pong
```

O terminal deverá possuir pelo menos 65 colunas e 24 linhas.

## Limpeza dos arquivos compilados

```bash
make clean
```

## Estrutura do projeto

```text
pong-em-c/
├── bibtela.c
├── bibtela.h
├── tstbibtela.c
├── pong.c
├── Makefile
├── .gitignore
├── README.md
└── docs/
    ├── DIARIO_IA.md
    ├── PROMPTS_COMPLETOS.md
    └── CONFIGURACAO_AMBIENTE.md
```

## Documentação complementar

- [Diário de utilização de inteligência artificial](docs/DIARIO_IA.md)
- [Registro dos prompts utilizados](docs/PROMPTS_COMPLETOS.md)
- [Configuração do ambiente de desenvolvimento](docs/CONFIGURACAO_AMBIENTE.md)

## Controle de versões

O desenvolvimento foi organizado em etapas incrementais utilizando Git e GitHub, registrando a implementação das funcionalidades, correções, adaptações da biblioteca e documentação.

## Inovações implementadas

- Interface colorida.
- Modo contra o computador.
- Modo multiplayer local.
- Menu interativo.
- Otimização da renderização.

## Integrantes da equipe

- Kawan Bezerra
- Carlos Vinicius

## Professor

Eleudson Queiroz

## Agradecimentos

Ao professor, pela disponibilização da biblioteca bibtela4 e pelas orientações acadêmicas.

## Finalidade

Projeto desenvolvido para fins acadêmicos, com o objetivo de aplicar conhecimentos de programação estruturada em C e desenvolvimento de interfaces textuais.