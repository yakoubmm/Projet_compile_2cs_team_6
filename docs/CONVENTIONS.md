# Conventions de code

A respecter dans tout le depot. Elles ne sont pas inventees : elles reprennent
le style deja majoritaire dans les fichiers de l'equipe (les bandeaux
`/* ===== ... ===== */`) et le rendent uniforme.

---

## 1. En-tete de fichier

Tout fichier source commence par ce bloc, avant les `#include`.

```c
/* ============================================================================
   afn.c -- stockage de l'AFN et construction de Thompson

   Projet : mini-compilateur du langage course
            ESI, 2CSSIL 2026/2027, equipe 6
   Phase  : 1. analyse lexicale (version manuelle en C)
   Auteur : personnes 1 et 2

   Deux lignes au plus pour dire ce que fait le fichier et, s'il y a lieu,
   ce qu'il ne fait pas.

   Compilation : voir le Makefile de ce dossier
   ============================================================================ */
```

Regles :

- la ligne de titre donne le **nom du fichier**, puis `--`, puis son role en
  quelques mots ;
- `Phase` dit a quelle etape du compilateur le fichier appartient ;
- `Auteur` donne le numero de personne, pas un prenom : la repartition est
  dans `docs/syntaxique/plan_de_travail.docx` ;
- les barres font **76 caracteres** de large.

## 2. Bandeaux de section

Pour decouper un fichier long. Numerotes, dans l'ordre de lecture.

```c
/* ----------------------------------------------------------------------------
   3. Construction par sous-ensembles
   ---------------------------------------------------------------------------- */
```

Un bandeau `=` pour l'en-tete de fichier, un bandeau `-` pour les sections :
on voit d'un coup d'oeil ou commence un fichier.

## 3. Commentaire de fonction

Au-dessus de **chaque** fonction non triviale, jamais a l'interieur.

```c
/* Calcule la fermeture epsilon de l'ensemble d'etats ens.

   ens : en entree l'ensemble de depart, en sortie sa fermeture. Le tableau
         est modifie sur place.

   Algorithme du cours : on empile les etats de depart, puis on depile et on
   suit les epsilon-transitions jusqu'a ce que la pile soit vide. */
void epsilon_fermeture(int ens[])
```

- une premiere phrase qui dit **ce que fait** la fonction ;
- puis, si besoin, les parametres et ce qui est rendu ;
- puis, si besoin, l'algorithme ou un piege a connaitre.

Pas de commentaire pour une fonction dont le nom suffit (`quad_init`).

## 4. Nommage

| Element | Forme | Exemple |
|---|---|---|
| fonction, variable | `minuscules_avec_underscores` | `epsilon_fermeture`, `nb_etats` |
| constante, macro | `MAJUSCULES_AVEC_UNDERSCORES` | `MAX_ETATS`, `NB_CLASSES` |
| type (`typedef struct`) | `PremiereLettreEnMajuscule` | `Transition`, `Symbole` |
| valeur d'enumeration | prefixe du type, en majuscules | `TYPE_INT`, `BLOC_MARKS` |
| garde d'en-tete | `NOM_DU_FICHIER_H` | `ANALYSE_H`, `SYMTAB_H` |

Les noms sont **en francais**, comme le reste du projet. Exception : les noms
imposes par les outils (`yylex`, `yyparse`, `yyerror`, `yytext`, `yyleng`) et
les noms de jetons de `tokens.h`, qui sont en majuscules a la Bison.

## 5. Mise en page

- indentation : **4 espaces**, jamais de tabulation (sauf dans un `Makefile`,
  ou la tabulation est obligatoire) ;
- accolade ouvrante d'une fonction **seule sur sa ligne** ; accolade d'un `if`
  ou d'une boucle en fin de ligne ;
- une ligne depasse rarement **100 caracteres** ;
- pas d'espace en fin de ligne ;
- une ligne vide entre deux fonctions, deux entre deux sections.

## 6. Texte des fichiers

- **Fichiers source : ASCII uniquement**, y compris dans les commentaires : on
  ecrit `parametre` et `etat`, sans accent. Cela evite les problemes d'encodage
  entre Windows, Linux et les terminaux de chacun, qui n'ont pas tous la meme
  page de code. Concerne `.c`, `.h`, `.l`, `.y`, `.py`, `.ps1`, les `Makefile`
  et les programmes de test `.course`.
- **Documentation Markdown : accents autorises.** Un `.md` est lu dans un
  navigateur ou converti en `.docx`, jamais compile ni affiche dans un
  terminal : le probleme d'encodage ne s'y pose pas, et le francais correct est
  accentue. Les tableaux generes peuvent aussi utiliser des fleches.
- fins de ligne **LF** dans le depot, garanties par `.gitattributes`
  (`* text=auto eol=lf`). Chacun peut donc avoir du CRLF dans son dossier de
  travail sans que cela pollue les diffs.
- langue des commentaires : **francais**.

Verification :

```sh
python -c "import glob; [open(f,'rb').read().decode('ascii') for p in \
['src/**/*.c','src/**/*.h','src/**/*.l','src/**/*.y','src/**/*.py','src/**/Makefile',\
'tests/**/*.c','tests/**/*.ps1','tests/**/*.course'] for f in glob.glob(p,recursive=True)]"
```

## 7. Cas particuliers

**Fichiers Flex (`.l`) et Bison (`.y`).** L'en-tete de fichier se met a
l'interieur du premier bloc `%{ ... %}`. En dehors, Flex recopie dans le
fichier engendre tout ce qui est en debut de ligne, et un commentaire non
indente provoque une erreur.

**Fichiers engendres.** `manual_parser_table.c` et `.h` sont produits par
`gen_table.py`. On ne les modifie jamais a la main : on modifie le generateur,
puis on relance

```sh
python gen_table.py
```

Les fichiers engendres par Flex et Bison (`lex.yy.c`, `syntax.tab.c`,
`syntax.tab.h`) ne sont pas suivis par git.

**Scripts PowerShell.** En-tete dans un bloc `<# ... #>`, meme contenu que
l'en-tete C.

## 8. Messages d'erreur

Un seul format dans tout le compilateur, celui impose par l'enonce :

```
File "Test", line 4, character 56: syntax error
File "Test", line 2, character 15: lexical error: identificateur trop long : x
File "Test", line 6, character 9: semantic error: identificateur non declare : x
```

La ligne et la colonne designent le **debut** du mot fautif. Les diagnostics
partent sur `stderr`, le resultat du programme sur `stdout`.

## 9. Avant de commiter

```sh
cd src/Lexical && make tests        # doit afficher 37 / 37  (mingw32-make sous Windows)
cd src/Syntaxic && make && make test && make clean   # 0 conflit, 0 avertissement
git status                          # doit afficher un arbre propre
```

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\syntaxique\build.ps1
powershell -ExecutionPolicy Bypass -File .\tests\syntaxique\run_tests.ps1
                                    # bison muet, puis 28 / 28
```

Un message de commit explique **pourquoi**, pas seulement quoi : le `git diff`
dit deja quoi.
