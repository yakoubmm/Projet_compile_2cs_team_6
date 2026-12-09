# Analyse syntaxique — erreurs, integration et tests (Personne 5)

Ce document couvre la part de la personne 5 : rendre l'analyseur Bison
construisible sous Windows, verifier le format des erreurs de syntaxe, corriger
le signalement des erreurs, et fournir une suite de tests reproductible.

La grammaire elle-meme (regles, jetons, priorites) appartient aux personnes 3
et 4 et n'a pas ete touchee. Les seules modifications faites dans
`src/Syntaxic/` concernent le signalement des erreurs ; elles sont decrites et
justifiees une par une dans [CORRECTIFS_P5.md](CORRECTIFS_P5.md).

---

## 1. Construction sous Windows

`flex`, `bison` et `make` ne sont pas installes sous ces noms sur la machine de
developpement, et WSL2 ne demarre pas (la virtualisation materielle est
desactivee, conflit avec VMware Workstation). La solution retenue est
**win_flex_bison**, une archive autonome qui ne demande aucune installation.

1. Telecharger `win_flex_bison-latest.zip` depuis
   <https://github.com/lexxmark/winflexbison/releases>
2. Extraire dans `C:\winflexbison` (on doit obtenir `win_bison.exe` et `win_flex.exe`)
3. Lancer, depuis la racine du projet :

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\syntaxique\build.ps1
```

Le script lit `src\Syntaxic\syntax.y` et `src\Syntaxic\lexic.l`, et ecrit
`syntax.tab.c`, `syntax.tab.h`, `lex.yy.c` et `analyseur.exe` dans
`tests\syntaxique\build\`. Le dossier `src\Syntaxic\` n'est jamais pollue par
des fichiers generes.

Si win_flex_bison est ailleurs :

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\syntaxique\build.ps1 -Bison "D:\wfb\win_bison.exe" -Flex "D:\wfb\win_flex.exe"
```

### Par le Makefile

`src/Syntaxic/Makefile` detecte maintenant `C:/winflexbison` tout seul, donc
`make` fonctionne aussi sous Windows (ici `mingw32-make`, le nom fourni par
MinGW) :

```powershell
cd src\Syntaxic
mingw32-make            # construit analyseur.exe
mingw32-make test       # le lance sur les deux programmes d'exemple
mingw32-make clean
```

Pour un autre emplacement : `mingw32-make WFB=D:/wfb`. Sous Linux, les noms
`bison` et `flex` sont utilises comme avant.

### Point de controle : conflits de la grammaire

Bison est appele avec `-Wall -Wcounterexamples`. Le document de grammaire
affirmait que la grammaire n'a aucun conflit, sans que cela ait jamais ete
verifie par une execution.

**Verifie le 09/12/2026 : Bison n'affiche aucun message.** La grammaire
complete de `syntax.y` est donc bien LALR(1) sans conflit shift/reduce ni
reduce/reduce. Aucun `%expect` n'est utilise. Ce resultat a ete reverifie
**apres** l'ajout des regles `error` du correctif 2 : la reprise sur erreur
n'introduit aucun conflit.

La compilation est **sans aucun avertissement**. Les deux avertissements
`'input' defined but not used` et `'yyunput' defined but not used`, qui
portaient sur du code genere par Flex, ont disparu avec l'ajout de
`%option noinput nounput` dans `lexic.l`.

---

## 2. Suite de tests

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\syntaxique\run_tests.ps1
powershell -ExecutionPolicy Bypass -File .\tests\syntaxique\run_tests.ps1 -Detail   # sortie complete des echecs
```

Regle :

- tout fichier de `ok\` doit sortir avec le **code 0** ;
- tout fichier de `ko\` doit sortir avec un **code different de 0** *et*
  produire au moins un diagnostic au format impose
  `File "...", line N, character C: ...`. Un refus sans message correct compte
  comme un echec : le script verifie le message, pas seulement le code de
  sortie.

Le script affiche un tableau PASS/FAIL, puis la liste des messages produits par
les tests `ko`, et retourne un code de sortie utilisable dans un script.

### Programmes valides (`ok\`) — 13 fichiers

| Fichier | Zone de grammaire couverte |
|---|---|
| `01_blocs_marks_tps_others` | les trois blocs dans l'ordre impose |
| `02_bloc_tps_en_premier` | `declarations -> bloc_tps opt_others` |
| `03_bloc_others_seul` | `declarations -> bloc_others` |
| `04_constantes_et_tableaux` | `const`, les quatre types, tableaux, constantes negatives |
| `05_sections_multiples_et_run` | `liste_sections`, appel `run` |
| `06_conditions_imbriquees` | `if/then/end`, `if/then/else/end`, imbrication |
| `07_boucles_foreach` | `foreach` simple et imbrique, bornes expressions |
| `08_lecture_ecriture` | `read` sur variable et element de tableau, `write` avec chaines |
| `09_classify_complet` | `under`, plusieurs `from`, `over` |
| `10_classify_minimal` | `classify` sans `under` ni `over`, seuil negatif |
| `11_priorites_operateurs` | les six niveaux de priorite, parentheses, `-` unaire, `not` |
| `12_commentaires` | `#` a toutes les positions |
| `13_sous_ensemble_slr` | programme du sous-ensemble SLR(1), pour le test croise |

