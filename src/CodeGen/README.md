# Generation de code intermediaire — a faire

Ce dossier est vide a part `quad.h`. Rien n'est implemente.

## Ce que le sujet demande

> La generation du code intermediaire permet de transformer le code source en
> ensemble d'instructions elementaires proche du code objet sans etre pour
> autant specifique a une machine donnee. Il vous est demande de baser votre
> transformation sur le format quadruplets.

## A ecrire

| Fichier | Contenu |
|---|---|
| `quad.h` | **fait** — structure, generation, completion des sauts |
| `quad.c` | tableau de quadruplets, temporaires, etiquettes |

## Depend de

L'analyse semantique (`../Semantique/`) : il faut les types pour savoir quelle
operation engendrer, et la table des symboles pour les operandes.

## Points a traiter

- **expressions** : un temporaire par operation, en respectant les priorites
  deja resolues par la grammaire
- **affectation** : controle de plage pour les `mark` — la description du
  langage (section 3) demande un quadruplet de verification quand la valeur
  n'est connue qu'a l'execution
- **`if` / `else`** : saut conditionnel, saut en avant a completer
- **`foreach i in a..b`** : initialisation, test, corps, increment, saut arriere
- **`classify`** : la cascade de comparaisons, dans l'ordre `over`, puis
  `under`, puis le dernier `from` inferieur ou egal a la valeur
- **`run`** : appel de section
- **`read` / `write`** : quadruplets d'entree / sortie

## Conversions

Un `int` vers un `real` et un `mark` vers un `real` sont implicites : prevoir
un quadruplet de conversion plutot que de melanger les types.
