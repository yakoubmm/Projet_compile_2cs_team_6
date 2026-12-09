/* ========================================================================
   symtab.h -- table des symboles -- squelette a implementer

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 3. table des symboles et analyse semantique
   Auteur : a attribuer

   Les champs et les deux procedures viennent de la section 6 de
   docs/langage/description_du_langage.docx. symtab.c reste a ecrire.
   ======================================================================== */

#ifndef SYMTAB_H
#define SYMTAB_H

/* =====================================================================
   TABLE DES SYMBOLES

   SQUELETTE A IMPLEMENTER. Les champs et les deux procedures viennent
   de la section 6 de docs/langage/description_du_langage.docx ; rien
   n'est invente ici. Le fichier symtab.c reste a ecrire.

   Le sujet demande que la table soit creee PENDANT l'analyse lexicale :
   chaque fois que le lexique reconnait un identificateur, il appelle
   rechercher() puis inserer() si l'identificateur est absent. Les
   routines semantiques completent l'entree quand la declaration est vue.

   Les mots-cles ne figurent pas dans la table : ils sont reconnus
   directement par les regles du lexique.
   ===================================================================== */

#define SYM_NOM_MAX 17          /* 16 caracteres + '\0' */

/* Bloc de declaration d'ou vient le symbole */
typedef enum {
    BLOC_AUCUN = 0,             /* pas encore declare */
    BLOC_MARKS,
    BLOC_TPS,
    BLOC_OTHERS,
    BLOC_SECTION
} Bloc;

/* Type du symbole */
typedef enum {
    TYPE_AUCUN = 0,
    TYPE_INT,
    TYPE_REAL,
    TYPE_MARK,
    TYPE_BOOL
} Type;

/* Nature du symbole */
typedef enum {
    GENRE_AUCUN = 0,
    GENRE_VARIABLE,
    GENRE_CONSTANTE,
    GENRE_TABLEAU,
    GENRE_SECTION
} Genre;

/* Une entree de la table. La table est une liste chainee, ce qui suffit
   pour de petits programmes (section 6 de la description du langage). */
typedef struct Symbole {
    char            nom[SYM_NOM_MAX];
    int             declare;    /* 0 tant que la declaration n'a pas ete vue */
    Bloc            bloc;
    Type            type;
    Genre           genre;
    int             taille;     /* tableaux seulement */
    double          valeur;     /* constantes seulement */
    int             ligne;      /* ligne de la premiere apparition */
    struct Symbole *suivant;
} Symbole;

/* --- les deux procedures demandees par le sujet --- */

/* Rend l'entree portant ce nom, ou NULL si elle n'existe pas. */
Symbole *rechercher(const char *nom);

/* Ajoute une entree avec declare a 0 et rend l'entree creee.
   Si le nom est deja present, rend l'entree existante sans rien creer. */
Symbole *inserer(const char *nom, int ligne);

/* --- utilitaires --- */

void symtab_init(void);         /* vide la table */
void symtab_liberer(void);      /* libere la memoire */
void symtab_afficher(void);     /* affiche la table, pour le rapport */

#endif /* SYMTAB_H */
