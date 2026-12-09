# Analyse syntaxique : scanner Flex + analyseur Bison (langage complet)
#
#   make              construit ./analyseur (scanner lexic.l + grammaire syntax.y)
#   make test         lance l'analyseur sur les programmes d'exemple
#   make test_lexique  construit le scanner autonome lexique.l + son pilote
#   make clean
#
# Sous Windows, flex et bison ne sont pas installes sous ces noms : c'est
# win_flex_bison qui fournit win_bison.exe / win_flex.exe. On les detecte a
# l'emplacement que build.ps1 utilise deja, sinon `make` echouerait sur un
# "CreateProcess failed" incomprehensible. Surchargeable :
#   make BISON=D:/wfb/win_bison.exe FLEX=D:/wfb/win_flex.exe
WFB ?= C:/winflexbison

ifneq ($(wildcard $(WFB)/win_bison.exe),)
BISON ?= $(WFB)/win_bison.exe
FLEX  ?= $(WFB)/win_flex.exe
else
BISON ?= bison
FLEX  ?= flex
endif
# make predefinit CC = cc, et ?= ne l'ecrase donc pas. On ne remplace la
# valeur que si elle vient de ce defaut, pour que `make CC=clang` marche encore.
ifeq ($(origin CC), default)
CC = gcc
endif

CFLAGS  ?= -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=

# `rm` n'existe pas dans le PATH de Windows : sans ce choix, `make clean`
# echouait sur "CreateProcess failed" en laissant tous les fichiers generes.
ifeq ($(OS),Windows_NT)
SUPPR = cmd /c del /q /f
else
SUPPR = rm -f
endif

PROGS   = ../../tests/programmes
TESTDIR = ../../tests/lexical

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

# ---- scanner autonome (personne 1) ----
# lexique.l rend les memes jetons que lexic.l, mais contre tokens.h et non
# contre syntax.tab.h : il sert sans Bison. La marche a suivre n'etait donnee
# qu'en commentaire dans le pilote, donc le test n'etait jamais lance.
# Nom de sortie distinct pour ne pas ecraser le lex.yy.c de l'analyseur.
lex_lexique.c: lexique.l
	$(FLEX) -o lex_lexique.c lexique.l

test_lexique: lex_lexique.c $(TESTDIR)/test_lexique.c tokens.h
	$(CC) $(CFLAGS) -I. lex_lexique.c $(TESTDIR)/test_lexique.c -o test_lexique

# Le `-` en tete laisse passer l'echec quand il n'y a rien a supprimer.
clean:
	-$(SUPPR) analyseur analyseur.exe syntax.tab.c syntax.tab.h lex.yy.c lex_lexique.c test_lexique test_lexique.exe *.o *.exe
