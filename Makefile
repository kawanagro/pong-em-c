CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LIBS = -lncursesw

.PHONY: all clean test run debug

all: pong tstbibtela

pong: pong.c bibtela.h libbibtela.a
	$(CC) $(CFLAGS) pong.c -o pong -L. -lbibtela $(LIBS)

tstbibtela: tstbibtela.c bibtela.h libbibtela.a
	$(CC) $(CFLAGS) tstbibtela.c -o tstbibtela -L. -lbibtela $(LIBS)

libbibtela.a: bibtela.o
	ar rcs libbibtela.a bibtela.o

bibtela.o: bibtela.c bibtela.h
	$(CC) $(CFLAGS) -c bibtela.c -o bibtela.o

tests/test_movimentacao: tests/test_movimentacao.c libbibtela.a bibtela.h
	$(CC) $(CFLAGS) tests/test_movimentacao.c -o tests/test_movimentacao -L. -lbibtela $(LIBS)

test: tests/test_movimentacao
	./tests/test_movimentacao

run: pong
	./pong

debug:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -g -O0" all

clean:
	rm -f pong tstbibtela *.o *.a tests/test_movimentacao
