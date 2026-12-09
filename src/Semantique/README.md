# Analyse semantique — a faire

Ce dossier est vide a part `symtab.h`. Rien n'est implemente.

## Ce que le sujet demande

> La table de symboles doit etre creee lors de la phase de l'analyse lexicale.
> Elle doit regrouper l'ensemble des variables et constantes definies par le
> programmeur [...] Il est demande de prevoir des procedures pour permettre de
> rechercher et d'inserer des elements dans la table de symboles. Les variables
> structurees de type tableau doivent aussi figurer dans la table.

## A ecrire

| Fichier | Contenu |
|---|---|
| `symtab.h` | **fait** — structure d'une entree, `rechercher()`, `inserer()` |
| `symtab.c` | liste chainee, les deux procedures, affichage de la table |
| `semantique.c` | les controles listes ci-dessous |

## Branchement

1. Dans `../Syntaxic/lexic.l`, regle `{idf}` : appeler `rechercher()` puis
   `inserer()` si absent. C'est ce que le sujet veut dire par « creee lors de
   la phase de l'analyse lexicale ».
2. Dans `../Syntaxic/syntax.y` : ajouter les actions semantiques aux regles.
   Elles sont actuellement toutes vides.

## Controles a implementer

Liste complete en section 6 de `../../docs/langage/description_du_langage.docx`.

- identificateur non declare
- double declaration
- type interdit dans le bloc (`tps int c[3]`)
- types incompatibles (`td := true;`, `if exam then`)
- modification d'une constante
- constante hors de la plage de `mark` (0 a 20)
- indice constant hors de `1..taille`
- tableau sans indice, variable simple avec indice
- division ou reste par zero
- `%` avec un operande non entier
- variable de `foreach` : doit etre `int`, et non modifiee dans la boucle
- seuils de `classify` croissants, `over` >= dernier `from`
- sections : `run` seulement dans `main`, section definie avant d'etre appelee,
  pas deux sections de meme nom, `main` presente et en dernier

## Format des messages

Le meme que pour les erreurs lexicales et syntaxiques :

```
File "Test", line 6, character 9: semantic error: identificateur non declare : x
```

Un **avertissement** (et non une erreur) pour les cas `under` / `over` d'un
`classify` qui ne peuvent jamais s'executer.
