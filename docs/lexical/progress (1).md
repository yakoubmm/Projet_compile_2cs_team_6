# Suivi du projet — Analyse lexicale et compilation

## Date

01/12/2026

## Ce qui a été fait

- **Personne 1 :** création de `analyse.h`, définition de l'interface commune et de l'alphabet abstrait.  
- **Personne 1 :** implémentation dans `afn.c` du stockage des transitions, de `nouvel_etat()`, `ajouter()`, `afficher_afn()` et `classe()`.  
- **Personne 1 :** création et exécution des tests principaux dans `test.c`.  
- **Personne 1 :** modification du nombre de classes de l'alphabet (`NB_CLASSES`) dans `analyse.h` pour prendre en considération les sauts de lignes.  
- **Personne 2 :** implémentation dans `afn.c` de la construction de Thompson : `symbole()`, `concat()`, `ou()` et `etoile()`. Pour la concaténation, l'état final du premier AFN et l'état initial du second sont fusionnés en un seul état, comme dans le cours (F1I2).  
- **Personne 2 :** création de `test_thompson.c`, qui construit et affiche les AFN de entier (`c c*`), identificateur (`l (l | c | _)*`), réel (`c c* . c c*`), affectation (`: =`) et intervalle (`. .`). Les tests de la personne 1 (`test.c`) passent toujours.  
- **Personne 2 :** dessin de l'AFN de entier obtenu par le programme (`docs/afn_entier.png`), pour la vérification à la main.  
- **Personne 3 :** implémentation dans `afd.c` de `epsilon_fermeture()` (avec une pile) et `transiter()` (sans fermeture : c'est `construire_afd()` qui l'appelle).  
- **Personne 4 :** implémentation dans `afd.c` de `construire_afd()` (construction par sous-ensembles) et `afficher_afd()`. L'état initial de l'AFD est l'état 0\.  
- **Personne 5 :** implémentation dans `main.c` de `reconnaitre()` (simulation de l'AFD global : 1 \= accepté, 0 \= rejeté), des expressions des six entités (entier, identificateur, réel, intervalle, affectation, comparaison) avec un AFD construit et copié par entité, de 37 tests mot par mot, et du découpage d'un texte avec la règle du plus long préfixe.  
- **Personne 5 :** création de `test_texte.txt` (texte d'exemple) et rédaction de la section 12 du rapport (analyse lexicale manuelle en C, avec les limites).  
- **Intégration :** les quatre fichiers `afn.c`, `afd.c`, `main.c` et `analyse.h` compilent ensemble sans avertissement. Les 37 tests réussissent (`37 / 37`), et l'AFN de entier affiché correspond au dessin `docs/afn_entier.png`.

## Remarques

- Les numéros d'états ne se suivent pas toujours (par exemple pas de q4 dans l'AFN de entier) : c'est normal, la concaténation fusionne deux états et un numéro n'est plus utilisé.  
- Il faut construire chaque morceau d'une expression dans une variable, de gauche à droite. En C, l'ordre d'évaluation des arguments d'une fonction n'est pas fixé.  
- Un AFN ne peut être utilisé qu'une seule fois : si un symbole apparaît deux fois dans l'expression, on appelle `symbole()` deux fois.  
- `src/AFD.c` est l'ancien automate construit à la main. Il doit être renommé (par exemple `afd_manuel.c`) et exclu de la compilation : sous Windows, `AFD.c` et `afd.c` ont le même nom, et il contient une autre fonction `classe()` et un autre `main()`.  
- L'AFD de `c c*` a 3 états et non 2 : les états 1 et 2 sont équivalents, mais la construction par sous-ensembles ne les fusionne pas. L'AFD est correct mais pas minimal (la minimisation n'est pas faite).  
- Dans le découpage d'un texte, `12a` donne l'entier `12` puis l'identificateur `a`. Le mot seul `12a` est rejeté par `reconnaitre()` avec l'AFD de entier.  
- Les espaces et tabulations sont dans la classe `x`. Pour analyser un texte complet, `main.c` les saute avant d'utiliser les AFD (fait par la personne 5).

## Compilation et tests

```
gcc afn.c test.c -o test_p1
./test_p1

gcc afn.c test_thompson.c -o test_thompson
./test_thompson

# programme complet (AFN -> AFD -> reconnaissance)
gcc afn.c afd.c main.c -o analyse
./analyse                  # tests et texte d'exemple
./analyse -v               # affiche aussi l'AFN et l'AFD de chaque entité
./analyse test_texte.txt   # analyse d'un fichier
```

Ce qui reste à faire et par qui

- **Étape C (analyse lexicale manuelle) :** terminée pour six entités. Non fait (voir la section 12 du rapport) : le commentaire `# ...`, la fusion de toutes les entités en un seul AFD, la minimisation, un analyseur d'expressions régulières écrites en texte.  
- **Toute l'équipe :** réaliser les étapes restantes du projet : analyse syntaxique, analyse sémantique, table des symboles et génération du code intermédiaire, conformément à la répartition décidée en équipe.