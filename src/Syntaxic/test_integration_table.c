/* ========================================================================
   test_integration_table.c -- pilote d'essai de la table SLR(1)

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 2. analyse syntaxique (version manuelle en C)
   Auteur : personne 3

   Boucle d'analyse ascendante minimale : empiler, decaler, reduire,
   accepter. Sert a verifier la table engendree par gen_table.py.

   Ce n'est pas encore le module manual_parser.c demande par le plan de
   travail : il n'y a ni trace des reductions ni reprise sur erreur.

   Compilation : gcc test_integration_table.c manual_parser_table.c lex.yy.c -o essai_table
   ======================================================================== */

#include <stdio.h>
#include "tokens.h"
#include "manual_parser_table.h"
YYSTYPE yylval;
extern FILE *yyin; extern int yylex(void);
extern int nb_ligne, col_debut, nb_erreur; extern char *nom_fichier;
int main(int argc,char**argv){
  yyin=fopen(argv[1],"r"); nom_fichier=argv[1];
  int st[1000],top=0; st[0]=0;
  int tok=yylex();
  for(;;){
    int col=token_to_col(tok);
    ActionEntry a = col<0 ? (ActionEntry){ERR,0} : ACTION[st[top]][col];
    if(a.action==SHIFT){st[++top]=a.value;tok=yylex();}
    else if(a.action==REDUCE){top-=RULE_LEN[a.value];st[top+1]=GOTO[st[top]][RULE_LHS[a.value]];top++;}
    else if(a.action==ACCEPT){printf("syntaxe correcte\n");return 0;}
    else {printf("File \"%s\", line %d, character %d: syntax error\n",nom_fichier,nb_ligne,col_debut);return 1;}
  }}
