/* ========================================================================
   main.c -- reconnaissance des mots, tests et decoupage d'un texte

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personne 5

   Construit un AFD par entite lexicale, reconnait des mots isoles, puis
   decoupe un texte avec la regle du plus long prefixe.

       ./analyse                  tests et texte d'exemple
       ./analyse -v               affiche aussi l'AFN et l'AFD
       ./analyse fichier.txt      analyse d'un fichier

   Compilation : voir le Makefile de ce dossier
   ======================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "analyse.h"

/* =====================================================
   1. reconnaitre() : simulation de l'AFD global
   ===================================================== */

/* Retourne 1 si le mot est accepte, 0 sinon.
   Hypothese : l'etat initial de l'AFD est l'etat 0. */
int reconnaitre(char *mot)
{
    int etat = 0;

    for (int i = 0; mot[i] != '\0'; i++)
    {
        char k = classe(mot[i]);
        char *p = strchr(ALPHABET, k);

        if (p == NULL)
            return 0;

        etat = afd[etat][p - ALPHABET];

        if (etat < 0)
            return 0;
    }

    return final_afd[etat];
}


/* =====================================================
   2. Les expressions regulieres (appels de fonctions)
   Chaque morceau est dans une variable, de gauche a droite
   (l'ordre d'evaluation des arguments n'est pas fixe en C).
   ===================================================== */

static AFN re_entier(void)              /* c c* */
{
    AFN a = symbole('c');
    AFN b = symbole('c');
    AFN e = etoile(b);
    return concat(a, e);
}

static AFN re_identificateur(void)      /* l (l | c | _)* */
{
    AFN premier = symbole('l');
    AFN l2 = symbole('l');
    AFN c2 = symbole('c');
    AFN u2 = symbole('_');
    AFN o1 = ou(c2, u2);
    AFN o2 = ou(l2, o1);
    AFN e = etoile(o2);
    return concat(premier, e);
}

static AFN re_reel(void)                /* c c* . c c* */
{
    AFN partie_ent = re_entier();
    AFN point = symbole('.');
    AFN partie_dec = re_entier();
    AFN t = concat(partie_ent, point);
    return concat(t, partie_dec);
}

static AFN re_intervalle(void)          /* . . */
{
    AFN a = symbole('.');
    AFN b = symbole('.');
    return concat(a, b);
}

static AFN re_affectation(void)         /* : = */
{
    AFN a = symbole(':');
    AFN b = symbole('=');
    return concat(a, b);
}

static AFN re_comparaison(void)         /* < | > | = | <= | >= | != */
{
    AFN inf = symbole('<');
    AFN sup = symbole('>');
    AFN egal = symbole('=');
    AFN a1 = symbole('<');
    AFN a2 = symbole('=');
    AFN infeg = concat(a1, a2);
    AFN b1 = symbole('>');
    AFN b2 = symbole('=');
    AFN supeg = concat(b1, b2);
    AFN c1 = symbole('!');
    AFN c2 = symbole('=');
    AFN diff = concat(c1, c2);

    AFN o1 = ou(inf, sup);
    AFN o2 = ou(o1, egal);
    AFN o3 = ou(o2, infeg);
    AFN o4 = ou(o3, supeg);
    return ou(o4, diff);
}


/* =====================================================
   3. Une entite = un nom + une expression + son AFD
   L'AFD est global : on le copie apres chaque construction
   et on le recharge avant chaque test.
   ===================================================== */

typedef struct {
    const char *nom;
    AFN (*construire)(void);
    int afd[MAX_ETATS][NB_CLASSES];
    int final[MAX_ETATS];
    int nb_etats;
} Entite;

/* L'ordre compte seulement pour departager deux entites qui
   reconnaissent la meme longueur (cela n'arrive pas ici). */
/* afd, final et nb_etats sont remplis par construire_entite ; on les initialise
   explicitement pour ne pas laisser -Wmissing-field-initializers nous avertir. */
