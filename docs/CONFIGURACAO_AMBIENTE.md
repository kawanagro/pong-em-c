# Configuração do Ambiente de Desenvolvimento

## 1. Introdução

Este documento apresenta os procedimentos necessários para configurar o ambiente de desenvolvimento do projeto Pong em C, utilizando programação estruturada, interfaces TUI e a biblioteca bibtela4 adaptada.

## 2. Tecnologias utilizadas

| Tecnologia | Finalidade |
|---|---|
| Windows | Sistema operacional principal |
| WSL | Execução do ambiente Linux no Windows |
| Ubuntu | Distribuição Linux |
| Visual Studio Code | Editor de código-fonte |
| GCC | Compilador da linguagem C |
| GNU Make | Automatização da compilação |
| ncurses | Desenvolvimento de interfaces no terminal |
| bibtela4 | Biblioteca de interface adaptada para o Pong |
| Git | Controle de versões |
| GitHub | Hospedagem do repositório |

## 3. Instalação do WSL

Abrir o PowerShell do Windows como administrador e executar:

```powershell
wsl --install -d Ubuntu
```

Reiniciar o computador, caso solicitado.

Após a instalação, abrir o Ubuntu e configurar o nome de usuário e a senha.

Para verificar a instalação:

```powershell
wsl --list --verbose
```

## 4. Atualização do Ubuntu

No terminal do Ubuntu, executar:

```bash
sudo apt update
sudo apt upgrade -y
```

Caso ocorra um erro relacionado à interrupção do gerenciador de pacotes, executar:

```bash
sudo dpkg --configure -a
sudo apt --fix-broken install
sudo apt update
```

## 5. Instalação das ferramentas de desenvolvimento

Executar:

```bash
sudo apt install build-essential gcc make git libncurses-dev -y
```

Esses pacotes fornecem o compilador, as ferramentas de compilação, o controle de versões e os recursos necessários para utilizar a biblioteca ncurses.

Verificar as instalações:

```bash
gcc --version
make --version
git --version
```

Verificar a biblioteca ncurses:

```bash
dpkg -s libncurses-dev
```

## 6. Configuração do Visual Studio Code

1. Instalar o Visual Studio Code no Windows.
2. Abrir a área de extensões.
3. Instalar a extensão WSL da Microsoft.
4. Instalar a extensão C/C++ da Microsoft no ambiente WSL.
5. Abrir o terminal do Ubuntu.
6. Acessar a pasta do projeto.
7. Executar:

```bash
code .
```

O Visual Studio Code será aberto integrado ao ambiente Linux.

## 7. Configuração do Git

Configurar o nome e o e-mail do desenvolvedor:

```bash
git config --global user.name "Seu Nome"
git config --global user.email "seu-email@example.com"
```

Verificar as configurações:

```bash
git config --global --list
```

Cada integrante deverá utilizar sua própria identificação para registrar suas contribuições.

## 8. Obtenção do projeto

Clonar o repositório:

```bash
cd ~
git clone https://github.com/kawanagro/pong-em-c.git
cd pong-em-c
```

Abrir o projeto:

```bash
code .
```

Caso o repositório já esteja clonado, basta acessar sua pasta e atualizar os arquivos:

```bash
cd ~/pong-em-c
git pull
```

## 9. Estrutura principal do projeto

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

### Descrição dos arquivos

- **bibtela.c:** implementação da biblioteca original e das funções adicionadas.
- **bibtela.h:** declarações das funções e constantes da biblioteca.
- **tstbibtela.c:** programa original de teste da biblioteca.
- **pong.c:** implementação do jogo.
- **Makefile:** automatização da compilação.
- **.gitignore:** exclusão dos arquivos gerados durante a compilação.
- **README.md:** apresentação e instruções do projeto.
- **docs/:** documentação complementar.

## 10. Adaptação da biblioteca bibtela

A biblioteca original disponibilizada pelo professor foi incorporada ao projeto e adaptada com novas funcionalidades:

- Captura de teclas em tempo real.
- Movimentação com limites.
- Controle do intervalo de atualização.
- Utilização de cores.
- Atualização da tela por buffer.
- Limpeza das teclas acumuladas.

A biblioteca utiliza os recursos da ncurses para implementar a interface textual do jogo.

## 11. Compilação do projeto

No terminal do Ubuntu, executar:

```bash
cd ~/pong-em-c
make clean
make
```

O Makefile é responsável por compilar a biblioteca bibtela, gerar a biblioteca estática e compilar o jogo e o programa de teste.

Os principais arquivos gerados são:

- bibtela.o
- libbibtela.a
- pong
- tstbibtela

Também é possível compilar o Pong diretamente com o GCC:

```bash
gcc -Wall -Wextra pong.c bibtela.c -o pong -lncursesw
```

## 12. Execução do jogo

Após a compilação, executar:

```bash
./pong
```

O terminal deverá possuir pelo menos 65 colunas e 24 linhas.

O menu principal disponibiliza:

1. Jogar contra o computador.
2. Jogar com dois jogadores.
3. Instruções.
4. Sair.

## 13. Controles do jogo

| Tecla | Ação |
|---|---|
| W | Subir a raquete do jogador 1 |
| S | Descer a raquete do jogador 1 |
| Seta para cima | Subir a raquete do jogador 2 |
| Seta para baixo | Descer a raquete do jogador 2 |
| Q | Retornar ao menu principal |

O vencedor será o primeiro jogador a atingir cinco pontos.

## 14. Controle de versões

O Git foi utilizado para registrar as etapas de desenvolvimento do projeto.

Comandos utilizados:

```bash
git status
git add .
git commit -m "descricao da alteracao"
git push
```

Para consultar o histórico:

```bash
git log --oneline
```

O repositório está hospedado em:

https://github.com/kawanagro/pong-em-c

## 15. Solução de problemas

### Erro relacionado à biblioteca ncurses

```bash
sudo apt install libncurses-dev
```

### Comando make não encontrado

```bash
sudo apt install make
```

### Compilador GCC não encontrado

```bash
sudo apt install gcc
```

### Erros durante a compilação

```bash
make clean
make
```

### Terminal desconfigurado após uma interrupção

```bash
reset
```

### Terminal com dimensões insuficientes

Aumentar a janela do terminal ou reduzir o tamanho da fonte.

Verificar as dimensões com:

```bash
stty size
```

## 16. Considerações finais

O ambiente de desenvolvimento foi organizado utilizando ferramentas gratuitas e compatíveis com o sistema Linux.

A utilização do WSL permite desenvolver e executar o projeto em um ambiente Linux integrado ao Windows.

O controle de versões, a automatização da compilação e a documentação facilitam a manutenção e a reprodução do projeto por outros desenvolvedores.