# Diário de desenvolvimento

## Integrantes

Kawan Bezerra e Carlos Vinicius.

## Projeto

Pong em C — Programação estruturada,
matrizes e interfaces TUI.

## Etapa 1 — Preparação do ambiente

O ambiente foi configurado utilizando Ubuntu
por meio do WSL no Windows.

Foram instalados o compilador GCC, GNU Make,
Git e as dependências da biblioteca ncurses.

Durante a configuração, ocorreram dificuldades
com a instalação de pacotes e com a compilação.

O ambiente foi ajustado e os comandos foram
executados no terminal.

## Etapa 2 — Estrutura inicial

O desenvolvimento começou pela representação
do campo, seguida pela inclusão das raquetes
e da bola.

As funcionalidades foram acrescentadas
progressivamente e registradas no GitHub.

## Etapa 3 — Adaptação da bibtela

A biblioteca original disponibilizada pelo
professor foi incorporada ao projeto.

Foram adicionadas funções de movimentação,
interatividade, cores e atualização da tela.

Também foram realizados ajustes na criação
e no encerramento das janelas.

## Etapa 4 — Implementação das regras

Foram implementadas as colisões com paredes
e raquetes, a pontuação e a condição de vitória.

O placar foi posicionado na parte superior
da matriz bidimensional.

## Etapa 5 — Primeiras melhorias

O projeto recebeu um menu principal,
modo contra o computador, multiplayer local,
cores e tela de instruções.

A renderização foi ajustada para reduzir
atualizações desnecessárias da tela.

## Etapa 6 — Testes e organização

Foram acrescentados testes automatizados
para verificar as funções de movimentação
da biblioteca.

A primeira versão de testes recebeu
a identificação 1.0.0-rc1.

## Etapa 7 — Evolução para a versão 2.0

Em 30/11/2026, foi iniciada uma atualização
da interface e da estrutura do jogo.

As raquetes passaram a ser representadas
por blocos sólidos durante a renderização.

A bola recebeu uma representação circular
e as bordas foram substituídas por linhas
contínuas.

A física e o comportamento do computador
foram separados em módulos.

Foram acrescentados quatro níveis de
dificuldade, pausa, contagem regressiva,
aceleração progressiva e estatísticas
de rebotes.

O principal diferencial foi a implementação
do modo Ultra Hard, baseado na previsão
matemática da trajetória da bola.

## Etapa 8 — Validação

A compilação foi realizada no Ubuntu
utilizando o Makefile.

Foram executados os 11 testes anteriores
de movimentação e os 11 novos testes
de física.

Todos os 22 casos foram aprovados.

Durante a execução, foi identificado
que o terminal precisava possuir dimensões
mínimas de 24 linhas e 65 colunas.

Após o ajuste da janela, foi possível
executar e visualizar a nova interface.

## Utilização de inteligência artificial

O ChatGPT foi utilizado como ferramenta
de apoio durante o desenvolvimento.

O auxílio envolveu explicações de conceitos,
orientações sobre o ambiente, diagnóstico
de erros, elaboração e revisão de código,
testes e organização da documentação.

Os comandos foram executados no ambiente
local, com compilação, testes e envio
das alterações ao GitHub.

Os registros específicos de utilização
estão nos arquivos DIARIO_IA.md e
PROMPTS_COMPLETOS.md.

A autoria individual das atividades e
interações deve corresponder à participação
efetiva de cada integrante.

## Conclusão

O projeto permitiu trabalhar conceitos
de matrizes, ponteiros, funções, estruturas,
condicionais, repetições, bibliotecas,
modularização e controle de versão.

A versão 2.0 representa uma evolução
da implementação inicial, preservando
os requisitos principais do trabalho.