static Entite entites[] = {
    { "intervalle",     re_intervalle,     {{0}}, {0}, 0 },
    { "affectation",    re_affectation,    {{0}}, {0}, 0 },
    { "comparaison",    re_comparaison,    {{0}}, {0}, 0 },
    { "reel",           re_reel,           {{0}}, {0}, 0 },
    { "entier",         re_entier,         {{0}}, {0}, 0 },
    { "identificateur", re_identificateur, {{0}}, {0}, 0 }
};
#define NB_ENTITES ((int)(sizeof(entites) / sizeof(entites[0])))

static void construire_entite(Entite *e, int verbose)
{
    /* On repart d'un AFN vide : un AFN ne sert qu'une fois. */
    nb_etats = 0;
    nb_trans = 0;

    AFN a = e->construire();

    if (verbose)
    {
        printf("\n######## %s ########\n", e->nom);
        afficher_afn(a);
    }

    construire_afd(a);

    if (verbose)
        afficher_afd();

    memcpy(e->afd, afd, sizeof(afd));
    memcpy(e->final, final_afd, sizeof(final_afd));
    e->nb_etats = nb_etats_afd;
}

static void charger_entite(const Entite *e)
{
    memcpy(afd, e->afd, sizeof(afd));
    memcpy(final_afd, e->final, sizeof(final_afd));
    nb_etats_afd = e->nb_etats;
}

static int reconnu_par(const Entite *e, char *mot)
{
    charger_entite(e);
    return reconnaitre(mot);
}

static Entite *trouver(const char *nom)
{
    for (int i = 0; i < NB_ENTITES; i++)
        if (strcmp(entites[i].nom, nom) == 0)
            return &entites[i];
    return NULL;
}


/* =====================================================
   4. Tests mot par mot
   ===================================================== */

typedef struct {
    const char *entite;
    const char *mot;
    int attendu;            /* 1 = accepte, 0 = rejete */
} Test;

static Test tests[] = {
    /* entier */
    { "entier", "0", 1 },
    { "entier", "123", 1 },
    { "entier", "12a", 0 },
    { "entier", "", 0 },
    { "entier", "1.5", 0 },
    /* identificateur */
    { "identificateur", "td", 1 },
    { "identificateur", "average_tps", 1 },
    { "identificateur", "x", 1 },
    { "identificateur", "a1_b2", 1 },
    { "identificateur", "2ab", 0 },
    { "identificateur", "_x", 0 },
    { "identificateur", "a-b", 0 },
    /* reel */
    { "reel", "0.6", 1 },
    { "reel", "3.14", 1 },
    { "reel", "12.50", 1 },
    { "reel", "3.", 0 },
    { "reel", ".5", 0 },
    { "reel", "3", 0 },
    { "reel", "1.2.3", 0 },
    /* intervalle */
    { "intervalle", "..", 1 },
    { "intervalle", ".", 0 },
    { "intervalle", "...", 0 },
    /* affectation */
    { "affectation", ":=", 1 },
    { "affectation", ":", 0 },
    { "affectation", "=", 0 },
    { "affectation", ":==", 0 },
    /* comparaison */
    { "comparaison", "<", 1 },
    { "comparaison", ">", 1 },
    { "comparaison", "=", 1 },
    { "comparaison", "<=", 1 },
    { "comparaison", ">=", 1 },
    { "comparaison", "!=", 1 },
    { "comparaison", "!", 0 },
    { "comparaison", "<>", 0 },
    { "comparaison", "==", 0 },
    /* cas avec saut de ligne / caractere inconnu */
    { "entier", "12\n", 0 },
    { "identificateur", "ab@", 0 }
};
#define NB_TESTS ((int)(sizeof(tests) / sizeof(tests[0])))

static int lancer_tests(void)
{
    int ok = 0;

    printf("\n========== TESTS MOT PAR MOT ==========\n");

    for (int i = 0; i < NB_TESTS; i++)
    {
        Entite *e = trouver(tests[i].entite);
        char mot[64];
        int res;

        strcpy(mot, tests[i].mot);
        res = reconnu_par(e, mot);

        if (res == tests[i].attendu)
            ok++;

        /* affichage lisible du mot (\n visible) */
        printf("[%s] %-15s \"", res == tests[i].attendu ? "OK  " : "FAIL",
               tests[i].entite);
        for (const char *p = tests[i].mot; *p; p++)
        {
            if (*p == '\n') printf("\\n");
            else putchar(*p);
        }
        printf("\" -> %s (attendu : %s)\n",
               res ? "accepte" : "rejete",
               tests[i].attendu ? "accepte" : "rejete");
    }

    printf("\nResultat : %d / %d tests reussis\n", ok, NB_TESTS);
    return ok == NB_TESTS;
}


