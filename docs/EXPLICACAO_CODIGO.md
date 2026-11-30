# Explicação técnica do projeto Pong

## Identificação

Integrantes: Kawan Bezerra e Carlos Vinicius.

Professor: Eleudson.

Versão: 2.0.0-rc1.

## 1. Objetivo

O projeto consiste na implementação do jogo Pong
em linguagem C, utilizando programação estruturada,
matrizes bidimensionais e interfaces em modo texto.

A biblioteca bibtela4 disponibilizada pelo professor
foi utilizada como base para a interface do jogo.

## 2. Desenvolvimento inicial

A primeira versão foi construída progressivamente,
começando pela estrutura do campo e pela movimentação
das raquetes.

Em seguida, foram incorporados a bola, as colisões,
o sistema de pontuação, a condição de vitória
e o menu principal.

As etapas foram registradas por meio de commits
no repositório GitHub.

## 3. Adaptação da biblioteca bibtela

A biblioteca original foi preservada e ampliada
para atender às necessidades de um jogo interativo.

Foram acrescentadas funções para:

- Movimentação com limites.
- Leitura não bloqueante do teclado.
- Controle de cores.
- Atualização da tela.
- Controle do intervalo entre quadros.
- Renderização com buffer.
- Limpeza do teclado.

Também foram corrigidos problemas relacionados
à inicialização e ao encerramento da janela.

A função init_screen verifica se o terminal
possui dimensões suficientes para executar o jogo.

## 4. Matriz bidimensional

A arena é representada pelo tipo Matriz:

    typedef char Matriz[ALTURA + 1][LARGURA + 1];

A matriz possui 21 linhas e 61 colunas.

Cada posição representa um elemento da arena:

- Espaço: posição vazia.
- #: raquete.
- O: bola.
- -: borda horizontal.
- |: borda vertical.
- :: linha central.

Os caracteres internos são convertidos em símbolos
gráficos durante a renderização.

Essa separação permite melhorar a aparência
sem alterar a representação lógica da matriz.

## 5. Organização dos arquivos

### bibtela.c e bibtela.h

Implementação e declaração das funções de interface,
movimentação, interatividade e controle da tela.

### pong.c

Responsável pelo menu, leitura dos comandos,
montagem da matriz, renderização, controle da
partida e apresentação dos resultados.

### src/fisica.c e src/fisica.h

Responsáveis pelas coordenadas da bola,
colisões, pontuação e velocidade da partida.

### src/adversario.c e src/adversario.h

Responsáveis pelo comportamento do computador
nos diferentes níveis de dificuldade.

### tstbibtela.c

Programa de demonstração e teste das funções
da biblioteca.

### tests/test_movimentacao.c

Testes automatizados das funções de movimentação.

### tests/test_fisica.c

Testes automatizados das regras físicas do jogo.

### Makefile

Automatiza a compilação, ligação da biblioteca,
execução dos testes e limpeza dos arquivos.

## 6. Estruturas de dados

A estrutura Bola armazena:

- x: posição horizontal.
- y: posição vertical.
- dx: direção horizontal.
- dy: direção vertical.

A estrutura Partida reúne as informações
necessárias para controlar uma partida:

- Posição das duas raquetes.
- Pontuação dos jogadores.
- Quantidade de rebotes consecutivos.
- Maior sequência de rebotes.
- Estado da bola.

## 7. Movimentação das raquetes

As funções mover_cima e mover_baixo recebem
ponteiros para modificar diretamente as
coordenadas das raquetes.

Os limites impedem que as raquetes ultrapassem
as paredes superior e inferior.

## 8. Física da bola

A posição da bola é atualizada a cada quadro.

    x = x + dx
    y = y + dy

Ao atingir uma parede horizontal, a direção
vertical é ajustada para produzir o rebote.

Ao atingir uma raquete, a direção horizontal
é invertida.

Na versão 2.0, a direção vertical também
depende da região atingida na raquete.

As extremidades produzem deslocamento diagonal,
enquanto a região central produz movimento
horizontal.

## 9. Pontuação

Quando a bola ultrapassa uma das laterais,
o jogador adversário recebe um ponto.

A bola retorna ao centro da arena e uma
nova jogada é iniciada.

A partida termina quando um dos jogadores
atinge cinco pontos.

## 10. Níveis de dificuldade

O modo contra o computador possui quatro níveis.

Fácil:
O computador acompanha a bola a cada cinco quadros.

Normal:
O computador acompanha a bola a cada três quadros.

Difícil:
O computador acompanha a bola a cada dois quadros.

Ultra Hard:
O computador utiliza a previsão da trajetória
e pode movimentar a raquete a cada quadro.

## 11. Algoritmo Ultra Hard

A função prever_trajetoria recebe uma cópia
da estrutura Bola.

O algoritmo simula o deslocamento futuro
considerando os possíveis rebotes nas paredes.

Quando a bola está indo para a direita,
a simulação continua até a região de colisão
com a raquete do computador.

A coordenada vertical prevista é utilizada
como alvo para movimentar a raquete.

Quando a bola está indo para a esquerda,
o computador procura a região central.

A previsão não altera a posição real da bola.

O algoritmo utiliza operações matemáticas,
condicionais e estruturas de repetição.

Não depende de serviços externos nem de
modelos de aprendizado de máquina.

## 12. Velocidade progressiva

O intervalo inicial entre quadros depende
da dificuldade selecionada.

- Fácil: 110 ms.
- Normal: 80 ms.
- Difícil: 60 ms.
- Ultra Hard: 45 ms.
- Multiplayer: 80 ms.

A cada rebote consecutivo, o intervalo
é reduzido em 3 ms.

O intervalo mínimo é de 22 ms.

Quando ocorre um ponto, a sequência de
rebotes é reiniciada.

## 13. Interface gráfica em modo texto

A versão 2.0 utiliza:

- Raquetes sólidas e coloridas.
- Bola circular.
- Bordas contínuas.
- Linha central tracejada.
- Placar superior.
- Indicador de dificuldade.
- Contador de rebotes.
- Recorde de rebotes da partida.

O recorde permanece na memória durante
a partida, sem armazenamento permanente.

## 14. Controle da partida

Antes de iniciar, uma contagem regressiva
é apresentada aos jogadores.

A tecla P permite pausar e continuar.

A tecla Q encerra a partida e retorna ao menu.

O modo multiplayer permite controlar as
duas raquetes pelo mesmo teclado.

## 15. Testes

Foram implementados 22 casos de testes
automatizados:

- 11 testes de movimentação.
- 11 testes de física.

Os testes verificam limites, colisões,
pontuação, previsão de trajetória
e aceleração progressiva.

## 16. Considerações finais

A evolução do projeto manteve a biblioteca
bibtela, a matriz bidimensional e os conceitos
de programação estruturada.

A separação da física e do adversário em
módulos facilita a manutenção, a compreensão
e a realização de testes.
