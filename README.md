# Mini-compilateur du langage `course`

Projet de compilation — ESI, 2CSSIL, 2026/2027 — equipe 6.

`course` est un petit langage de gestion des notes d'un module : lire les
notes de TD, de TP et d'examen, calculer une moyenne, puis donner une mention.
Sa specification complete est dans
[docs/langage/description_du_langage.docx](docs/langage/description_du_langage.docx).

```course
course ALGO;
marks  mark td, exam;
tps    mark tp[3];
others const real coef = 0.6;
       int i;  real raw, sum;
begin
  section average_tps
    sum := 0;
    foreach i in 1..3 do  sum := sum + tp[i];  end
    td := sum / 3;
  end
  section main
    read(exam);
    run average_tps;
    raw := (1 - coef) * td + coef * exam;
    classify raw
      under   : write("invalid");
      from 0  : write("fail");
      from 10 : write("pass");
      from 14 : write("good");
      over 20 : write("invalid");
    end
  end
end.
```

---

## Avancement

Le sujet demande que chaque phase soit realisee **deux fois** : une fois a la
main en C, pour montrer qu'on maitrise les transformations du cours, puis une
fois avec l'outil correspondant.

| Phase | A la main en C | Avec l'outil | Etat |
|---|---|---|---|
| 1. Analyse lexicale | `src/Lexical/` | Flex — `src/Syntaxic/lexique.l` | ✅ terminee |
| 2. Analyse syntaxique | `src/Syntaxic/gen_table.py` + tables SLR(1) | Bison — `src/Syntaxic/syntax.y` | 🟡 Bison termine et teste ; l'analyseur manuel n'a pas encore de module `manual_parser.c` |
| 3. Table des symboles | `src/Semantique/` | — | ❌ squelette seulement |
| 4. Analyse semantique | `src/Semantique/` | — | ❌ non commencee |
| 5. Code intermediaire | `src/CodeGen/` | — | ❌ non commencee |

Resultats mesures a ce jour :

- analyse lexicale manuelle : **37 / 37** tests
- grammaire complete dans Bison : **0 conflit**, verifie en executant bison
- analyse syntaxique : **28 / 28** tests (13 programmes valides, 15 invalides)
- compilation des deux phases : **0 avertissement** (`-Wall -Wextra`)

---

## Structure

```
docs/
  langage/        specification du langage (la reference), versions archivees
  lexical/        suivi, schemas des automates, plan de travail
  syntaxique/     grammaire, plan de travail, table SLR(1), tests, correctifs
  semantique/     a rediger

src/
  Lexical/        analyse lexicale manuelle : Thompson, sous-ensembles, reconnaissance
  Syntaxic/       scanner Flex, grammaire Bison, generateur de table SLR(1)
  Semantique/     table des symboles et controles semantiques — a ecrire
  CodeGen/        quadruplets — a ecrire

tests/
  lexical/        tests unitaires des modules C
  syntaxique/     28 programmes de test + scripts de construction
  programmes/     programmes d'exemple en langage course
```

### `src/Lexical/` — analyse lexicale ecrite a la main

| Fichier | Role |
|---|---|
| `analyse.h` | constantes, structures, alphabet abstrait a 12 classes, signatures communes |
| `afn.c` | stockage de l'AFN, `classe()`, construction de Thompson |
| `afd.c` | `epsilon_fermeture`, `transiter`, construction par sous-ensembles |
| `main.c` | `reconnaitre()`, expressions des six entites, 37 tests, decoupage d'un texte |

### `src/Syntaxic/` — scanner et les deux analyseurs

| Fichier | Role |
|---|---|
| `tokens.h` | les 55 codes de jetons, numerotes a partir de 258 |
| `lexique.l` | scanner Flex autonome : **rend** les jetons de `tokens.h`, sans Bison |
| `lexic.l` | meme scanner, mais contre `syntax.tab.h`, pour Bison |
| `syntax.y` | grammaire Bison complete, priorites, `yyerror` |
| `gen_table.py` | calcule PREMIER / SUIVANT, les items LR(0) et les tables SLR(1) |
| `manual_parser_table.c/.h` | **engendres** par le script : `ACTION[46][22]`, `GOTO[46][10]` |
| `test_integration_table.c` | pilote d'essai de la table — le vrai `manual_parser.c` reste a ecrire |

