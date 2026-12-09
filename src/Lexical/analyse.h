/* ========================================================================
   analyse.h -- interface commune des modules de l'analyse lexicale manuelle

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personne 1

   Constantes, structures, alphabet abstrait a 12 classes et signatures
   partagees par afn.c, afd.c et main.c.
   ======================================================================== */

#ifndef ANALYSE_H
#define ANALYSE_H

/* =====================================================
   CONSTANTES GENERALES
   ===================================================== */

#define MAX_ETATS 200
#define MAX_TRANS 500

/* Alphabet abstrait utilise pour construire les automates :
   l : lettre
   c : chiffre
   _ . : = < > ! # : symboles eux-memes
   x : tout autre caractere sauf le saut de ligne
   n : saut de ligne (\n)
*/

#define ALPHABET "lc_.:=<>!#xn"
#define NB_CLASSES 12
#define EPSILON 'e'


/* =====================================================
   STRUCTURES DE L'AFN
   ===================================================== */

/* Une transition entre deux etats de l'AFN */
typedef struct {
    int de;
    char symbole;
    int vers;
} Transition;

/* Un AFN est identifie par son etat initial et son etat final */
typedef struct {
    int debut;
    int fin;
} AFN;


/* =====================================================
   VARIABLES GLOBALES DE L'AFN
   ===================================================== */

extern Transition trans[MAX_TRANS];

extern int nb_trans;
extern int nb_etats;


/* =====================================================
   PERSONNE 1 : GESTION DE L'AFN
   Fichier : afn.c
   ===================================================== */

/* Creer un nouvel etat et retourner son numero */
int nouvel_etat(void);

/* Ajouter une transition entre deux etats */
void ajouter(int de, char s, int vers);

/* Afficher les transitions d'un AFN */
void afficher_afn(AFN a);

/* Convertir un caractere reel en symbole de l'alphabet abstrait */
char classe(char ch);


/* =====================================================
   PERSONNE 2 : CONSTRUCTION DE THOMPSON
   Fichier : afn.c
   ===================================================== */

/* Construire un AFN pour un symbole */
AFN symbole(char s);

/* Concatenation de deux AFN */
AFN concat(AFN a, AFN b);

/* Union de deux AFN */
AFN ou(AFN a, AFN b);

/* Fermeture de Kleene (*) */
AFN etoile(AFN a);


/* =====================================================
   PERSONNE 3 : OPERATIONS SUR LES ENSEMBLES D'ETATS
   Fichier : afd.c
   ===================================================== */

/* Les ensembles d'etats sont representes par des tableaux
   de 0 et de 1 de taille MAX_ETATS.
   ens[i] = 1 signifie que l'etat i appartient a l'ensemble.
*/

/* Calculer la fermeture epsilon d'un ensemble d'etats */
void epsilon_fermeture(int ens[]);

/* Calculer les etats accessibles avec un symbole donne */
void transiter(int ens[], char s, int resultat[]);


/* =====================================================
   PERSONNE 4 : CONSTRUCTION DE L'AFD
   Fichier : afd.c
   ===================================================== */


/* Table de transition de l'AFD :
   NB_CLASSES (12) colonnes correspondant aux symboles de ALPHABET.
   -1 signifie qu'il n'existe pas de transition.
*/

extern int afd[MAX_ETATS][NB_CLASSES];

/* Indique si un etat de l'AFD est final */
extern int final_afd[MAX_ETATS];

/* Nombre total d'etats de l'AFD */
extern int nb_etats_afd;

/* Construire l'AFD a partir d'un AFN */
void construire_afd(AFN a);

/* Afficher la table de transition de l'AFD */
void afficher_afd(void);


/* =====================================================
   PERSONNE 5 : RECONNAISSANCE DES MOTS
   Fichier : main.c
   ===================================================== */

/* Retourne :
   1 si le mot est accepte
   0 si le mot est rejete
*/
int reconnaitre(char *mot);


#endif /* ANALYSE_H */
