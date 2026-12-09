/* ========================================================================
   manual_parser_table.c -- contenu des tables ACTION et GOTO

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 2. analyse syntaxique (version manuelle en C)
   Auteur : personne 2 (fichier ENGENDRE par gen_table.py)

   NE PAS MODIFIER A LA MAIN. Pour changer ce fichier, modifier
   gen_table.py puis relancer    python gen_table.py
   ======================================================================== */

#include "manual_parser_table.h"
#include "tokens.h"

const ActionEntry ACTION[NB_STATES][NB_TERMINALS] = {
    {{SHIFT,2},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 0 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ACCEPT,0}},  /* 1 */
    {{ERR,0},{SHIFT,3},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 2 */
    {{ERR,0},{ERR,0},{SHIFT,4},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 3 */
    {{ERR,0},{ERR,0},{ERR,0},{SHIFT,5},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 4 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,9},{SHIFT,10},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 5 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,12},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,9},{SHIFT,10},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 6 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,3},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,3},{REDUCE,3},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 7 */
    {{ERR,0},{SHIFT,14},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 8 */
    {{ERR,0},{REDUCE,5},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 9 */
    {{ERR,0},{REDUCE,6},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 10 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,2},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,2},{REDUCE,2},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 11 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,15},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 12 */
    {{ERR,0},{ERR,0},{SHIFT,16},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,17},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 13 */
    {{ERR,0},{ERR,0},{REDUCE,8},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,8},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 14 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,18},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 15 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,4},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,4},{REDUCE,4},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 16 */
    {{ERR,0},{SHIFT,19},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 17 */
    {{ERR,0},{SHIFT,22},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 18 */
    {{ERR,0},{ERR,0},{REDUCE,7},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,7},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 19 */
    {{ERR,0},{SHIFT,22},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,24},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 20 */
    {{ERR,0},{REDUCE,10},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,10},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 21 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,25},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 22 */
    {{ERR,0},{REDUCE,9},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,9},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 23 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,26},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 24 */
    {{ERR,0},{SHIFT,30},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,31},{ERR,0},{SHIFT,32},{SHIFT,33},{ERR,0}},  /* 25 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,34},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 26 */
    {{ERR,0},{ERR,0},{SHIFT,35},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,36},{SHIFT,37},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 27 */
    {{ERR,0},{ERR,0},{REDUCE,14},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,14},{REDUCE,14},{SHIFT,38},{SHIFT,39},{ERR,0},{REDUCE,14},{ERR,0},{ERR,0},{ERR,0}},  /* 28 */
    {{ERR,0},{ERR,0},{REDUCE,17},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,17},{REDUCE,17},{REDUCE,17},{REDUCE,17},{ERR,0},{REDUCE,17},{ERR,0},{ERR,0},{ERR,0}},  /* 29 */
    {{ERR,0},{ERR,0},{REDUCE,19},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,19},{REDUCE,19},{REDUCE,19},{REDUCE,19},{ERR,0},{REDUCE,19},{ERR,0},{ERR,0},{ERR,0}},  /* 30 */
    {{ERR,0},{SHIFT,30},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,31},{ERR,0},{SHIFT,32},{SHIFT,33},{ERR,0}},  /* 31 */
    {{ERR,0},{ERR,0},{REDUCE,20},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,20},{REDUCE,20},{REDUCE,20},{REDUCE,20},{ERR,0},{REDUCE,20},{ERR,0},{ERR,0},{ERR,0}},  /* 32 */
    {{ERR,0},{ERR,0},{REDUCE,21},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,21},{REDUCE,21},{REDUCE,21},{REDUCE,21},{ERR,0},{REDUCE,21},{ERR,0},{ERR,0},{ERR,0}},  /* 33 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,1}},  /* 34 */
    {{ERR,0},{REDUCE,11},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,11},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0}},  /* 35 */
    {{ERR,0},{SHIFT,30},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,31},{ERR,0},{SHIFT,32},{SHIFT,33},{ERR,0}},  /* 36 */
    {{ERR,0},{SHIFT,30},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,31},{ERR,0},{SHIFT,32},{SHIFT,33},{ERR,0}},  /* 37 */
    {{ERR,0},{SHIFT,30},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,31},{ERR,0},{SHIFT,32},{SHIFT,33},{ERR,0}},  /* 38 */
    {{ERR,0},{SHIFT,30},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,31},{ERR,0},{SHIFT,32},{SHIFT,33},{ERR,0}},  /* 39 */
    {{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{SHIFT,36},{SHIFT,37},{ERR,0},{ERR,0},{ERR,0},{SHIFT,45},{ERR,0},{ERR,0},{ERR,0}},  /* 40 */
    {{ERR,0},{ERR,0},{REDUCE,12},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,12},{REDUCE,12},{SHIFT,38},{SHIFT,39},{ERR,0},{REDUCE,12},{ERR,0},{ERR,0},{ERR,0}},  /* 41 */
    {{ERR,0},{ERR,0},{REDUCE,13},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,13},{REDUCE,13},{SHIFT,38},{SHIFT,39},{ERR,0},{REDUCE,13},{ERR,0},{ERR,0},{ERR,0}},  /* 42 */
    {{ERR,0},{ERR,0},{REDUCE,15},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,15},{REDUCE,15},{REDUCE,15},{REDUCE,15},{ERR,0},{REDUCE,15},{ERR,0},{ERR,0},{ERR,0}},  /* 43 */
    {{ERR,0},{ERR,0},{REDUCE,16},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,16},{REDUCE,16},{REDUCE,16},{REDUCE,16},{ERR,0},{REDUCE,16},{ERR,0},{ERR,0},{ERR,0}},  /* 44 */
    {{ERR,0},{ERR,0},{REDUCE,18},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{ERR,0},{REDUCE,18},{REDUCE,18},{REDUCE,18},{REDUCE,18},{ERR,0},{REDUCE,18},{ERR,0},{ERR,0},{ERR,0}},  /* 45 */
};

