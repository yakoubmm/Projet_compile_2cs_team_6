BISON ?= bison
FLEX  ?= flex
CC    ?= gcc

CFLAGS ?= -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=

.PHONY: all clean test

all: analyseur

syntax.tab.c syntax.tab.h: syntax.y
	$(BISON) -Wall -Wcounterexamples -d -o syntax.tab.c syntax.y

lex.yy.c: lexic.l syntax.tab.h
	$(FLEX) -o lex.yy.c lexic.l

analyseur: syntax.tab.c syntax.tab.h lex.yy.c
	$(CC) $(CFLAGS) syntax.tab.c lex.yy.c -o analyseur $(LDFLAGS)

test: analyseur
	./analyseur exemple_complet.course
	./analyseur exemple_sous_ensemble.course

clean:
	rm -f analyseur syntax.tab.c syntax.tab.h lex.yy.c
