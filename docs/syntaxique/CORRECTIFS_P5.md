# Correctifs proposes par la personne 5 — a relire avant application

Ce document accompagne le fichier `correctifs_p5.patch`. **Rien n'a ete
applique** : `src/Syntaxic/syntax.y` et `src/Syntaxic/lexic.l` sont inchanges.
Le patch est propose aux personnes 3 et 4, a qui ces deux fichiers
appartiennent.

Les cinq correctifs portent uniquement sur le **signalement des erreurs**,
c'est-a-dire la part de la personne 5. **Aucune regle de grammaire existante,
aucun nom de jeton et aucune priorite n'est modifie.**

Taille du patch : 7 blocs, 60 lignes ajoutees, 4 lignes remplacees.

---

## Verification faite avant de proposer le patch

Le patch a ete construit et teste sur des copies, pas sur les fichiers du
projet.

| Controle | Resultat |
|---|---|
| `win_bison -Wall -Wcounterexamples` | **0 conflit** (aucun message), comme avant le patch |
| Compilation `gcc -Wall -Wextra -std=c11` | 0 erreur, 0 avertissement sur le code de l'equipe |
| Suite de tests `tests/syntaxique` | **27 / 27** avant et apres |
| `patch -p1 --dry-run` sur le projet | s'applique proprement |

Le point le plus important : **ajouter les regles `error` n'introduit aucun
conflit**. C'etait le risque principal de ce patch.

---

## Les cinq correctifs

### Correctif 1 — position d'une erreur en fin de fichier (`lexic.l`)

**Probleme.** `ko/12_point_final_manquant.course` fait 9 lignes. L'analyseur
annoncait l'erreur `line 10, character 4`, c'est-a-dire une ligne qui n'existe
pas. En effet `yylex()` renvoie 0 a la fin du fichier sans passer par
`YY_USER_ACTION` : `nb_ligne` et `col_debut` gardent la position laissee par le
dernier saut de ligne.

**Correction.** Deux variables `eof_ligne` / `eof_col` memorisent la fin du
dernier jeton reellement lu (les sauts de ligne sont exclus par le test
`yytext[0] != '\n'`, et `yyleng > 0` evite que la regle `<<EOF>>` elle-meme ne
les ecrase). Une regle `<<EOF>>` replace la position avant de rendre la main.

```
avant :  line 10, character 4: syntax error, unexpected end of file, expecting POINT
apres :  line 9,  character 4: syntax error, unexpected end of file, expecting POINT
```

### Correctif 2 — reprise sur erreur (`syntax.y`)

**Probleme.** La premiere erreur de syntaxe arretait l'analyse. Les erreurs
suivantes n'etaient jamais vues.

**Correction.** Deux alternatives `| error PVIRG` sont ajoutees, l'une a
`instr`, l'autre a `declaration` : apres une erreur, l'analyseur jette les
jetons jusqu'au prochain `;` et repart. Un compteur `nb_erreur_syntaxe` est
necessaire car, avec la reprise, `yyparse()` peut renvoyer 0 alors que des
erreurs ont ete signalees.

```
avant :  ko/02 -> 1 erreur signalee, puis arret
apres :  ko/02 -> line 9, character 9  : unexpected MC_WRITE
                  line 12, character 1 : unexpected MC_END, expecting POINT
```

### Correctif 3 — verdict final (`syntax.y`)

**Probleme.** Un programme contenant des erreurs lexicales mais une structure
correcte affichait `Syntax analysis successful: program accepted.` et renvoyait
le code 0, juste apres avoir affiche ces erreurs. Le compteur `nb_erreur` du
lexique n'etait jamais consulte. Cas reproduit dans
`tests/syntaxique/bugs/01_erreurs_lexicales_seules.course`.

**Correction.** Le verdict tient compte des trois sources : `parse_result`,
`nb_erreur` (lexique) et `nb_erreur_syntaxe`. Le nombre d'erreurs de chaque
type est affiche.

