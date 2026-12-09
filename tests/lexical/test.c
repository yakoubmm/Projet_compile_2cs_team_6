/* ========================================================================
   test.c -- tests des fonctions de base de l'AFN

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personne 1

   Verifie nouvel_etat, ajouter, classe et l'affichage de l'AFN.

   Compilation : make test_p1 depuis src/Lexical
   ======================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "analyse.h"

/* =========================================
   TEST 1 : Fonction classe()
   ========================================= */

void tester_classe(void)
{
    printf("\n========== TEST classe() ==========\n");

    /* Lettres */
    assert(classe('a') == 'l');
    assert(classe('Z') == 'l');

    /* Chiffres */
    assert(classe('0') == 'c');
    assert(classe('9') == 'c');

    /* Symboles */
    assert(classe('_') == '_');
    assert(classe('.') == '.');
    assert(classe(':') == ':');
    assert(classe('=') == '=');
    assert(classe('<') == '<');
    assert(classe('>') == '>');
    assert(classe('!') == '!');
    assert(classe('#') == '#');

    /* Autres caracteres */
    assert(classe(' ') == 'x');
    assert(classe('\t') == 'x');
    assert(classe('@') == 'x');

    /* Retour a la ligne */
    assert(classe('\n') == 'n');

    printf("TEST classe() : REUSSI\n");
}


/* =========================================
   TEST 2 : Fonction nouvel_etat()
   ========================================= */

void tester_nouvel_etat(void)
{
    printf("\n========== TEST nouvel_etat() ==========\n");

    int q0 = nouvel_etat();
    int q1 = nouvel_etat();
    int q2 = nouvel_etat();

    assert(q0 == 0);
    assert(q1 == 1);
    assert(q2 == 2);

    assert(nb_etats == 3);

    printf("Etats crees : q%d, q%d, q%d\n", q0, q1, q2);
    printf("Nombre total d'etats : %d\n", nb_etats);

    printf("TEST nouvel_etat() : REUSSI\n");
}


/* =========================================
   TEST 3 : Fonction ajouter()
   ========================================= */

AFN tester_ajouter(void)
{
    printf("\n========== TEST ajouter() ==========\n");

    /*
       Construction d'un petit AFN :

       q0 --l--> q1 --epsilon--> q2 --c--> q3

       q4 est un etat inaccessible.
    */

    int q0 = nouvel_etat();
    int q1 = nouvel_etat();
    int q2 = nouvel_etat();
    int q3 = nouvel_etat();
    int q4 = nouvel_etat();

    ajouter(q0, 'l', q1);
    ajouter(q1, EPSILON, q2);
    ajouter(q2, 'c', q3);

    /* Transition depuis un etat inaccessible */
    ajouter(q4, 'x', q4);

    assert(nb_trans == 4);

    /* Verifier le stockage des transitions */
    assert(trans[0].de == q0);
    assert(trans[0].symbole == 'l');
    assert(trans[0].vers == q1);

    assert(trans[1].de == q1);
    assert(trans[1].symbole == EPSILON);
    assert(trans[1].vers == q2);

    assert(trans[2].de == q2);
    assert(trans[2].symbole == 'c');
    assert(trans[2].vers == q3);

    assert(trans[3].de == q4);
    assert(trans[3].symbole == 'x');
    assert(trans[3].vers == q4);

    printf("Nombre de transitions : %d\n", nb_trans);
    printf("Stockage des transitions verifie.\n");

    printf("TEST ajouter() : REUSSI\n");

    AFN a;
    a.debut = q0;
    a.fin = q3;

    return a;
}


/* =========================================
   TEST 4 : Fonction afficher_afn()
   ========================================= */

void tester_afficher_afn(AFN a)
{
    printf("\n========== TEST afficher_afn() ==========\n");

    printf("L'AFN suivant doit afficher uniquement les transitions\n");
    printf("accessibles depuis l'etat initial q%d.\n", a.debut);

    afficher_afn(a);
printf("\nVerifie que :\n");
printf("- q3 --l--> q4 est affiche.\n");
printf("- q4 --epsilon--> q5 est affiche.\n");
printf("- q5 --c--> q6 est affiche.\n");
printf("- q7 --x--> q7 n'est PAS affiche.\n");
    printf("\nTEST afficher_afn() : VERIFICATION VISUELLE\n");
}


/* =========================================
   TESTS DES CAS D'ERREUR
   ========================================= */

void tester_symbole_invalide(void)
{
    int q0 = nouvel_etat();
    int q1 = nouvel_etat();

    /* Doit afficher une erreur et terminer le programme */
    ajouter(q0, '?', q1);
}

void tester_etat_invalide(void)
{
    nouvel_etat();

    /* q1 n'existe pas */
    ajouter(0, 'l', 1);
}

void tester_depassement_etats(void)
{
    for (int i = 0; i <= MAX_ETATS; i++)
    {
        nouvel_etat();
    }
}

void tester_depassement_transitions(void)
{
    int q0 = nouvel_etat();
    int q1 = nouvel_etat();

    for (int i = 0; i <= MAX_TRANS; i++)
    {
        ajouter(q0, 'l', q1);
    }
}


/* =========================================
   MAIN
   ========================================= */

int main(int argc, char *argv[])
{
    /*
       Les tests d'erreur sont executes separement
       avec des arguments en ligne de commande.
    */

    if (argc == 2)
    {
        if (strcmp(argv[1], "--invalid-symbol") == 0)
            tester_symbole_invalide();

        else if (strcmp(argv[1], "--invalid-state") == 0)
            tester_etat_invalide();

        else if (strcmp(argv[1], "--overflow-states") == 0)
            tester_depassement_etats();

        else if (strcmp(argv[1], "--overflow-transitions") == 0)
            tester_depassement_transitions();

        else
            printf("Argument de test inconnu.\n");

        return 0;
    }

    printf("====================================\n");
    printf("       TESTS DE LA PERSONNE 1       \n");
    printf("====================================\n");

    tester_classe();
    tester_nouvel_etat();

    AFN a = tester_ajouter();

    tester_afficher_afn(a);

    printf("\n====================================\n");
    printf("       TESTS PRINCIPAUX TERMINES    \n");
    printf("====================================\n");

    return 0;
}
