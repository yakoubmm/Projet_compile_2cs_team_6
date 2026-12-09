/* ========================================================================
   quad.h -- code intermediaire au format quadruplet -- squelette a implementer

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 5. generation de code intermediaire
   Auteur : a attribuer

   Format impose par le sujet : (operateur, operande1, operande2,
   resultat). quad.c reste a ecrire.
   ======================================================================== */

#ifndef QUAD_H
#define QUAD_H

/* =====================================================================
   GENERATION DE CODE INTERMEDIAIRE : QUADRUPLETS

   SQUELETTE A IMPLEMENTER. Le fichier quad.c reste a ecrire.

   Le sujet impose le format quadruplet :

       (operateur, operande1, operande2, resultat)

   Exemples :
       a := b + c          ->  (+,  b,  c,  a)
       t1 := b * c         ->  (*,  b,  c,  t1)
       if x < y goto L3    ->  (BLT, x, y, L3)
       goto L5             ->  (BR,  -,  -, L5)

   Les sauts en avant (if, foreach, classify) ne connaissent pas encore
   leur destination au moment ou on les engendre : on laisse le champ
   resultat vide et on le remplit plus tard avec quad_completer().
   ===================================================================== */

#define QUAD_MAX      1000
#define QUAD_CHAMP_MAX 32

typedef struct {
    char operateur[QUAD_CHAMP_MAX];
    char operande1[QUAD_CHAMP_MAX];
    char operande2[QUAD_CHAMP_MAX];
    char resultat [QUAD_CHAMP_MAX];
} Quadruplet;

extern Quadruplet quads[QUAD_MAX];
extern int        nb_quads;

/* Engendre un quadruplet et rend son numero. */
int quad_generer(const char *op, const char *a1, const char *a2, const char *res);

/* Remplit le champ resultat du quadruplet numero q (saut en avant). */
void quad_completer(int q, const char *res);

/* Noms de variables temporaires (t1, t2, ...) et d'etiquettes (L1, L2, ...). */
const char *nouvelle_temp(void);
const char *nouvelle_etiquette(void);

void quad_init(void);
void quad_afficher(void);                 /* affichage pour le rapport */
int  quad_ecrire_fichier(const char *chemin);

#endif /* QUAD_H */