const int GOTO[NB_STATES][NB_NONTERMS] = {
    { 1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 0 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 1 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 2 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 3 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 4 */
    {-1, 6, 7, 8,-1,-1,-1,-1,-1,-1},  /* 5 */
    {-1,-1,11, 8,-1,-1,-1,-1,-1,-1},  /* 6 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 7 */
    {-1,-1,-1,-1,13,-1,-1,-1,-1,-1},  /* 8 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 9 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 10 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 11 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 12 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 13 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 14 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 15 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 16 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 17 */
    {-1,-1,-1,-1,-1,20,21,-1,-1,-1},  /* 18 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 19 */
    {-1,-1,-1,-1,-1,-1,23,-1,-1,-1},  /* 20 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 21 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 22 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 23 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 24 */
    {-1,-1,-1,-1,-1,-1,-1,27,28,29},  /* 25 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 26 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 27 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 28 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 29 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 30 */
    {-1,-1,-1,-1,-1,-1,-1,40,28,29},  /* 31 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 32 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 33 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 34 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 35 */
    {-1,-1,-1,-1,-1,-1,-1,-1,41,29},  /* 36 */
    {-1,-1,-1,-1,-1,-1,-1,-1,42,29},  /* 37 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,43},  /* 38 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,44},  /* 39 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 40 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 41 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 42 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 43 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 44 */
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},  /* 45 */
};

const int RULE_LHS[NB_RULES] = {-1,0,1,1,2,3,3,4,4,5,5,6,7,7,7,8,8,8,9,9,9,9};
const int RULE_LEN[NB_RULES] = {1,12,2,1,3,1,1,3,1,2,1,4,3,3,1,3,3,1,3,1,1,1};

const char *RULE_TEXT[NB_RULES] = {
    "S' -> P",
    "P -> MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT",
    "LD -> LD DEC",
    "LD -> DEC",
    "DEC -> TYPE LV PVIRG",
    "TYPE -> MC_INT",
    "TYPE -> MC_REAL",
    "LV -> LV VIRG IDF",
    "LV -> IDF",
    "LI -> LI AFF",
    "LI -> AFF",
    "AFF -> IDF AFFECT E PVIRG",
    "E -> E PLUS T",
    "E -> E MOINS T",
    "E -> T",
    "T -> T MULT F",
    "T -> T DIV F",
    "T -> F",
    "F -> PAR_OUV E PAR_FER",
    "F -> IDF",
    "F -> CST_INT",
    "F -> CST_REAL",
};

const char *TERM_NAME[NB_TERMINALS] = {"MC_COURSE","IDF","PVIRG","MC_OTHERS","MC_BEGIN","MC_SECTION","MC_MAIN","MC_END","POINT","MC_INT","MC_REAL","VIRG","AFFECT","PLUS","MOINS","MULT","DIV","PAR_OUV","PAR_FER","CST_INT","CST_REAL","#"};

int token_to_col(int token)
{
    switch (token) {
    case 0: return T_EOF;
    case MC_COURSE: return T_MC_COURSE;
    case IDF: return T_IDF;
    case PVIRG: return T_PVIRG;
    case MC_OTHERS: return T_MC_OTHERS;
    case MC_BEGIN: return T_MC_BEGIN;
    case MC_SECTION: return T_MC_SECTION;
    case MC_MAIN: return T_MC_MAIN;
    case MC_END: return T_MC_END;
    case POINT: return T_POINT;
    case MC_INT: return T_MC_INT;
    case MC_REAL: return T_MC_REAL;
    case VIRG: return T_VIRG;
    case AFFECT: return T_AFFECT;
    case PLUS: return T_PLUS;
    case MOINS: return T_MOINS;
    case MULT: return T_MULT;
    case DIV: return T_DIV;
    case PAR_OUV: return T_PAR_OUV;
    case PAR_FER: return T_PAR_FER;
    case CST_INT: return T_CST_INT;
    case CST_REAL: return T_CST_REAL;
    default: return -1;
    }
}
