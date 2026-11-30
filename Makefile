CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LIBS = -lncursesw

MODULOS = src/fisica.c src/adversario.c
HEADERS = src/fisica.h src/adversario.h

.PHONY: all clean test run debug

all: pong tstbibtela

pong: pong.c $(MODULOS) $(HEADERS) libbibtela.a
	$(CC) $(CFLAGS) pong.c $(MODULOS) -o pong -L. -lbibtela $(LIBS)

tstbibtela: tstbibtela.c libbibtela.a
	$(CC) $(CFLAGS) tstbibtela.c -o tstbibtela -L. -lbibtela $(LIBS)

libbibtela.a: bibtela.o
	ar rcs libbibtela.a bibtela.o

bibtela.o: bibtela.c bibtela.h
	$(CC) $(CFLAGS) -c bibtela.c -o bibtela.o

tests/test_movimentacao: tests/test_movimentacao.c libbibtela.a
	$(CC) $(CFLAGS) $< -o $@ -L. -lbibtela $(LIBS)

tests/test_fisica: tests/test_fisica.c src/fisica.c src/fisica.h
	$(CC) $(CFLAGS) tests/test_fisica.c src/fisica.c -o $@

test: tests/test_movimentacao tests/test_fisica
	./tests/test_movimentacao
	./tests/test_fisica

run: pong
	./pong

debug:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -g -O0" all

clean:
	rm -f pong tstbibtela *.o *.a
	rm -f tests/test_movimentacao tests/test_fisica
