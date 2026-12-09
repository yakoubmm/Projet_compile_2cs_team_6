/* ========================================================================
   test_lexique.c -- affichage des jetons rendus par le scanner Flex

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 2. analyse syntaxique
   Auteur : personne 1

   Appelle yylex en boucle et affiche le nom de chaque jeton, pour
   verifier que le scanner et tokens.h sont bien d'accord.

   Compilation : flex lexique.l puis gcc lex.yy.c test_lexique.c -o test_lexique
   ======================================================================== */

#include <stdio.h>
#include "tokens.h"

extern FILE *yyin;
extern char *yytext;
extern int nb_ligne;
extern int col_debut;
extern int nb_erreur;
extern char *nom_fichier;
int yylex();

YYSTYPE yylval;

/* le nom de chaque token, dans le meme ordre que tokens.h */
char *noms[] = {
    "MC_COURSE", "MC_MARKS", "MC_TPS", "MC_OTHERS", "MC_BEGIN", "MC_END",
    "MC_SECTION", "MC_MAIN", "MC_MARK", "MC_INT", "MC_REAL", "MC_BOOL", "MC_CONST",
    "MC_IF", "MC_THEN", "MC_ELSE", "MC_FOREACH", "MC_IN", "MC_DO",
    "MC_READ", "MC_WRITE", "MC_RUN", "MC_CLASSIFY", "MC_UNDER", "MC_FROM", "MC_OVER",
    "MC_AND", "MC_OR", "MC_NOT",
    "IDF", "CST_INT", "CST_REAL", "CST_BOOL", "CHAINE",
    "AFFECT", "PLUS", "MOINS", "MULT", "DIV", "MOD",
    "INF", "SUP", "INFEG", "SUPEG", "EGAL", "DIFF", "INTERVALLE",
    "PVIRG", "VIRG", "DEUXPTS", "PAR_OUV", "PAR_FER", "CRO_OUV", "CRO_FER", "POINT"
};

int main(int argc, char *argv[])
{
    int t;
    int nb = 0;

    if (argc > 1)
        nom_fichier = argv[1];

    yyin = fopen(nom_fichier, "r");
    if (yyin == NULL) {
        printf("fichier %s introuvable\n", nom_fichier);
        return 1;
    }

    t = yylex();
    while (t != 0) {
        printf("ligne %d, colonne %d : %s  %s\n", nb_ligne, col_debut, noms[t - 258], yytext);
        nb++;
        t = yylex();
    }

    printf("%d tokens, %d erreur(s) lexicale(s)\n", nb, nb_erreur);
    fclose(yyin);
    return 0;
}
