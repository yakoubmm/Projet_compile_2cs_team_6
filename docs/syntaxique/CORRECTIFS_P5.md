# Correctifs de la personne 5 sur le signalement des erreurs

**Etat : APPLIQUE.** Les cinq correctifs decrits ici sont dans
`src/Syntaxic/lexic.l` et `src/Syntaxic/syntax.y`. Le fichier
`correctifs_p5.patch`, qui servait a les proposer avant application, a ete
supprime : l'historique git le conserve.

Ces correctifs portent uniquement sur le **signalement des erreurs**,
c'est-a-dire la part de la personne 5. **Aucune regle de grammaire, aucun nom
de jeton et aucune priorite n'a ete modifie** : la grammaire des personnes 3 et
4 est intacte, aux deux alternatives `error` pres (correctif 2).

Volume : 7 blocs, 60 lignes ajoutees, 4 lignes remplacees.

---

## Verification apres application

| Controle | Resultat |
|---|---|
| `win_bison -Wall -Wcounterexamples` | **0 conflit**, comme avant les correctifs |
| Compilation `gcc -Wall -Wextra -std=c11` | 0 erreur, **0 avertissement** |
| Suite de tests `tests/syntaxique` | **28 / 28** |
| Table SLR regeneree (`gen_table.py`) | 46 etats, 0 conflit, sortie identique |

Le point le plus important : **ajouter les regles `error` n'introduit aucun
conflit**. C'etait le risque principal de ces correctifs, et il est leve.

---

## Les cinq correctifs

### Correctif 1 - position d'une erreur en fin de fichier (`lexic.l`)

**Probleme.** `ko/12_point_final_manquant.course` fait 9 lignes. L'analyseur
annoncait l'erreur `line 10, character 4`, c'est-a-dire une ligne qui n'existe
pas. En effet `yylex()` renvoie 0 a la fin du fichier sans passer par
`YY_USER_ACTION` : `nb_ligne` et `col_debut` gardaient la position laissee par
le dernier saut de ligne.

**Correction.** Deux variables `eof_ligne` / `eof_col` memorisent la fin du
dernier jeton reellement lu (les sauts de ligne sont exclus par le test sur
`yytext[0]`, et `yyleng > 0` evite que la regle de fin de fichier elle-meme ne
les ecrase). Une regle `<<EOF>>` replace la position avant de rendre la main.

```
avant :  line 10, character 4: syntax error, unexpected end of file, expecting POINT
apres :  line 9,  character 4: syntax error, unexpected end of file, expecting POINT
```

### Correctif 2 - reprise sur erreur (`syntax.y`)

**Probleme.** La premiere erreur de syntaxe arretait l'analyse. Les erreurs
suivantes n'etaient jamais vues.

**Correction.** Deux alternatives `| error PVIRG` ont ete ajoutees, l'une a
`instr`, l'autre a `declaration` : apres une erreur, l'analyseur jette les
jetons jusqu'au prochain `;` et repart. Un compteur `nb_erreur_syntaxe` est
necessaire car, avec la reprise, `yyparse()` peut renvoyer 0 alors que des
erreurs ont ete signalees.

```
avant :  ko/02 -> 1 erreur signalee, puis arret
apres :  ko/02 -> line 9, character 9  : unexpected MC_WRITE
                  line 12, character 1 : unexpected MC_END, expecting POINT
```

### Correctif 3 - verdict final (`syntax.y`)

**Probleme.** Un programme contenant des erreurs lexicales mais une structure
correcte affichait `Syntax analysis successful: program accepted.` et renvoyait
le code 0, juste apres avoir affiche ces erreurs. Le compteur `nb_erreur` du
lexique n'etait jamais consulte.

**Correction.** Le verdict tient compte des trois sources : `parse_result`,
`nb_erreur` (lexique) et `nb_erreur_syntaxe`. Le nombre d'erreurs de chaque
type est affiche.

```
avant :  Syntax analysis successful: program accepted.          (code 0)
apres :  Syntax analysis failed: program rejected: 2 lexical error(s), 0 syntax error(s).   (code 1)
```

Le cas qui reproduisait ce bug servait de temoin dans un dossier `bugs/` a
part, non compte dans le total. Comme il est corrige, il a rejoint la suite
normale sous le nom `tests/syntaxique/ko/15_erreurs_lexicales_seules.course`,
et le dossier `bugs/` a disparu. Le total est passe de 27 a 28.

### Correctif 4 - message en double (`syntax.y`)

**Probleme.** `%define parse.error detailed` fait deja commencer le message de
Bison par `syntax error, unexpected ...`, et la chaine de `yyerror` ajoutait un
second `syntax error:`.

**Correction.** La chaine de format a perdu son `syntax error:` redondant. Le
format impose par l'enonce (`File "...", line N, character C: syntax error`)
reste respecte, puisque le message de Bison commence par `syntax error`.

```
avant :  File "x.course", line 8, character 5: syntax error: syntax error, unexpected IDF
apres :  File "x.course", line 8, character 5: syntax error, unexpected IDF
```

### Correctif 5 - ordre d'affichage (`syntax.y`)

**Probleme.** Le verdict part sur `stdout`, les diagnostics sur `stderr`. Sous
Windows les deux flux sont bufferises quand la sortie est redirigee vers un
fichier, et ils etaient vides dans un ordre qui placait le verdict **avant**
les erreurs qu'il resume.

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

Le fichier, la ligne, la colonne et le jeton fautif restent corrects, et les 28
tests passent. C'est le prix de la reprise sur erreur. Si l'equipe prefere les
messages `expecting` complets, il suffit de retirer les deux alternatives
`| error PVIRG` de `syntax.y` : les correctifs 1, 3, 4 et 5 sont independants
et peuvent rester.

---

## Revenir en arriere

Les correctifs sont dans l'historique git, isoles dans leur propre commit :

```sh
git log --oneline -- src/Syntaxic/syntax.y src/Syntaxic/lexic.l
git revert <hash du commit des correctifs>
```

Puis reconstruire et retester :

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\syntaxique\build.ps1
powershell -ExecutionPolicy Bypass -File .\tests\syntaxique\run_tests.ps1
```

---

## Ce que ces correctifs ne font pas

- Aucune verification semantique (types, declarations, bornes, portee de `run`,
  seuils de `classify`). Les regles de `syntax.y` restent sans action
  semantique : c'est la phase suivante.
- Aucune table des symboles, aucun quadruplet.
- Le point `%right` contre `%precedence` pour `MC_NOT` et `UMOINS` reste
  ouvert : c'est une decision de la personne 4, pas un correctif de la
  personne 5.
