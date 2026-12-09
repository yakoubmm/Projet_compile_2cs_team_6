/* Simulation de l'AFD du sous-ensemble lexical du langage course
   (idf, entier, reel, .., :=, operateurs de comparaison, commentaire)

   Compilation : gcc afd.c -o afd
   Execution   : ./afd test.txt                                        */
#include <stdio.h>
#include <string.h>

#define NB_ETATS   13
#define NB_CLASSES 12
#define ERR        -1

/* classes de caracteres (colonnes de la table) */
#define LETTRE   0
#define CHIFFRE  1
#define SOULIGNE 2
#define POINT    3
#define DEUXPTS  4
#define EGAL     5
#define INFSUP   6     /* < ou > */
#define EXCLAM   7
#define DIESE    8
#define BLANC    9
#define NL       10
#define AUTRE    11

/* table de transition : T[etat][classe] */
int T[NB_ETATS][NB_CLASSES];

/* final[e] = nom de l'entite reconnue dans l'etat e, ou NULL si e n'est pas final */
char *final[NB_ETATS] = {
    NULL,            /* q0  */
    "idf",           /* q1  */
    "entier",        /* q2  */
    NULL,            /* q3  */
    "reel",          /* q4  */
    NULL,            /* q5  */
    "intervalle",    /* q6  */
    NULL,            /* q7  */
    "affectation",   /* q8  */
    "comparaison",   /* q9  */
    "comparaison",   /* q10 */
    NULL,            /* q11 */
    "commentaire"    /* q12 */
};

int classe(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) return LETTRE;
    if (c >= '0' && c <= '9') return CHIFFRE;
    if (c == '_') return SOULIGNE;
    if (c == '.') return POINT;
    if (c == ':') return DEUXPTS;
    if (c == '=') return EGAL;
    if (c == '<' || c == '>') return INFSUP;
    if (c == '!') return EXCLAM;
    if (c == '#') return DIESE;
    if (c == ' ' || c == '\t' || c == '\r') return BLANC;
    if (c == '\n') return NL;
    return AUTRE;
}

void remplir_table()
{
    int e, c;
    for (e = 0; e < NB_ETATS; e++)
        for (c = 0; c < NB_CLASSES; c++)
            T[e][c] = ERR;

    T[0][LETTRE] = 1;   T[0][CHIFFRE] = 2;  T[0][POINT] = 5;
    T[0][DEUXPTS] = 7;  T[0][INFSUP] = 9;   T[0][EGAL] = 10;
    T[0][EXCLAM] = 11;  T[0][DIESE] = 12;

    T[1][LETTRE] = 1;   T[1][CHIFFRE] = 1;  T[1][SOULIGNE] = 1;
    T[2][CHIFFRE] = 2;  T[2][POINT] = 3;
    T[3][CHIFFRE] = 4;
    T[4][CHIFFRE] = 4;
    T[5][POINT] = 6;
    T[7][EGAL] = 8;
    T[9][EGAL] = 10;
    T[11][EGAL] = 10;

    for (c = 0; c < NB_CLASSES; c++)      /* commentaire : tout sauf \n */
        if (c != NL)
            T[12][c] = 12;
}

int main(int argc, char **argv)
{
    char texte[10000];
    int n, i, j, etat, dernier_final, fin_final, ligne = 1;
    FILE *f;

    if (argc < 2) { printf("usage : ./afd fichier\n"); return 1; }
    f = fopen(argv[1], "r");
    if (f == NULL) { printf("fichier introuvable\n"); return 1; }
    n = fread(texte, 1, sizeof(texte) - 1, f);
    texte[n] = '\0';
    fclose(f);

    remplir_table();

    i = 0;
    while (i < n) {
        /* on saute les blancs */
        if (classe(texte[i]) == BLANC) { i++; continue; }
        if (classe(texte[i]) == NL)    { i++; ligne++; continue; }

        /* on avance dans l'AFD le plus loin possible,
           en gardant le dernier etat final rencontre */
        etat = 0;
        dernier_final = ERR;
        fin_final = i;
        j = i;
        while (j < n && T[etat][classe(texte[j])] != ERR) {
            etat = T[etat][classe(texte[j])];
            j++;
            if (final[etat] != NULL) {
                dernier_final = etat;
                fin_final = j;
            }
        }

        if (dernier_final == ERR) {
            printf("ligne %d : erreur lexicale : %c\n", ligne, texte[i]);
            i++;
        } else {
            printf("%-12s : %.*s\n", final[dernier_final], fin_final - i, texte + i);
            i = fin_final;     /* on reprend juste apres le mot reconnu */
        }
    }
    return 0;
}
