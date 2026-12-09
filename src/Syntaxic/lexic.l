%{
/* ========================================================================
   lexic.l -- scanner Flex pour l'analyseur Bison

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 2. analyse syntaxique
   Auteur : personne 1

   Memes expressions regulieres que lexique.l, mais chaque regle REND
   un jeton a yyparse au lieu de l'afficher.

   Tient aussi la position courante (nb_ligne, col_debut) pour que les
   messages d'erreur donnent la ligne et la colonne du mot fautif.

   Inclut syntax.tab.h, pas tokens.h : avec Bison, c'est l'en-tete
   engendre qui definit les jetons et YYSTYPE.

   Compilation : voir le Makefile, ou tests/syntaxique/build.ps1
   ======================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "syntax.tab.h"


int nb_ligne = 1;
int nb_col = 1;
int col_debut = 1;
int nb_erreur = 0;
char *nom_fichier = "<input>";

/* CORRECTIF 1 (personne 5) : position de la fin du dernier jeton reellement
   lu, hors sauts de ligne. Sert a signaler correctement une erreur situee en
   fin de fichier : yylex() renvoie 0 sans passer par YY_USER_ACTION, donc
   sans cela nb_ligne et col_debut gardent la position laissee par le dernier
   saut de ligne et designent une ligne qui n'existe pas. */
int eof_ligne = 1;
int eof_col = 1;

#define YY_USER_ACTION                                  \
    do {                                                \
        col_debut = nb_col;                             \
        nb_col += yyleng;                               \
        if (yyleng > 0 && yytext[0] != '\n') {          \
            eof_ligne = nb_ligne;                       \
            eof_col   = nb_col;                         \
        }                                               \
    } while (0);

static void erreur_lex(const char *message, const char *mot)
{
    fprintf(stderr,
            "File \"%s\", line %d, character %d: lexical error: %s: %s\n",
            nom_fichier, nb_ligne, col_debut, message, mot);
    nb_erreur++;
}
%}

/* noinput / nounput : on n'utilise pas ces deux fonctions, et sans ces options
   Flex les genere quand meme, ce qui provoque deux avertissements gcc. */
%option noyywrap noinput nounput

lettre          [a-zA-Z]
chiffre         [0-9]
idf             {lettre}({lettre}|{chiffre}|_)*
entier          {chiffre}+
reel            {chiffre}+"."{chiffre}+
chaine          \"[^"\n]*\"
chaine_ouverte  \"[^"\n]*

%%

[ \t\r]+        ;
\n              { nb_ligne++; nb_col = 1; }
"#".*           ;

                /* CORRECTIF 1 (personne 5) : avant de rendre la main a
                   l'analyseur syntaxique, on replace la position sur la fin
                   du dernier jeton lu, pour que yyerror signale la fin de
                   fichier au bon endroit. */
<<EOF>>         {
                    nb_ligne  = eof_ligne;
                    col_debut = eof_col;
                    yyterminate();
                }

"course"        return MC_COURSE;
"marks"         return MC_MARKS;
"tps"           return MC_TPS;
"others"        return MC_OTHERS;
"begin"         return MC_BEGIN;
"end"           return MC_END;
"section"       return MC_SECTION;
"main"          return MC_MAIN;
"mark"          return MC_MARK;
"int"           return MC_INT;
"real"          return MC_REAL;
"bool"          return MC_BOOL;
"const"         return MC_CONST;
"if"            return MC_IF;
"then"          return MC_THEN;
"else"          return MC_ELSE;
"foreach"       return MC_FOREACH;
"in"            return MC_IN;
"do"            return MC_DO;
"read"          return MC_READ;
"write"         return MC_WRITE;
"run"           return MC_RUN;
"classify"      return MC_CLASSIFY;
"under"         return MC_UNDER;
"from"          return MC_FROM;
"over"          return MC_OVER;
"and"           return MC_AND;
"or"            return MC_OR;
"not"           return MC_NOT;

"true"          { yylval.entier = 1; return CST_BOOL; }
"false"         { yylval.entier = 0; return CST_BOOL; }

{idf}           {
                    if (yyleng > 16)
                        erreur_lex("identificateur trop long", yytext);
                    yylval.chaine = strdup(yytext);
                    return IDF;
                }

{reel}          {
                    yylval.reel = atof(yytext);
                    return CST_REAL;
                }

{entier}        {
                    if (yyleng > 9 || atol(yytext) > 32767)
                        erreur_lex("entier trop grand", yytext);
                    yylval.entier = atoi(yytext);
                    return CST_INT;
                }

{chaine}        {
                    yylval.chaine = strdup(yytext);
                    return CHAINE;
                }

{chaine_ouverte} {
                    erreur_lex("chaine non fermee", yytext);
                    yylval.chaine = strdup(yytext);
                    return CHAINE;
                }

":="            return AFFECT;
"+"             return PLUS;
"-"             return MOINS;
"*"             return MULT;
"/"             return DIV;
"%"             return MOD;
"<="            return INFEG;
">="            return SUPEG;
"!="            return DIFF;
"<"             return INF;
">"             return SUP;
"="             return EGAL;
".."            return INTERVALLE;
";"             return PVIRG;
","             return VIRG;
":"             return DEUXPTS;
"("             return PAR_OUV;
")"             return PAR_FER;
"["             return CRO_OUV;
"]"             return CRO_FER;
"."             return POINT;

.               { erreur_lex("caractere inconnu", yytext); }

%%
