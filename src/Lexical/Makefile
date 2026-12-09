# Analyse lexicale manuelle en C : expression reguliere -> AFN -> AFD -> reconnaissance
#
#   make            construit ./analyse
#   make tests      construit et lance les quatre tests unitaires
#   make clean

# make predefinit CC = cc, et ?= ne l'ecrase donc pas. On ne remplace la
# valeur que si elle vient de ce defaut, pour que `make CC=clang` marche encore.
ifeq ($(origin CC), default)
CC = gcc
endif
CFLAGS  ?= -Wall -Wextra -std=c11 -I.
TESTDIR  = ../../tests/lexical

# `rm` n'existe pas dans le PATH de Windows : sans ce choix, `make clean`
# echouait sur "CreateProcess failed" en laissant tous les fichiers generes.
ifeq ($(OS),Windows_NT)
SUPPR = cmd /c del /q /f
else
SUPPR = rm -f
endif

MODULES  = afn.c afd.c

.PHONY: all tests clean

all: analyse

analyse: $(MODULES) main.c analyse.h
	$(CC) $(CFLAGS) $(MODULES) main.c -o analyse

# ---- tests unitaires, un par personne ----
test_p1:        afn.c $(TESTDIR)/test.c           ; $(CC) $(CFLAGS) $^ -o $@
test_thompson:  afn.c $(TESTDIR)/test_thompson.c  ; $(CC) $(CFLAGS) $^ -o $@
test_p3:        $(MODULES) $(TESTDIR)/test_p3.c   ; $(CC) $(CFLAGS) $^ -o $@
test_p4:        $(MODULES) $(TESTDIR)/test_p4.c   ; $(CC) $(CFLAGS) $^ -o $@

tests: test_p1 test_thompson test_p3 test_p4 analyse
	./test_p1
	./test_thompson
	./test_p3
	./test_p4
	./analyse

# Le `-` en tete laisse passer l'echec quand il n'y a rien a supprimer.
clean:
	-$(SUPPR) analyse test_p1 test_thompson test_p3 test_p4 *.o *.exe
