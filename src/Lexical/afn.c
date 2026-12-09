/* ========================================================================
   afn.c -- stockage de l'AFN et construction de Thompson

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personnes 1 et 2

   Table des transitions, classement d'un caractere dans l'alphabet
   abstrait, et les quatre regles de Thompson : symbole, concatenation,
   union et fermeture de Kleene.

   Compilation : voir le Makefile de ce dossier
   ======================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include "analyse.h"

/* =========================================
   1. Stockage global de l'AFN
   ========================================= */

Transition trans[MAX_TRANS];

int nb_trans = 0;
int nb_etats = 0;


/* =========================================
   2. Creation d'un nouvel etat
   ========================================= */

int nouvel_etat(void)
{
    if (nb_etats >= MAX_ETATS)
    {
        fprintf(stderr, "Erreur : nombre maximal d'etats atteint.\n");
        exit(EXIT_FAILURE);
    }

    return nb_etats++;
}


/* =========================================
   3. Ajout d'une transition
   ========================================= */

void ajouter(int de, char s, int vers)
{
    int symbole_valide = (s == EPSILON);

    for (int i = 0; ALPHABET[i] != '\0'; i++)
    {
        if (s == ALPHABET[i])
        {
            symbole_valide = 1;
            break;
        }
    }

    if (!symbole_valide)
    {
        fprintf(stderr, "Erreur : symbole invalide.\n");
        exit(EXIT_FAILURE);
    }

    if (nb_trans >= MAX_TRANS)
    {
        fprintf(stderr, "Erreur : nombre maximal de transitions atteint.\n");
        exit(EXIT_FAILURE);
    }

    if (de < 0 || de >= nb_etats ||
        vers < 0 || vers >= nb_etats)
    {
        fprintf(stderr, "Erreur : etat invalide dans la transition.\n");
        exit(EXIT_FAILURE);
    }

    trans[nb_trans].de = de;
    trans[nb_trans].symbole = s;
    trans[nb_trans].vers = vers;

    nb_trans++;
}

/* =========================================
   4. Affichage de l'AFN
   ========================================= */

void afficher_afn(AFN a)
{
    int visites[MAX_ETATS] = {0};
    int file[MAX_ETATS];

    int debut_file = 0;
    int fin_file = 0;

    if (a.debut < 0 || a.debut >= nb_etats ||
        a.fin < 0 || a.fin >= nb_etats)
    {
        fprintf(stderr, "Erreur : AFN invalide.\n");
        return;
    }

    /* Commencer par l'etat initial */
    visites[a.debut] = 1;
    file[fin_file++] = a.debut;

    /* Rechercher tous les etats accessibles */
    while (debut_file < fin_file)
    {
        int etat = file[debut_file++];

        for (int i = 0; i < nb_trans; i++)
        {
            if (trans[i].de == etat)
            {
                int destination = trans[i].vers;

                if (!visites[destination])
                {
                    visites[destination] = 1;
                    file[fin_file++] = destination;
                }
            }
        }
    }
    if (!visites[a.fin])
{
    fprintf(stderr, "Attention : l'etat final n'est pas accessible.\n");
}
    printf("\n========== AFN ==========\n");

    printf("Etat initial : q%d\n", a.debut);
    printf("Etat final   : q%d\n", a.fin);

    printf("\nTransitions :\n");

    for (int i = 0; i < nb_trans; i++)
    {
        if (visites[trans[i].de])
        {
            if (trans[i].symbole == EPSILON)
            {
                printf("q%d --epsilon--> q%d\n",
                       trans[i].de,
                       trans[i].vers);
            }
            else
            {
                printf("q%d --%c--> q%d\n",
                       trans[i].de,
                       trans[i].symbole,
                       trans[i].vers);
            }
        }
    }

    printf("========================\n");
}


/* =========================================
   5. Classification des caracteres
   ========================================= */
char classe(char ch)
{
    if ((ch >= 'a' && ch <= 'z') ||
        (ch >= 'A' && ch <= 'Z'))
        return 'l';

    if (ch >= '0' && ch <= '9')
        return 'c';

    if (ch == '\n')
        return 'n';

    switch (ch)
    {
        case '_':
        case '.':
        case ':':
        case '=':
        case '<':
        case '>':
        case '!':
        case '#':
            return ch;

        default:
            return 'x';
    }
}

/* =========================================
   PERSONNE 2 : CONSTRUCTION DE THOMPSON
   ========================================= */

/* Regle de base : un AFN qui reconnait un seul symbole s

       debut --s--> fin
*/
AFN symbole(char s)
{
    AFN a;

    a.debut = nouvel_etat();
    a.fin = nouvel_etat();
    ajouter(a.debut, s, a.fin);

    return a;
}


/* Concatenation r1 . r2
   Comme dans le cours, l'etat final de a et l'etat initial de b
   deviennent un seul etat (F1I2).

       I1 --a--> F1I2 --b--> F2

   Pour cela, toutes les transitions qui partent de b.debut
   partent maintenant de a.fin. L'etat b.debut n'est plus utilise.
   (Thompson : aucune transition n'arrive sur b.debut.)
*/
AFN concat(AFN a, AFN b)
{
    AFN r;

    for (int i = 0; i < nb_trans; i++)
    {
        if (trans[i].de == b.debut)
            trans[i].de = a.fin;
    }

    r.debut = a.debut;
    r.fin = b.fin;

    return r;
}


/* Union r1 | r2

                 --e--> a --e--
               /                \
       debut                      fin
               \                /
                 --e--> b --e--
*/
AFN ou(AFN a, AFN b)
{
    AFN r;

    r.debut = nouvel_etat();
    r.fin = nouvel_etat();

    ajouter(r.debut, EPSILON, a.debut);
    ajouter(r.debut, EPSILON, b.debut);
    ajouter(a.fin, EPSILON, r.fin);
    ajouter(b.fin, EPSILON, r.fin);

    return r;
}


/* Etoile r*

       debut --e--> a.debut ... a.fin --e--> fin
         |            ^           |           ^
         |            +-----e-----+           |
         +------------------e-----------------+

   - a.fin --e--> a.debut : on peut repeter r
   - debut --e--> fin     : on peut ne rien lire (r zero fois)
*/
AFN etoile(AFN a)
{
    AFN r;

    r.debut = nouvel_etat();
    r.fin = nouvel_etat();

    ajouter(r.debut, EPSILON, a.debut);
    ajouter(a.fin, EPSILON, a.debut);
    ajouter(a.fin, EPSILON, r.fin);
    ajouter(r.debut, EPSILON, r.fin);

    return r;
}