La grammaire Bison couvre **tout** le langage. Le generateur de tables ne
couvre qu'un **sous-ensemble de 21 regles** (declarations simples,
affectations, `+ - * /`, parentheses), ce que le sujet autorise explicitement
pour la partie manuelle.

Les deux scanners ne different que par l'en-tete des codes de jetons :
`lexique.l` prend `tokens.h` (les codes de la personne 1) et sert sans Bison,
`lexic.l` prend `syntax.tab.h` engendre par Bison. Les expressions regulieres
et les messages d'erreur sont les memes. Le pilote du premier est
`tests/lexical/test_lexique.c`, construit par `make test_lexique`.

---

## Construire et tester

### Analyse lexicale manuelle

```sh
cd src/Lexical
make            # construit ./analyse
make tests      # lance les quatre tests unitaires + les 37 tests de reconnaissance
```

Sous Windows, MinGW installe `make` sous le nom `mingw32-make` : remplacer
`make` par `mingw32-make` dans toutes les commandes de cette section.

### Analyse syntaxique — Linux

```sh
cd src/Syntaxic
make            # construit ./analyseur
make test       # le lance sur les deux programmes d'exemple
```

Sous Windows, avec `mingw32-make` : le Makefile detecte `C:/winflexbison`
tout seul (`mingw32-make WFB=D:/wfb` pour un autre emplacement).

### Analyse syntaxique — Windows

`flex` et `bison` ne sont pas installes par defaut et WSL2 ne demarre pas sur
toutes nos machines. On utilise **win_flex_bison**, une archive autonome :

1. telecharger `win_flex_bison-latest.zip` depuis
   <https://github.com/lexxmark/winflexbison/releases>
2. l'extraire dans `C:\winflexbison`

```powershell
cd tests\syntaxique
powershell -ExecutionPolicy Bypass -File .\build.ps1
powershell -ExecutionPolicy Bypass -File .\run_tests.ps1
```

Attendu : aucun message de bison, puis `28 / 28 tests reussis`.
`build.ps1` n'ecrit jamais dans `src\Syntaxic\` : tout ce qui est engendre va
dans un sous-dossier `build\`, ignore par git.

---

## Ce qui n'est pas sous controle de version

Les fichiers engendres : `syntax.tab.c`, `syntax.tab.h`, `lex.yy.c`, les
executables et `tests/syntaxique/build/`. Ils sont reconstruits a chaque
compilation ; ne les commitez pas et ne les modifiez pas a la main.

`manual_parser_table.c/.h` font exception : ils sont engendres par
`gen_table.py` mais suivis par git, pour qu'on puisse compiler l'analyseur
manuel sans avoir Python.

---

## Conventions de code

Avant d'ecrire dans ce depot, lire
[docs/CONVENTIONS.md](docs/CONVENTIONS.md) : en-tete de fichier, bandeaux de
section, commentaires de fonction, nommage, mise en page, et les trois
commandes a lancer avant de commiter.

## Points ouverts

- `manual_parser.c` n'existe pas : l'analyseur manuel SLR(1) se resume a sa
  table et a un pilote de 18 lignes. Le test croise entre les deux analyseurs
  est bloque tant que ce module n'est pas ecrit.
- Trois correctifs du signalement des erreurs sont prets et testes mais **non
  appliques**, en attente de relecture :
  [docs/syntaxique/CORRECTIFS_P5.md](docs/syntaxique/CORRECTIFS_P5.md).
- `%right` contre `%precedence` pour `MC_NOT` et `UMOINS` : la grammaire ecrite
  et le document ne disent pas la meme chose.
