%{
/* ========================================================================
   syntax.y -- grammaire Bison du langage course

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 2. analyse syntaxique
   Auteur : personne 4

   Grammaire complete : structure du programme, blocs de declaration,
   sections, instructions, classify et expressions, avec les priorites
   et les associativites des operateurs.

   Verifie : LALR(1) sans aucun conflit shift/reduce ni reduce/reduce.

   Cet analyseur ne fait que de la reconnaissance syntaxique : les
   regles n'ont pas encore d'action semantique.

   Compilation : voir le Makefile, ou tests/syntaxique/build.ps1
   ======================================================================== */

#include <stdio.h>
#include <stdlib.h>

/* Implemented in lexic.l */
extern FILE *yyin;
extern int nb_ligne;
extern int col_debut;
extern char *nom_fichier;

/* CORRECTIF 3 (personne 5) : compteur d'erreurs lexicales tenu par lexic.l.
   Il doit entrer dans le verdict final, sinon un programme plein d'erreurs
   lexicales mais de structure correcte est annonce comme accepte. */
extern int nb_erreur;

/* CORRECTIF 2 (personne 5) : avec la reprise sur erreur, yyparse() peut
   renvoyer 0 alors que des erreurs ont ete signalees puis rattrapees.
   On compte donc les erreurs de syntaxe nous-memes. */
int nb_erreur_syntaxe = 0;

int yylex(void);
void yyerror(const char *message);
%}

/*
 * Bison is the source of truth for YYSTYPE and token declarations.
 * lexic.l must include "syntax.tab.h", not tokens.h.
 */
%union {
    int entier;
    double reel;
    char *chaine;
}

/* Keywords: numeric values kept compatible with Person 1's tokens.h. */
%token MC_COURSE   258
%token MC_MARKS    259
%token MC_TPS      260
%token MC_OTHERS   261
%token MC_BEGIN    262
%token MC_END      263
%token MC_SECTION  264
%token MC_MAIN     265
%token MC_MARK     266
%token MC_INT      267
%token MC_REAL     268
%token MC_BOOL     269
%token MC_CONST    270
%token MC_IF       271
%token MC_THEN     272
%token MC_ELSE     273
%token MC_FOREACH  274
%token MC_IN       275
%token MC_DO       276
%token MC_READ     277
%token MC_WRITE    278
%token MC_RUN      279
%token MC_CLASSIFY 280
%token MC_UNDER    281
%token MC_FROM     282
%token MC_OVER     283
%token MC_AND      284
%token MC_OR       285
%token MC_NOT      286

/* Identifiers and literals */
%token <chaine> IDF       287
%token <entier> CST_INT   288
%token <reel>   CST_REAL  289
%token <entier> CST_BOOL  290
%token <chaine> CHAINE    291

/* Operators */
%token AFFECT      292
%token PLUS        293
%token MOINS       294
%token MULT        295
%token DIV         296
%token MOD         297
%token INF         298
%token SUP         299
%token INFEG       300
%token SUPEG       301
%token EGAL        302
%token DIFF        303
%token INTERVALLE  304

/* Separators */
%token PVIRG       305
%token VIRG        306
%token DEUXPTS     307
%token PAR_OUV     308
%token PAR_FER     309
%token CRO_OUV     310
%token CRO_FER     311
%token POINT       312

/* Lowest precedence first; the last declaration is the strongest. */
%left MC_OR
%left MC_AND
%nonassoc INF SUP INFEG SUPEG EGAL DIFF
%left PLUS MOINS
%left MULT DIV MOD
%precedence MC_NOT UMOINS


%start programme
%define parse.error detailed

%%

/* ======================== Program structure ======================== */

programme
    : MC_COURSE IDF PVIRG declarations MC_BEGIN
      liste_sections section_main MC_END POINT
    ;

liste_sections
    : %empty
    | liste_sections section
    ;

section
    : MC_SECTION IDF liste_instr MC_END
    ;

section_main
    : MC_SECTION MC_MAIN liste_instr MC_END
    ;

/* ============================ Declarations ========================= */

/* At least one block; the allowed order is marks, tps, others. */
declarations
    : bloc_marks opt_tps opt_others
    | bloc_tps opt_others
    | bloc_others
    ;

opt_tps
    : %empty
    | bloc_tps
    ;

opt_others
    : %empty
    | bloc_others
    ;

bloc_marks
    : MC_MARKS liste_declarations
    ;

bloc_tps
    : MC_TPS liste_declarations
    ;

bloc_others
    : MC_OTHERS liste_declarations
    ;

liste_declarations
    : declaration
    | liste_declarations declaration
    ;

declaration
    : type liste_var PVIRG
    | MC_CONST type IDF EGAL constante PVIRG
    /* CORRECTIF 2 (personne 5) : meme reprise dans les blocs de declaration. */
    | error PVIRG
    ;

type
    : MC_INT
    | MC_REAL
    | MC_MARK
    | MC_BOOL
    ;