/* =====================================================
   5. Decoupage d'un texte (plus long prefixe)
   ===================================================== */

#define MAX_MOT 256

static int est_blanc(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r';
}

static void analyser_texte(const char *texte)
{
    int pos = 0;
    int ligne = 1;
    int nb_tokens = 0, nb_erreurs = 0;
    int n = (int)strlen(texte);

    printf("\n========== ANALYSE DU TEXTE ==========\n");

    while (pos < n)
    {
        /* sauter espaces et tabulations, compter les lignes */
        if (est_blanc(texte[pos])) { pos++; continue; }
        if (texte[pos] == '\n') { ligne++; pos++; continue; }

        /* longueur maximale : jusqu'au prochain blanc ou saut de ligne */
        int max = 0;
        while (pos + max < n && !est_blanc(texte[pos + max])
               && texte[pos + max] != '\n' && max < MAX_MOT - 1)
            max++;

        /* essayer les prefixes du plus long au plus court */
        int meilleure = 0;
        Entite *trouvee = NULL;

        for (int len = max; len >= 1 && trouvee == NULL; len--)
        {
            char mot[MAX_MOT];
            memcpy(mot, texte + pos, len);
            mot[len] = '\0';

            for (int i = 0; i < NB_ENTITES; i++)
            {
                if (reconnu_par(&entites[i], mot))
                {
                    trouvee = &entites[i];
                    meilleure = len;
                    break;
                }
            }
        }

        if (trouvee != NULL)
        {
            printf("ligne %d : %-15s \"%.*s\"\n",
                   ligne, trouvee->nom, meilleure, texte + pos);
            pos += meilleure;
            nb_tokens++;
        }
        else
        {
            printf("ligne %d : ERREUR lexicale sur '%c'\n", ligne, texte[pos]);
            pos++;
            nb_erreurs++;
        }
    }

    printf("\n%d token(s), %d erreur(s)\n", nb_tokens, nb_erreurs);
}


/* =====================================================
   6. main
   ===================================================== */

static char *lire_fichier(const char *chemin)
{
    FILE *f = fopen(chemin, "rb");
    if (!f)
    {
        fprintf(stderr, "Impossible d'ouvrir %s\n", chemin);
        return NULL;
    }

    fseek(f, 0, SEEK_END);
    long taille = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buf = malloc(taille + 1);
    if (!buf) { fclose(f); return NULL; }

    size_t lu = fread(buf, 1, taille, f);
    buf[lu] = '\0';
    fclose(f);
    return buf;
}

int main(int argc, char *argv[])
{
    int verbose = 0;
    const char *fichier = NULL;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-v") == 0) verbose = 1;
        else fichier = argv[i];
    }

    /* --- Cible minimale : entier (c c*), AFN + AFD affiches --- */
    printf("========== CIBLE MINIMALE : entier (c c*) ==========\n");
    {
        Entite *e = trouver("entier");
        construire_entite(e, 1);

        char m1[] = "123", m2[] = "12a";
        printf("\n\"123\" -> %s\n", reconnu_par(e, m1) ? "accepte" : "rejete");
        printf("\"12a\" -> %s\n", reconnu_par(e, m2) ? "accepte" : "rejete");
    }

    /* --- Construction des autres entites --- */
    for (int i = 0; i < NB_ENTITES; i++)
        if (strcmp(entites[i].nom, "entier") != 0)
            construire_entite(&entites[i], verbose);

    /* --- Tests --- */
    int tout_ok = lancer_tests();

    /* --- Analyse d'un texte --- */
    if (fichier)
    {
        char *texte = lire_fichier(fichier);
        if (texte)
        {
            analyser_texte(texte);
            free(texte);
        }
    }
    else
    {
        analyser_texte("x := y1 + 3.14\n1..5\ni := 12 <= n\nabc != 7\n_bad 3. @");
    }

    return tout_ok ? 0 : 1;
}
