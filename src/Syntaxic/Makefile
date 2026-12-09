# Analyse syntaxique : scanner Flex + analyseur Bison (langage complet)
#
#   make            construit ./analyseur
#   make test       lance l'analyseur sur les programmes d'exemple
#   make clean
#
# Sous Windows, flex et bison ne sont en general pas installes : utiliser
# ../../tests/syntaxique/build.ps1 (win_flex_bison) a la place.

BISON ?= bison
FLEX  ?= flex
# make predefinit CC = cc, et ?= ne l'ecrase donc pas. On ne remplace la
# valeur que si elle vient de ce defaut, pour que `make CC=clang` marche encore.
ifeq ($(origin CC), default)
CC = gcc
endif

CFLAGS  ?= -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=

PROGS = ../../tests/programmes

.PHONY: all test clean

all: analyseur

syntax.tab.c syntax.tab.h: syntax.y
	$(BISON) -Wall -Wcounterexamples -d -o syntax.tab.c syntax.y

lex.yy.c: lexic.l syntax.tab.h
	$(FLEX) -o lex.yy.c lexic.l

analyseur: syntax.tab.c syntax.tab.h lex.yy.c
	$(CC) $(CFLAGS) syntax.tab.c lex.yy.c -o analyseur $(LDFLAGS)

# corrige : les programmes d'exemple sont dans tests/programmes/
test: analyseur
	./analyseur $(PROGS)/exemple_complet.course
	./analyseur $(PROGS)/exemple_sous_ensemble.course

clean:
	rm -f analyseur syntax.tab.c syntax.tab.h lex.yy.c *.o *.exe
