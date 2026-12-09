# Analyse syntaxique — erreurs, integration et tests (Personne 5)

Ce document couvre la part de la personne 5 : rendre l'analyseur Bison
construisible sous Windows, verifier le format des erreurs de syntaxe, et
fournir une suite de tests reproductible.

Il ne modifie rien dans `src/Syntaxic/` : la grammaire `syntax.y` (personne 4),
le lexique `lexic.l` et la table SLR(1) (personnes 2 et 3) restent inchanges.
Tout ce qui suit est ajoute dans `tests/syntaxique/`.

---

## 1. Construction sous Windows

`flex`, `bison` et `make` ne sont pas installes sur la machine de
developpement, et WSL2 ne demarre pas (la virtualisation materielle est
desactivee, conflit avec VMware Workstation). La solution retenue est
**win_flex_bison**, une archive autonome qui ne demande aucune installation.

1. Telecharger `win_flex_bison-latest.zip` depuis
   <https://github.com/lexxmark/winflexbison/releases>
2. Extraire dans `C:\winflexbison` (on doit obtenir `win_bison.exe` et `win_flex.exe`)
3. Lancer, depuis `src\test\syntaxic\` :

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

Le script lit `..\..\src\Syntaxic\syntax.y` et `..\..\src\Syntaxic\lexic.l`, et ecrit
`syntax.tab.c`, `syntax.tab.h`, `lex.yy.c` et `analyseur.exe` dans
`src\test\syntaxic\build\`. Le dossier `src\Syntaxic\` n'est jamais touche.

Si win_flex_bison est ailleurs :

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1 -Bison "D:\wfb\win_bison.exe" -Flex "D:\wfb\win_flex.exe"
```

### Point de controle : conflits de la grammaire

Bison est appele avec `-Wall -Wcounterexamples`. Le document de grammaire
affirmait que la grammaire n'a aucun conflit, sans que cela ait jamais ete
verifie par une execution.

**Verifie le 09/12/2026 : l'etape `[1/3]` n'affiche aucun message.** La
grammaire complete de `syntax.y` est donc bien LALR(1) sans conflit
shift/reduce ni reduce/reduce. Aucun `%expect` n'est utilise.

La compilation produit deux avertissements gcc, `'input' defined but not used`
et `'yyunput' defined but not used`. Ils portent sur du code genere
automatiquement par Flex, pas sur le code de l'equipe, et sont sans
consequence.

---

## 2. Suite de tests

```powershell
powershell -ExecutionPolicy Bypass -File .\run_tests.ps1
powershell -ExecutionPolicy Bypass -File .\run_tests.ps1 -Detail   # sortie complete des echecs
```