liste_var
    : var_decl
    | liste_var VIRG var_decl
    ;

var_decl
    : IDF
    | IDF CRO_OUV CST_INT CRO_FER
    ;

constante
    : CST_INT
    | CST_REAL
    | CST_BOOL
    | MOINS CST_INT
    | MOINS CST_REAL
    ;

/* ============================== Sections =========================== */

/* ============================== Instructions ======================= */

liste_instr
    : instr
    | liste_instr instr
    ;

instr
    : affectation
    | condition
    | boucle
    | lecture
    | ecriture
    | appel
    | classement
    /* CORRECTIF 2 (personne 5) : reprise sur erreur. On jette les jetons
       jusqu'au prochain ';' et on repart, ce qui permet de signaler
       plusieurs erreurs en une seule execution au lieu de s'arreter a
       la premiere. */
    | error PVIRG
    ;

affectation
    : variable AFFECT expr PVIRG
    ;

variable
    : IDF
    | IDF CRO_OUV expr CRO_FER
    ;

condition
    : MC_IF expr MC_THEN liste_instr MC_END
    | MC_IF expr MC_THEN liste_instr MC_ELSE liste_instr MC_END
    ;

boucle
    : MC_FOREACH IDF MC_IN expr INTERVALLE expr
      MC_DO liste_instr MC_END
    ;

lecture
    : MC_READ PAR_OUV variable PAR_FER PVIRG
    ;

ecriture
    : MC_WRITE PAR_OUV liste_elements PAR_FER PVIRG
    ;

liste_elements
    : element
    | liste_elements VIRG element
    ;

element
    : expr
    | CHAINE
    ;

appel
    : MC_RUN IDF PVIRG
    ;

/* ============================ classify ============================== */

classement
    : MC_CLASSIFY expr cas_under liste_from cas_over MC_END
    ;

cas_under
    : %empty
    | MC_UNDER DEUXPTS liste_instr
    ;

liste_from
    : cas_from
    | liste_from cas_from
    ;

cas_from
    : MC_FROM seuil DEUXPTS liste_instr
    ;

cas_over
    : %empty
    | MC_OVER seuil DEUXPTS liste_instr
    ;

seuil
    : CST_INT
    | CST_REAL
    | MOINS CST_INT
    | MOINS CST_REAL
    ;

/* ============================== Expressions ======================== */

expr
    : expr MC_OR expr
    | expr MC_AND expr
    | expr INF expr
    | expr SUP expr
    | expr INFEG expr
    | expr SUPEG expr
    | expr EGAL expr
    | expr DIFF expr
    | expr PLUS expr
    | expr MOINS expr
    | expr MULT expr
    | expr DIV expr
    | expr MOD expr
    | MOINS expr %prec UMOINS
    | MC_NOT expr
    | PAR_OUV expr PAR_FER
    | variable
    | CST_INT
    | CST_REAL
    | CST_BOOL
    ;

%%

void yyerror(const char *message)
{
    nb_erreur_syntaxe++;

    /* CORRECTIF 4 (personne 5) : %define parse.error detailed fait deja
       commencer le message de Bison par "syntax error, unexpected ...".
       L'ancienne chaine ajoutait un second "syntax error:", le texte
       s'affichait donc en double. Le format impose par l'enonce
       (File "...", line N, character C: syntax error) reste respecte. */
    fprintf(stderr,
            "File \"%s\", line %d, character %d: %s\n",
            nom_fichier ? nom_fichier : "<input>",
            nb_ligne,
            col_debut,
            message);
}

/*
 * Small standalone driver.
 * If the team later adds a separate main.c, remove this main and link
 * that driver instead. Person 5 can extend yyerror() for richer recovery.
 */
int main(int argc, char **argv)
{
    int parse_result;

    /* CORRECTIF 5 (personne 5) : le verdict part sur stdout et les
       diagnostics sur stderr. Sous Windows, les deux flux sont bufferises
       quand la sortie est redirigee vers un fichier, et ils sont vides a la
       fin dans un ordre qui place le verdict AVANT les erreurs qu'il resume.
       On supprime la bufferisation des deux pour garder l'ordre reel. */
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [source-file]\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        nom_fichier = argv[1];
    }

    yyin = fopen(nom_fichier, "r");
    if (yyin == NULL) {
        perror(nom_fichier);
        return EXIT_FAILURE;
    }

    parse_result = yyparse();
    fclose(yyin);

    /* CORRECTIF 3 (personne 5) : le verdict tient compte des erreurs
       lexicales ET des erreurs de syntaxe rattrapees par la reprise. */
    if (parse_result == 0 && nb_erreur == 0 && nb_erreur_syntaxe == 0) {
        printf("Syntax analysis successful: program accepted.\n");
        return EXIT_SUCCESS;
    }

    printf("Syntax analysis failed: program rejected: "
           "%d lexical error(s), %d syntax error(s).\n",
           nb_erreur, nb_erreur_syntaxe);
    return EXIT_FAILURE;
}
