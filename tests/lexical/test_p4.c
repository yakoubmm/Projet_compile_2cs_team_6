/* ========================================================================
   test_p4.c -- tests de la construction par sous-ensembles

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personne 4

   Verifie construire_afd et l'affichage de la table de l'AFD.

   Compilation : make test_p4 depuis src/Lexical
   ======================================================================== */

#include <stdio.h>
#include "analyse.h"

/* =========================================
   PERSONNE 4 : TESTS DE LA CONSTRUCTION DE L'AFD
   Compilation : gcc afn.c afd.c test_p4.c -o test_p4
   Execution   : ./test_p4
   ========================================= */


/* =========================================
   1. Remise a zero de l'AFN
   ========================================= */

/* nb_etats et nb_trans sont globaux : on les remet a zero
   entre deux tests pour ne pas atteindre MAX_ETATS */
static void reset_afn(void)
{
    nb_trans = 0;
    nb_etats = 0;
}


/* =========================================
   2. Tests
   ========================================= */

int main(void)
{
    /* ---------- entier : c c* ---------- */
    printf("### entier : c c*\n");
    AFN c1 = symbole('c');
    AFN c2 = symbole('c');
    AFN e2 = etoile(c2);
    AFN entier = concat(c1, e2);
    afficher_afn(entier);
    construire_afd(entier);
    afficher_afd();

    /* ---------- affectation : := ---------- */
    reset_afn();
    printf("\n### affectation : :=\n");
    AFN d  = symbole(':');
    AFN eg = symbole('=');
    AFN aff = concat(d, eg);
    construire_afd(aff);
    afficher_afd();

    /* ---------- identificateur : l (l | c | _)* ---------- */
    reset_afn();
    printf("\n### identificateur : l (l|c|_)*\n");
    AFN l1 = symbole('l');
    AFN l2 = symbole('l');
    AFN c3 = symbole('c');
    AFN u  = symbole('_');
    AFN o1 = ou(c3, u);
    AFN o2 = ou(l2, o1);
    AFN s  = etoile(o2);
    AFN idf = concat(l1, s);
    construire_afd(idf);
    afficher_afd();

    /* ---------- reel : c c* . c c* ---------- */
    reset_afn();
    printf("\n### reel : c c* . c c*\n");
    AFN r1 = symbole('c');
    AFN r2 = symbole('c');
    AFN r2s = etoile(r2);
    AFN partie_ent = concat(r1, r2s);
    AFN pt = symbole('.');
    AFN r3 = symbole('c');
    AFN r4 = symbole('c');
    AFN r4s = etoile(r4);
    AFN partie_dec = concat(r3, r4s);
    AFN tmp = concat(partie_ent, pt);
    AFN reel = concat(tmp, partie_dec);
    construire_afd(reel);
    afficher_afd();

    /* ---------- intervalle : . . ---------- */
    reset_afn();
    printf("\n### intervalle : ..\n");
    AFN p1 = symbole('.');
    AFN p2 = symbole('.');
    AFN inter = concat(p1, p2);
    construire_afd(inter);
    afficher_afd();

    return 0;
}
