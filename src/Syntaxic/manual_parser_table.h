/* ========================================================================
   manual_parser_table.h -- tables ACTION et GOTO du sous-ensemble SLR(1)

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 2. analyse syntaxique (version manuelle en C)
   Auteur : personne 2 (fichier ENGENDRE par gen_table.py)

   NE PAS MODIFIER A LA MAIN. Pour changer ce fichier, modifier
   gen_table.py puis relancer    python gen_table.py
   ======================================================================== */

#ifndef MANUAL_PARSER_TABLE_H
#define MANUAL_PARSER_TABLE_H

#define NB_STATES      46
#define NB_TERMINALS   22   /* 21 terminaux + # */
#define NB_NONTERMS    10   /* sans S' */
#define NB_RULES       22

enum { ERR = 0, SHIFT, REDUCE, ACCEPT };

typedef struct { int action; int value; } ActionEntry;   /* value : etat (SHIFT) ou numero de regle (REDUCE) */

/* Colonnes de ACTION (indices des terminaux) */
enum {
    T_MC_COURSE = 0,
    T_IDF = 1,
    T_PVIRG = 2,
    T_MC_OTHERS = 3,
    T_MC_BEGIN = 4,
    T_MC_SECTION = 5,
    T_MC_MAIN = 6,
    T_MC_END = 7,
    T_POINT = 8,
    T_MC_INT = 9,
    T_MC_REAL = 10,
    T_VIRG = 11,
    T_AFFECT = 12,
    T_PLUS = 13,
    T_MOINS = 14,
    T_MULT = 15,
    T_DIV = 16,
    T_PAR_OUV = 17,
    T_PAR_FER = 18,
    T_CST_INT = 19,
    T_CST_REAL = 20,
    T_EOF = 21,
};

/* Colonnes de GOTO (indices des non-terminaux) */
enum {
    NT_P = 0,
    NT_LD = 1,
    NT_DEC = 2,
    NT_TYPE = 3,
    NT_LV = 4,
    NT_LI = 5,
    NT_AFF = 6,
    NT_E = 7,
    NT_T = 8,
    NT_F = 9,
};

extern const ActionEntry ACTION[NB_STATES][NB_TERMINALS];
extern const int GOTO[NB_STATES][NB_NONTERMS];
extern const int RULE_LHS[NB_RULES];   /* colonne GOTO du membre gauche (-1 pour la regle 0) */
extern const int RULE_LEN[NB_RULES];   /* longueur du membre droit : nombre de symboles a depiler */
extern const char *RULE_TEXT[NB_RULES];
extern const char *TERM_NAME[NB_TERMINALS];

/* Convertit un code de token du lexique (tokens.h) en colonne de ACTION.
   0 = fin de fichier ; renvoie -1 si le token n'appartient pas au sous-ensemble. */
int token_to_col(int token);

#endif
