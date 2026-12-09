/* ========================================================================
   test_p3.c -- tests de la fermeture epsilon et de la transition

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personne 3

   Verifie epsilon_fermeture et transiter sur des AFN connus.

   Compilation : make test_p3 depuis src/Lexical
   ======================================================================== */

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "analyse.h"

/* Tests de la personne 3.
   Compilation : gcc afn.c afd.c test_p3.c -o test_p3
   Execution   : ./test_p3                                             */

static void vider(int ens[])
{
    for (int i = 0; i < MAX_ETATS; i++)
        ens[i] = 0;
}

static void afficher_ens(const char *nom, int ens[])
{
    printf("%s = {", nom);
    int premier = 1;
    for (int i = 0; i < nb_etats; i++)
    {
        if (ens[i])
        {
            printf("%sq%d", premier ? "" : ", ", i);
            premier = 0;
        }
    }
    printf("}\n");
}

/* verifie que ens contient exactement les etats listes (fin = -1) */
static void verifier(int ens[], int attendu[])
{
    int voulu[MAX_ETATS];
    vider(voulu);
    for (int i = 0; attendu[i] != -1; i++)
        voulu[attendu[i]] = 1;

    for (int i = 0; i < MAX_ETATS; i++)
        assert(ens[i] == voulu[i]);
}

int main(void)
{
    /* AFN de entier = c c* , meme construction que test_thompson.c
       q0 --c--> q1
       q1 --e--> q2 , q1 --e--> q5
       q2 --c--> q3
       q3 --e--> q2 , q3 --e--> q5      (q5 = etat final)            */
    AFN c1 = symbole('c');
    AFN c2 = symbole('c');
    AFN c2_etoile = etoile(c2);
    AFN entier = concat(c1, c2_etoile);
    afficher_afn(entier);

    int T[MAX_ETATS], U[MAX_ETATS];

    printf("\n===== epsilon_fermeture =====\n");

    vider(T); T[entier.debut] = 1;
    epsilon_fermeture(T);
    afficher_ens("eps-fermeture({q0})", T);
    verifier(T, (int[]){0, -1});

    vider(T); T[1] = 1;
    epsilon_fermeture(T);
    afficher_ens("eps-fermeture({q1})", T);
    verifier(T, (int[]){1, 2, 5, -1});

    vider(T); T[3] = 1;
    epsilon_fermeture(T);
    afficher_ens("eps-fermeture({q3})", T);
    verifier(T, (int[]){2, 3, 5, -1});

    /* ensemble vide : reste vide */
    vider(T);
    epsilon_fermeture(T);
    verifier(T, (int[]){-1});

    printf("\n===== transiter =====\n");

    vider(T); T[0] = 1;
    transiter(T, 'c', U);
    afficher_ens("transiter({q0}, c)", U);
    verifier(U, (int[]){1, -1});

    vider(T); T[1] = T[2] = T[5] = 1;
    transiter(T, 'c', U);
    afficher_ens("transiter({q1,q2,q5}, c)", U);
    verifier(U, (int[]){3, -1});

    /* symbole absent : resultat vide */
    transiter(T, 'l', U);
    afficher_ens("transiter({q1,q2,q5}, l)", U);
    verifier(U, (int[]){-1});

    /* transiter ne suit pas les epsilon-transitions */
    vider(T); T[1] = 1;
    transiter(T, EPSILON, U);
    verifier(U, (int[]){2, 5, -1});

    printf("\n===== sous-ensembles de l'AFD (a la main) =====\n");
    /* Un pas de la construction de sous-ensembles :
       eps-fermeture(transiter(T, a))                                 */
    vider(T); T[entier.debut] = 1;
    epsilon_fermeture(T);
    afficher_ens("A", T);

    int cur[MAX_ETATS];
    for (int pas = 0; pas < 3; pas++)
    {
        memcpy(cur, T, sizeof(cur));
        transiter(cur, 'c', U);
        epsilon_fermeture(U);
        char nom[20];
        sprintf(nom, "delta(S%d, c)", pas);
        afficher_ens(nom, U);
        memcpy(T, U, sizeof(T));
    }

    return 0;
}