Regle : tout fichier de `ok\` doit sortir avec le code 0, tout fichier de `ko\`
avec un code different de 0. Le dossier `bugs\` contient des programmes qui
documentent un bug ouvert : ils sont executes et affiches a part, et ne sont
pas comptes dans le total. Le script affiche un tableau PASS/FAIL, puis la
liste des messages d'erreur produits par les tests `ko`, et retourne un code de
sortie utilisable dans un script.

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

### Programmes invalides (`ko\`) — 14 fichiers

Un seul type d'erreur par fichier, annonce en commentaire en tete du fichier.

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

### Test croise avec l'analyseur manuel

`ok\13_sous_ensemble_slr.course` appartient au sous-ensemble SLR(1) des
personnes 2 et 3. Il doit etre accepte par les deux analyseurs. Ce test croise
n'est pas encore automatise : l'analyseur manuel n'existe pour l'instant que
sous la forme du pilote `src/Syntaxic/test_integration_table.c`, il n'y a pas
encore de module `manual_parser.c`.

---

## 3. Resultats

Execution du 09/12/2026, win_flex_bison 2.5.25 + gcc 8.1.0 (MinGW-W64).

| Mesure | Valeur |
|---|---|
| Conflits signales par Bison | **0** |
| Tests `ok` reussis | **13 / 13** |
| Tests `ko` reussis | **14 / 14** |
| **Total** | **27 / 27** |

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
| `09_classify_sans_from` | line 10, character 5 | unexpected MC_END, expecting MC_FROM |
| `10_section_vide` | line 7, character 1 | unexpected MC_END |
| `11_ordre_des_blocs` | line 5, character 1 | unexpected MC_MARKS, expecting MC_BEGIN |
| `12_point_final_manquant` | line 10, character 4 | unexpected end of file, expecting POINT |
| `13_entier_colle_identificateur` | line 7, character 12 | unexpected IDF |
| `14_double_operateur` | line 9, character 14 | unexpected MULT |

Chaque position a ete verifiee a la main contre le fichier source : la ligne et
la colonne designent bien le **debut du jeton fautif**. Exemple sur
`06_comparaison_non_associative`, ligne 11 `    r := a < b < c;` : la colonne 16
est bien le second `<`.

Seul `12_point_final_manquant` est faux, voir le bug 2 ci-dessous.

### Erreurs lexicales

Verifie separement : les erreurs lexicales sont signalees au bon endroit et
l'analyse **continue** apres chacune, conformement a l'enonce. Sur un fichier
contenant un identificateur trop long, un entier trop grand et une chaine non
fermee, les trois sont rapportees en une seule execution.

## 4. Points ouverts

### Pour la personne 4 (grammaire)

1. **Priorite de `not` et du moins unaire.** Le document de grammaire indique
   `%right MC_NOT UMOINS`, mais `syntax.y` ecrit `%precedence MC_NOT UMOINS`.
   Les deux ne sont pas equivalents en general. En pratique, `ok	` passe
   dans les deux cas, parce qu'un operateur unaire n'a pas d'associativite a
   exprimer : le point est a trancher pour la coherence entre le rapport et le
   code, pas parce qu'un test echoue.
2. **Sections vides.** `liste_instr` est non vide, donc `section x end` est
   refuse. C'est le comportement teste par `ko\10_section_vide.course`. A
   confirmer que c'est voulu.

### Pour la personne 5 (suite du travail)

Les points ci-dessous ont ete **confirmes par l'execution**. Ils demandent de
modifier `syntax.y` et `lexic.l`, qui appartiennent aux personnes 3 et 4.

> **Un correctif est pret et teste, mais pas applique.** Voir
> `CORRECTIFS_P5.md` et `correctifs_p5.patch` : 7 blocs, +60 lignes, 0 conflit
> Bison, 27/27 tests toujours verts, `patch --dry-run` propre. A relire par
> l'equipe avant application.

1. **Reprise sur erreur — non faite.** `yyerror` n'est appele qu'une fois : la
   premiere erreur arrete l'analyse, les suivantes ne sont jamais vues. Il faut
   ajouter le jeton `error` de Bison. Points de resynchronisation proposes :
   `instr : error PVIRG`, `declaration : error PVIRG`,
   `section : MC_SECTION IDF error MC_END`.

2. **Position en fin de fichier — bug confirme.**
   `ko
_point_final_manquant.course` fait 9 lignes. L'analyseur rapporte
   `line 10, character 4`, c'est-a-dire une ligne qui n'existe pas. En effet,
   `yylex()` renvoie 0 a la fin du fichier sans passer par `YY_USER_ACTION` :
   `nb_ligne` et `col_debut` gardent la position laissee par le dernier saut de
   ligne. Attendu : `line 9, character 4`. Correction : une regle `<<EOF>>`
   dans `lexic.l`, ou un test `yychar == YYEOF` dans `yyerror`.

3. **Verdict final malhonnete — bug confirme.** Voir
   `bugs\01_erreurs_lexicales_seules.course` : un programme contenant 2 erreurs
   lexicales mais une structure correcte affiche
   `Syntax analysis successful: program accepted.` et retourne le code 0, alors
   que les 2 erreurs viennent d'etre affichees juste au-dessus. Le compteur
   `nb_erreur` du lexique n'est jamais consulte. Il doit entrer dans le verdict
   et dans le code de sortie.

4. **Message redondant.** Le format est
   `... : syntax error: syntax error, unexpected IDF` : le texte detaille de
   Bison (`%define parse.error detailed`) commence deja par `syntax error,`, et
   la chaine de `yyerror` le repete. A nettoyer.

5. **Ordre d'affichage.** La ligne de verdict part sur `stdout` et les
   diagnostics sur `stderr` ; quand la sortie est redirigee, le verdict
   apparait **avant** les erreurs qu'il resume. Un `fflush(stdout)` ou l'envoi
   du verdict sur `stderr` suffit a remettre les messages dans l'ordre.

### Divers

- `src/Syntaxic/Makefile` avait une cible `test` cassee (elle cherchait les
  programmes d'exemple a cote du Makefile). Corrigee lors de la mise en ordre
  du depot : elle pointe maintenant vers `tests/programmes/`. Sous Windows,
  `build.ps1` et `run_tests.ps1` restent la voie normale.
- Le projet n'est pas sous controle de version. A cinq, c'est un risque.

---

## 5. Limites de cette phase

L'analyseur ne fait que de la **reconnaissance syntaxique**. Aucune regle
semantique n'est verifiee : identificateurs declares, double declaration, types
compatibles, type autorise dans chaque bloc, bornes de tableau, portee de `run`,
seuils croissants de `classify`. Les regles de `syntax.y` n'ont aucune action
semantique. La table des symboles et la generation de quadruplets ne sont pas
commencees.