### Programmes invalides (`ko\`) — 15 fichiers

Un seul type d'erreur par fichier, annonce avec sa position attendue en
commentaire en tete du fichier.

| Fichier | Erreur attendue |
|---|---|
| `01_point_virgule_manquant` | `;` manquant apres une affectation |
| `02_then_manquant` | `then` absent |
| `03_do_manquant` | `do` absent |
| `04_end_manquant` | un `end` manquant |
| `05_parenthese_non_fermee` | `)` manquante |
| `06_comparaison_non_associative` | `a < b < c` interdit par `%nonassoc` |
| `07_main_pas_en_dernier` | une section apres `section main` |
| `08_aucun_bloc_declaration` | aucun bloc de declaration |
| `09_classify_sans_from` | `classify` sans aucun cas `from` |
| `10_section_vide` | section sans instruction (`liste_instr` est non vide) |
| `11_ordre_des_blocs` | `others` avant `marks` |
| `12_point_final_manquant` | `.` final absent — **erreur en fin de fichier** |
| `13_entier_colle_identificateur` | `12abc`, refuse par la syntaxe et non par le lexique |
| `14_double_operateur` | `a + * b` |
| `15_erreurs_lexicales_seules` | 2 erreurs **lexicales**, structure syntaxique correcte |

`15_erreurs_lexicales_seules` merite un mot : sa structure est valide, seules
deux unites lexicales sont fautives. Il verifie que le verdict final tient
compte du compteur d'erreurs du lexique et pas seulement du retour de
`yyparse()`. Il documentait un bug ouvert dans un dossier `bugs\` a part ;
depuis le correctif 3 il passe, et il a rejoint la suite comptee.

### Test croise avec l'analyseur manuel

`ok\13_sous_ensemble_slr.course` appartient au sous-ensemble SLR(1) des
personnes 2 et 3. Il doit etre accepte par les deux analyseurs. **Ce test
croise n'est pas automatise**, et il ne peut pas l'etre pour l'instant :
l'analyseur manuel n'existe que sous la forme de la table generee
(`manual_parser_table.c/.h`) et d'un pilote de 18 lignes
(`src/Syntaxic/test_integration_table.c`). Il n'y a pas de module
`manual_parser.c`. C'est le point bloquant de la phase, voir §4.

---

## 3. Resultats

Execution du 09/12/2026, win_flex_bison 2.5.25 + gcc 8.1.0 (MinGW-W64).

| Mesure | Valeur |
|---|---|
| Conflits signales par Bison | **0** |
| Avertissements a la compilation | **0** |
| Tests `ok` reussis | **13 / 13** |
| Tests `ko` reussis | **15 / 15** |
| **Total** | **28 / 28** |
| Table SLR regeneree par `gen_table.py` | 46 etats, 0 conflit, sortie identique |
| Suite lexicale (`src/Lexical`, `mingw32-make tests`) | **37 / 37** |

### Diagnostics produits par les programmes refuses

Le format impose par l'enonce est respecte :
`File "...", line N, character C: syntax error`.

| Fichier | Position rapportee | Jeton fautif |
|---|---|---|
| `01_point_virgule_manquant` | line 8, character 5 | unexpected IDF |
| `02_then_manquant` | line 9, character 9 | unexpected MC_WRITE |
| `03_do_manquant` | line 9, character 9 | unexpected IDF |
| `04_end_manquant` | line 11, character 4 | unexpected POINT, expecting MC_END |
| `05_parenthese_non_fermee` | line 8, character 16 | unexpected PVIRG |
| `06_comparaison_non_associative` | line 11, character 16 | unexpected INF |
| `07_main_pas_en_dernier` | line 9, character 1 | unexpected MC_SECTION, expecting MC_END |
| `08_aucun_bloc_declaration` | line 3, character 1 | unexpected MC_BEGIN, expecting MC_MARKS or MC_TPS or MC_OTHERS |
| `09_classify_sans_from` | line 10, character 5 | unexpected MC_END |
| `10_section_vide` | line 7, character 1 | unexpected MC_END |
| `11_ordre_des_blocs` | line 5, character 1 | unexpected MC_MARKS |
| `12_point_final_manquant` | line 9, character 4 | unexpected end of file, expecting POINT |
| `13_entier_colle_identificateur` | line 7, character 12 | unexpected IDF |
| `14_double_operateur` | line 9, character 14 | unexpected MULT |
| `15_erreurs_lexicales_seules` | line 5, character 12 | lexical error: identificateur trop long |

Chaque position a ete verifiee a la main contre le fichier source : la ligne et
la colonne designent bien le **debut du jeton fautif**. Exemple sur
`06_comparaison_non_associative`, ligne 11 `    r := a < b < c;` : la colonne 16
est bien le second `<`.

`12_point_final_manquant` rapportait `line 10` sur un fichier de 9 lignes ;
corrige par le correctif 1. `09_classify_sans_from` et `11_ordre_des_blocs` ont
perdu leur partie `expecting ...` : c'est le seul effet de bord de la reprise
sur erreur, explique dans [CORRECTIFS_P5.md](CORRECTIFS_P5.md).

### Erreurs lexicales

Les erreurs lexicales sont signalees au bon endroit et l'analyse **continue**
apres chacune, conformement a l'enonce. Sur un fichier contenant un
identificateur trop long, un entier trop grand et une chaine non fermee, les
trois sont rapportees en une seule execution. Depuis le correctif 3, elles
entrent aussi dans le verdict final et dans le code de sortie :

```
File "...", line 5, character 12: lexical error: identificateur trop long: ...
File "...", line 8, character 10: lexical error: entier trop grand: 99999
Syntax analysis failed: program rejected: 2 lexical error(s), 0 syntax error(s).
```

---

## 4. Points ouverts

### Bloquant pour la phase : l'analyseur manuel est incomplet

Le sujet demande que chaque phase soit faite **deux fois**, a la main et avec un
outil, et que les deux versions soient comparees. Du cote manuel, la table
SLR(1) existe et se regenere (46 etats, 0 conflit), mais le module qui s'en
sert — `manual_parser.c`, avec la pile, la boucle decaler/reduire et le
signalement d'erreur — n'est pas ecrit. Tant qu'il manque :

- le test croise Bison contre SLR manuel ne peut pas tourner ;
- le livrable « analyse syntaxique faite a la main » est incomplet.

C'est la part de la personne 3. A trancher en equipe : qui l'ecrit, et quand.

### Pour la personne 4 (grammaire)

1. **Priorite de `not` et du moins unaire.** Le document de grammaire indique
   `%right MC_NOT UMOINS`, mais `syntax.y` ecrit `%precedence MC_NOT UMOINS`.
   Les deux ne sont pas equivalents en general. En pratique,
   `ok\11_priorites_operateurs.course` passe dans les deux cas, parce qu'un
   operateur unaire n'a pas d'associativite a exprimer : le point est a
   trancher pour la coherence entre le rapport et le code, pas parce qu'un test
   echoue.
2. **Sections vides.** `liste_instr` est non vide, donc `section x end` est
   refuse. C'est le comportement teste par `ko\10_section_vide.course`. A
   confirmer que c'est voulu.

### Signalement des erreurs : les cinq bugs sont corriges

Les cinq defauts trouves par l'execution ont ete corriges et verifies. Detail,
mesures avant/apres et procedure de retour en arriere dans
[CORRECTIFS_P5.md](CORRECTIFS_P5.md).

| # | Defaut | Etat |
|---|---|---|
| 1 | position fausse pour une erreur en fin de fichier (`line 10` sur 9 lignes) | corrige |
| 2 | aucune reprise sur erreur : seule la premiere erreur etait vue | corrige |
| 3 | verdict `program accepted` malgre des erreurs lexicales affichees | corrige |
| 4 | `syntax error:` affiche deux fois dans le meme message | corrige |
| 5 | verdict affiche avant les erreurs qu'il resume (bufferisation) | corrige |

### Divers, regle

- `src/Syntaxic/Makefile` avait une cible `test` cassee (elle cherchait les
  programmes d'exemple a cote du Makefile) : corrigee, elle pointe vers
  `tests/programmes/`. Le Makefile ne trouvait pas non plus `bison`/`flex` sous
  Windows et echouait sur un `CreateProcess failed` incomprehensible : il
  detecte maintenant `C:/winflexbison`.
- Un initialiseur incomplet dans `src/Lexical/main.c` provoquait un
  avertissement `-Wmissing-field-initializers` : corrige.
- Le projet est maintenant sous git, avec un depot distant.

---

## 5. Limites de cette phase

L'analyseur ne fait que de la **reconnaissance syntaxique**. Aucune regle
semantique n'est verifiee : identificateurs declares, double declaration, types
compatibles, type autorise dans chaque bloc, bornes de tableau, portee de `run`,
seuils croissants de `classify`. Les regles de `syntax.y` n'ont aucune action
semantique. La table des symboles et la generation de quadruplets ne sont pas
commencees ; `src/Semantique/symtab.h` et `src/CodeGen/quad.h` n'en sont que
les squelettes.
