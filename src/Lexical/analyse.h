#ifndef ANALYSE_H
#define ANALYSE_H

/* =====================================================
   CONSTANTES GENERALES
   ===================================================== */

#define MAX_ETATS 200
#define MAX_TRANS 500

/* Alphabet abstrait utilisé pour construire les automates :
   l : lettre
   c : chiffre
   _ . : = < > ! # : symboles eux-mêmes
   x : tout autre caractère sauf le saut de ligne
   n : saut de ligne (\n)
*/

#define ALPHABET "lc_.:=<>!#xn"
#define NB_CLASSES 12
#define EPSILON 'e'


/* =====================================================
   STRUCTURES DE L'AFN
   ===================================================== */

/* Une transition entre deux états de l'AFN */
typedef struct {
    int de;
    char symbole;
    int vers;
} Transition;

/* Un AFN est identifié par son état initial et son état final */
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

/* Créer un nouvel état et retourner son numéro */
int nouvel_etat(void);

/* Ajouter une transition entre deux états */
void ajouter(int de, char s, int vers);

/* Afficher les transitions d'un AFN */
void afficher_afn(AFN a);

/* Convertir un caractère réel en symbole de l'alphabet abstrait */
char classe(char ch);


/* =====================================================
   PERSONNE 2 : CONSTRUCTION DE THOMPSON
   Fichier : afn.c
   ===================================================== */

/* Construire un AFN pour un symbole */
AFN symbole(char s);

/* Concaténation de deux AFN */
AFN concat(AFN a, AFN b);

/* Union de deux AFN */
AFN ou(AFN a, AFN b);

/* Fermeture de Kleene (*) */
AFN etoile(AFN a);


/* =====================================================
   PERSONNE 3 : OPERATIONS SUR LES ENSEMBLES D'ETATS
   Fichier : afd.c
   ===================================================== */

/* Les ensembles d'états sont représentés par des tableaux
   de 0 et de 1 de taille MAX_ETATS.
   ens[i] = 1 signifie que l'état i appartient à l'ensemble.
*/

/* Calculer la fermeture epsilon d'un ensemble d'états */
void epsilon_fermeture(int ens[]);

/* Calculer les états accessibles avec un symbole donné */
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

/* Indique si un état de l'AFD est final */
extern int final_afd[MAX_ETATS];

/* Nombre total d'états de l'AFD */
extern int nb_etats_afd;

/* Construire l'AFD à partir d'un AFN */
void construire_afd(AFN a);

/* Afficher la table de transition de l'AFD */
void afficher_afd(void);


/* =====================================================
   PERSONNE 5 : RECONNAISSANCE DES MOTS
   Fichier : main.c
   ===================================================== */

/* Retourne :
   1 si le mot est accepté
   0 si le mot est rejeté
*/
int reconnaitre(char *mot);


#endif /* ANALYSE_H */