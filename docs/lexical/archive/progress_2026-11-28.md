# Suivi du projet — Analyse lexicale et compilation

## Date

28/11/2026

## Ce qui a été fait

- **Personne 1 :** création de `analyse.h`, définition de l'interface commune et de l'alphabet abstrait.  
- **Personne 1 :** implémentation dans `afn.c` du stockage des transitions, de `nouvel_etat()`, `ajouter()`, `afficher_afn()` et `classe()`.  
- **Personne 1 :** création et exécution des tests principaux dans `test.c`.  
- **Personne 1 :** modification du nombre de classes de l'alphabet (`NB_CLASSES`) dans `analyse.h` pour prendre en considération les sauts de lignes.
- **Personne 2 :** implémentation dans `afn.c` de la construction de Thompson : `symbole()`, `concat()`, `ou()` et `etoile()`. Pour la concaténation, l'état final du premier AFN et l'état initial du second sont fusionnés en un seul état, comme dans le cours (F1I2).
- **Personne 2 :** création de `test_thompson.c`, qui construit et affiche les AFN de entier (`c c*`), identificateur (`l (l | c | _)*`), réel (`c c* . c c*`), affectation (`: =`) et intervalle (`. .`). Les tests de la personne 1 (`test.c`) passent toujours.
- **Personne 2 :** dessin de l'AFN de entier obtenu par le programme (`docs/afn_entier.png`), pour la vérification à la main.

## Remarques

- Les numéros d'états ne se suivent pas toujours (par exemple pas de q4 dans l'AFN de entier) : c'est normal, la concaténation fusionne deux états et un numéro n'est plus utilisé.
- Il faut construire chaque morceau d'une expression dans une variable, de gauche à droite. En C, l'ordre d'évaluation des arguments d'une fonction n'est pas fixé.
- Un AFN ne peut être utilisé qu'une seule fois : si un symbole apparaît deux fois dans l'expression, on appelle `symbole()` deux fois.
- `src/AFD.c` est l'ancien automate construit à la main. Il doit être renommé (par exemple `afd_manuel.c`) et exclu de la compilation : sous Windows, `AFD.c` et le futur `afd.c` ont le même nom, et il contient une autre fonction `classe()`.
- Les espaces et tabulations sont dans la classe `x`. Pour analyser un texte complet, il faudra les sauter avant d'utiliser l'AFD (personne 5).

## Compilation et tests

```
gcc afn.c test.c -o test_p1
./test_p1

gcc afn.c test_thompson.c -o test_thompson
./test_thompson
```

## Ce qui reste à faire et par qui

- **Personne 3 :** implémenter `epsilon_fermeture()` et `transiter()`. Peut tester tout de suite avec les AFN de `test_thompson.c`.  
- **Personne 4 :** implémenter la construction et l'affichage de l'AFD : `construire_afd()` et `afficher_afd()`.  
- **Personne 5 :** implémenter `reconnaitre()`, créer `main.c` et préparer les tests.  
- **Toute l'équipe :** intégrer les modules et vérifier leur compatibilité.  
- **Toute l'équipe :** réaliser les étapes restantes du projet : analyse lexicale, analyse syntaxique, analyse sémantique, table des symboles et génération du code intermédiaire, conformément à la répartition décidée en équipe.
