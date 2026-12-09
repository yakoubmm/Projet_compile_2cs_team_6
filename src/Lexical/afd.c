/* ========================================================================
   afd.c -- passage de l'AFN a l'AFD

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personnes 3 et 4

   Fermeture epsilon, transition sur un symbole, puis construction de
   l'AFD par sous-ensembles. L'AFD obtenu est correct mais pas minimal :
   la minimisation n'est pas faite.

   Compilation : voir le Makefile de ce dossier
   ======================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "analyse.h"

/* =========================================================
   PERSONNE 3 : OPERATIONS SUR LES ENSEMBLES D'ETATS
   Un ensemble d'etats est un tableau de 0/1 de taille MAX_ETATS :
   ens[i] = 1  <=>  l'etat i appartient a l'ensemble.
   ========================================================= */


/* epsilon-fermeture(T) : ensemble des etats de l'AFN accessibles depuis
   un etat de T par des epsilon-transitions (T inclus).
   Algorithme du cours : on empile les etats de T, puis on depile un
   etat t et, pour chaque epsilon-transition t -> u avec u pas encore
   dans la fermeture, on ajoute u et on l'empile.

   Le tableau ens est modifie sur place : en entree T, en sortie
   epsilon-fermeture(T). */
void epsilon_fermeture(int ens[])
{
    int pile[MAX_ETATS];
    int sommet = 0;

    /* 1. empiler tous les etats de T */
    for (int e = 0; e < nb_etats; e++)
    {
        if (ens[e])
            pile[sommet++] = e;
    }

    /* 2. tant que la pile n'est pas vide */
    while (sommet > 0)
    {
        int t = pile[--sommet];

        for (int i = 0; i < nb_trans; i++)
        {
            if (trans[i].de == t && trans[i].symbole == EPSILON)
            {
                int u = trans[i].vers;

                if (!ens[u])
                {
                    ens[u] = 1;
                    pile[sommet++] = u;
                }
            }
        }
    }
}


/* transiter(T, a) : ensemble des etats de l'AFN vers lesquels il existe
   une transition sur le symbole a, a partir d'un etat de T.
   On ne prend PAS la fermeture ici : c'est construire_afd (personne 4)
   qui appelle epsilon_fermeture sur le resultat.

   ens et resultat doivent etre deux tableaux differents. */
void transiter(int ens[], char s, int resultat[])
{
    for (int e = 0; e < MAX_ETATS; e++)
        resultat[e] = 0;

    for (int i = 0; i < nb_trans; i++)
    {
        if (ens[trans[i].de] && trans[i].symbole == s)
            resultat[trans[i].vers] = 1;
    }
}


/* =========================================
   PERSONNE 4 : CONSTRUCTION DE L'AFD
   Construction des sous-ensembles :
   chaque etat de l'AFD est un ensemble d'etats
   de l'AFN (tableau de 0/1 de taille MAX_ETATS).
   ========================================= */


/* =========================================
   1. Stockage global de l'AFD
   ========================================= */

/* Tables declarees extern dans analyse.h */
int afd[MAX_ETATS][NB_CLASSES];   /* -1 = pas de transition */
int final_afd[MAX_ETATS];         /* 1 = etat final */
int nb_etats_afd = 0;

/* ensembles[k] = ensemble d'etats de l'AFN qui correspond
   a l'etat k de l'AFD */
static int ensembles[MAX_ETATS][MAX_ETATS];

/* marque[k] = 1 si les transitions de l'etat k sont deja calculees */
static int marque[MAX_ETATS];


/* =========================================
   2. Fonctions auxiliaires sur les ensembles
   ========================================= */

/* Rend 1 si l'ensemble est vide, 0 sinon */
static int ensemble_vide(int ens[])
{
    for (int i = 0; i < MAX_ETATS; i++)
        if (ens[i]) return 0;
    return 1;
}

/* Rend l'indice de ens dans ensembles, ou -1 s'il n'existe pas encore */
static int chercher_ensemble(int ens[])
{
    for (int i = 0; i < nb_etats_afd; i++)
        if (memcmp(ensembles[i], ens, sizeof(int) * MAX_ETATS) == 0)
            return i;
    return -1;
}

/* Ajoute un nouvel etat a l'AFD (non marque) et rend son indice.
   Il est final si l'ensemble contient l'etat final de l'AFN. */
static int ajouter_ensemble(int ens[], AFN a)
{
    if (nb_etats_afd >= MAX_ETATS) {
        fprintf(stderr, "Erreur : nombre maximal d'etats de l'AFD atteint.\n");
        exit(EXIT_FAILURE);
    }

    int k = nb_etats_afd++;
    memcpy(ensembles[k], ens, sizeof(int) * MAX_ETATS);
    marque[k] = 0;
    final_afd[k] = ens[a.fin];
    for (int j = 0; j < NB_CLASSES; j++)
        afd[k][j] = -1;
    return k;
}


/* =========================================
   3. Construction des sous-ensembles
   ========================================= */

/* - etat initial = epsilon-fermeture({a.debut})
   - pour chaque etat non marque S et chaque symbole s :
         T = epsilon-fermeture(transiter(S, s))
         si T est non vide : on l'ajoute s'il est nouveau
         et on pose afd[S][s] = T */
void construire_afd(AFN a)
{
    int depart[MAX_ETATS];
    int res[MAX_ETATS];

    nb_etats_afd = 0;

    /* Etat initial de l'AFD */
    memset(depart, 0, sizeof(depart));
    depart[a.debut] = 1;
    epsilon_fermeture(depart);
    ajouter_ensemble(depart, a);

    /* Tant qu'il existe un etat non marque */
    for (int i = 0; i < nb_etats_afd; i++) {
        if (marque[i]) continue;
        marque[i] = 1;

        for (int j = 0; ALPHABET[j] != '\0'; j++) {
            transiter(ensembles[i], ALPHABET[j], res);
            epsilon_fermeture(res);

            if (ensemble_vide(res)) continue;   /* afd[i][j] reste -1 */

            int k = chercher_ensemble(res);
            if (k == -1) k = ajouter_ensemble(res, a);
            afd[i][j] = k;
        }
    }
}


/* =========================================
   4. Affichage de l'AFD
   ========================================= */

void afficher_afd(void)
{
    printf("\n========== AFD ==========\n");
    printf("Nombre d'etats : %d\n", nb_etats_afd);
    printf("(-> = initial, * = final)\n\n");

    printf("        ");
    for (int j = 0; ALPHABET[j] != '\0'; j++)
        printf("%3c ", ALPHABET[j]);
    printf("\n");

    for (int i = 0; i < nb_etats_afd; i++) {
        printf("%s%s%-3d ", i == 0 ? "->" : "  ", final_afd[i] ? "*" : " ", i);
        for (int j = 0; ALPHABET[j] != '\0'; j++) {
            if (afd[i][j] == -1) printf("  - ");
            else                 printf("%3d ", afd[i][j]);
        }
        printf("\n");
    }
    printf("=========================\n");
}
