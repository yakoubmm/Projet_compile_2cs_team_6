/* ========================================================================
   test_thompson.c -- tests de la construction de Thompson

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personne 2

   Construit et affiche les AFN des six entites lexicales du
   sous-ensemble, pour verification a la main.

   Compilation : make test_thompson depuis src/Lexical
   ======================================================================== */

#include <stdio.h>
#include "analyse.h"

/* Tests de la personne 2 : construction de Thompson.
   Compilation : gcc afn.c test_thompson.c -o test_thompson
   Execution   : ./test_thompson

   Remarques :
   - On construit chaque morceau dans une variable, de gauche a droite.
     En C, l'ordre d'evaluation des arguments d'une fonction n'est pas
     fixe : concat(symbole('c'), symbole('d')) peut creer 'd' avant 'c',
     et les numeros des etats deviennent difficiles a suivre.
   - Un AFN ne peut etre utilise qu'une seule fois. Si un symbole apparait
     deux fois dans l'expression, on appelle symbole() deux fois.        */

int main(void)
{
    /* 1. entier = c c* */
    printf("\n##### entier = c c* #####");
    AFN c1 = symbole('c');
    AFN c2 = symbole('c');
    AFN c2_etoile = etoile(c2);
    AFN entier = concat(c1, c2_etoile);
    afficher_afn(entier);

    /* 2. identificateur = l (l | c | _)* */
    printf("\n##### identificateur = l (l | c | _)* #####");
    AFN l1 = symbole('l');
    AFN l2 = symbole('l');
    AFN c3 = symbole('c');
    AFN soul = symbole('_');
    AFN choix = ou(l2, ou(c3, soul));
    AFN choix_etoile = etoile(choix);
    AFN idf = concat(l1, choix_etoile);
    afficher_afn(idf);

    /* 3. reel = c c* . c c* */
    printf("\n##### reel = c c* . c c* #####");
    AFN r1 = symbole('c');
    AFN r2 = etoile(symbole('c'));
    AFN point = symbole('.');
    AFN r3 = symbole('c');
    AFN r4 = etoile(symbole('c'));
    AFN reel = concat(concat(concat(concat(r1, r2), point), r3), r4);
    afficher_afn(reel);

    /* 4. affectation = : = */
    printf("\n##### affectation = : = #####");
    AFN deux_pts = symbole(':');
    AFN egal = symbole('=');
    AFN affect = concat(deux_pts, egal);
    afficher_afn(affect);

    /* 5. intervalle = . . */
    printf("\n##### intervalle = . . #####");
    AFN p1 = symbole('.');
    AFN p2 = symbole('.');
    AFN inter = concat(p1, p2);
    afficher_afn(inter);

    printf("\nNombre total d'etats crees : %d\n", nb_etats);
    printf("Nombre total de transitions : %d\n", nb_trans);
    return 0;
}
