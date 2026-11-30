
# Makefile do projeto Pong em C

CC = gcc
CFLAGS = -Wall -Wextra
LIBS = -lncursesw

.PHONY: all clean

# Compilar o projeto
all: pong tstbibtela

# Compilar o Pong
pong: pong.c bibtela.h libbibtela.a
	$(CC) $(CFLAGS) pong.c -o pong -L. -lbibtela $(LIBS)

# Compilar o programa de teste
tstbibtela: tstbibtela.c bibtela.h libbibtela.a
	$(CC) $(CFLAGS) tstbibtela.c -o tstbibtela -L. -lbibtela $(LIBS)

# Criar a biblioteca estatica
libbibtela.a: bibtela.o
	ar rcs libbibtela.a bibtela.o

# Compilar a biblioteca
bibtela.o: bibtela.c bibtela.h
	$(CC) $(CFLAGS) -c bibtela.c -o bibtela.o

# Remover arquivos compilados
clean:
	rm -f pong tstbibtela *.o *.a
