# Configuracao do ambiente de desenvolvimento

## Sistema operacional

Windows com Ubuntu instalado por meio do WSL.

## Instalacao do WSL

No PowerShell do Windows:

    wsl --install -d Ubuntu

Reiniciar o computador, se solicitado.

## Verificacao do WSL

    wsl --list --verbose

## Atualizacao do Ubuntu

    sudo apt update
    sudo apt upgrade

## Instalacao das dependencias

    sudo apt install build-essential gcc make git libncurses-dev unzip

## Correcao de instalacoes interrompidas

    sudo dpkg --configure -a
    sudo apt --fix-broken install

## Configuracao do Git

    git config --global user.name "Nome do integrante"
    git config --global user.email "Email do integrante"

## Clonagem do repositorio

    git clone https://github.com/kawanagro/pong-em-c.git
    cd pong-em-c

## Visual Studio Code

Instalar as extensoes WSL e C/C++, caso seja utilizado.

Para abrir o projeto:

    code .

O projeto tambem pode ser desenvolvido exclusivamente
pelo terminal do Ubuntu.

## Compilacao

    make clean
    make

## Execucao do jogo

    ./pong

## Teste da biblioteca

    ./tstbibtela

## Dimensoes do terminal

Pong: minimo de 24 linhas e 65 colunas.

Teste da biblioteca: minimo de 25 linhas e 80 colunas.

Verificar com:

    stty size

Caso o terminal seja pequeno, aumentar a janela
ou utilizar uma janela independente do Ubuntu.

## Limpeza

    make clean

## Controle de versao

    git status
    git add arquivo
    git commit -m "Descricao da alteracao"
    git push


## Versoes reais do ambiente

```text
PRETTY_NAME="Ubuntu 26.04.1 LTS"
NAME="Ubuntu"
VERSION_ID="26.04"
VERSION="26.04.1 LTS (Resolute Raccoon)"
VERSION_CODENAME=resolute
ID=ubuntu
ID_LIKE=debian
HOME_URL="https://www.ubuntu.com/"
SUPPORT_URL="https://help.ubuntu.com/"
BUG_REPORT_URL="https://bugs.launchpad.net/ubuntu/"
PRIVACY_POLICY_URL="https://www.ubuntu.com/legal/terms-and-policies/privacy-policy"
UBUNTU_CODENAME=resolute
LOGO=ubuntu-logo
gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0
Copyright (C) 2025 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

GNU Make 4.4.1
Built for x86_64-pc-linux-gnu
Copyright (C) 1988-2023 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <https://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
git version 2.53.0
libncurses-dev:amd64	6.6+20251231-1
```

## Compilação da versão 2.0

O Makefile inclui automaticamente os módulos
de física e comportamento do adversário.

Para compilar e testar:

    make clean
    make
    make test

Para executar:

    ./pong

Caso o terminal seja pequeno, abra uma
janela independente do Ubuntu e maximize.

O ambiente deve utilizar uma configuração
de caracteres compatível com UTF-8.
