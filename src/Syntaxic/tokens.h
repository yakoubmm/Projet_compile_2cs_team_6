/* ========================================================================
   tokens.h -- codes des jetons rendus par le lexique

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 2. analyse syntaxique
   Auteur : personne 1

   Les 55 jetons du langage, numerotes a partir de 258 comme le fait
   Bison. Le prefixe MC_ evite la collision entre begin et la macro
   BEGIN de Flex.

   A n'inclure que dans l'analyseur manuel : avec Bison, c'est
   syntax.tab.h qui definit les memes noms.
   ======================================================================== */

/* mots cles */
#define MC_COURSE    258
#define MC_MARKS     259
#define MC_TPS       260
#define MC_OTHERS    261
#define MC_BEGIN     262
#define MC_END       263
#define MC_SECTION   264
#define MC_MAIN      265
#define MC_MARK      266
#define MC_INT       267
#define MC_REAL      268
#define MC_BOOL      269
#define MC_CONST     270
#define MC_IF        271
#define MC_THEN      272
#define MC_ELSE      273
#define MC_FOREACH   274
#define MC_IN        275
#define MC_DO        276
#define MC_READ      277
#define MC_WRITE     278
#define MC_RUN       279
#define MC_CLASSIFY  280
#define MC_UNDER     281
#define MC_FROM      282
#define MC_OVER      283
#define MC_AND       284
#define MC_OR        285
#define MC_NOT       286

/* identificateur et constantes */
#define IDF          287
#define CST_INT      288
#define CST_REAL     289
#define CST_BOOL     290
#define CHAINE       291

/* operateurs */
#define AFFECT       292
#define PLUS         293
#define MOINS        294
#define MULT         295
#define DIV          296
#define MOD          297
#define INF          298
#define SUP          299
#define INFEG        300
#define SUPEG        301
#define EGAL         302
#define DIFF         303
#define INTERVALLE   304

/* separateurs */
#define PVIRG        305
#define VIRG         306
#define DEUXPTS      307
#define PAR_OUV      308
#define PAR_FER      309
#define CRO_OUV      310
#define CRO_FER      311
#define POINT        312

/* la valeur du token (pour IDF, les constantes et les chaines) */
typedef union {
    int entier;     /* pour CST_INT et CST_BOOL (true = 1, false = 0) */
    double reel;    /* pour CST_REAL */
    char *chaine;   /* pour IDF et CHAINE */
} YYSTYPE;

extern YYSTYPE yylval;