```
avant :  Syntax analysis successful: program accepted.          (code 0)
apres :  Syntax analysis failed: program rejected: 2 lexical error(s), 0 syntax error(s).   (code 1)
```

### Correctif 4 — message en double (`syntax.y`)

**Probleme.** `%define parse.error detailed` fait deja commencer le message de
Bison par `syntax error, unexpected ...`, et la chaine de `yyerror` ajoutait un
second `syntax error:`.

**Correction.** La chaine de format passe de `"... : syntax error: %s"` a
`"... : %s"`. Le format impose par l'enonce
(`File "...", line N, character C: syntax error`) reste respecte, puisque le
message de Bison commence par `syntax error`.

```
avant :  File "x.course", line 8, character 5: syntax error: syntax error, unexpected IDF
apres :  File "x.course", line 8, character 5: syntax error, unexpected IDF
```

### Correctif 5 — ordre d'affichage (`syntax.y`)

**Probleme.** Le verdict part sur `stdout`, les diagnostics sur `stderr`. Sous
Windows les deux flux sont bufferises quand la sortie est redirigee vers un
fichier, et ils sont vides dans un ordre qui placait le verdict **avant** les
erreurs qu'il resume.

**Correction.** `setvbuf(..., _IONBF, 0)` sur les deux flux. Mesure : avec
`setvbuf` sur `stdout` seul le probleme subsistait, c'est bien `stderr` qui
etait bufferise.

---

## Le seul effet de bord constate

Les regles `error` elargissent l'ensemble des jetons acceptables dans ces
etats, donc Bison ne peut plus toujours donner la liste courte des jetons
attendus. Deux messages perdent leur partie `expecting` :

| Test | Avant | Apres |
|---|---|---|
| `09_classify_sans_from` | `unexpected MC_END, expecting MC_FROM` | `unexpected MC_END` |
| `11_ordre_des_blocs` | `unexpected MC_MARKS, expecting MC_BEGIN` | `unexpected MC_MARKS` |

Le fichier, la ligne, la colonne et le jeton fautif restent corrects, et les 27
tests passent toujours. C'est le prix de la reprise sur erreur : a arbitrer en
equipe. Si l'equipe prefere garder les messages `expecting` complets, il suffit
de retirer les deux blocs du correctif 2 et de garder les correctifs 1, 3, 4 et
5, qui sont independants.

---

## Appliquer, verifier, revenir en arriere

Depuis la racine du projet :

```sh
# voir ce qui changerait, sans rien modifier
patch -p1 --dry-run < docs/syntaxique/correctifs_p5.patch

# appliquer
patch -p1 < docs/syntaxique/correctifs_p5.patch

# revenir en arriere
patch -p1 -R < docs/syntaxique/correctifs_p5.patch
```

Puis reconstruire et retester :

```powershell
cd src\test\syntaxic
powershell -ExecutionPolicy Bypass -File .\build.ps1
powershell -ExecutionPolicy Bypass -File .\run_tests.ps1
```

Attendu apres application : aucun message de `bison`, `27 / 27 tests reussis`,
et dans la section « Bugs ouverts » le fichier
`01_erreurs_lexicales_seules.course` doit desormais sortir avec le **code 1**.

---

## Ce que le patch ne fait pas

- Aucune verification semantique (types, declarations, bornes, portee de `run`,
  seuils de `classify`). Les regles de `syntax.y` restent sans action
  semantique.
- Aucune table des symboles, aucun quadruplet.
- Le point `%right` contre `%precedence` pour `MC_NOT` et `UMOINS` reste
  ouvert : c'est une decision de la personne 4, pas un correctif de la
  personne 5.
- `src/Syntaxic/Makefile` n'est pas touche par ce patch. Sa cible `test`, qui
  etait cassee, a ete corrigee separement lors de la mise en ordre du depot.
