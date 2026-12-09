#!/usr/bin/env python3
# ========================================================================
#   gen_table.py -- generateur des tables d'analyse SLR(1)
#
#   Projet : mini-compilateur du langage course
#            ESI, 2CSSIL 2026/2027, equipe 6
#   Phase  : 2. analyse syntaxique (version manuelle en C)
#   Auteur : personne 2
#
#   Calcule PREMIER et SUIVANT, la collection des items LR(0), puis les
#   tables ACTION et GOTO du sous-ensemble de 21 regles.
#
#   Produit, a cote de ce script, manual_parser_table.h et .c, et, dans
#   docs/syntaxique/, table_slr.md. Ces fichiers ne doivent jamais etre
#   modifies a la main : on modifie ce script, puis on relance
#
#       python gen_table.py
# ========================================================================

import os

# table_slr.md appartient a la documentation, pas au code source
_ICI = os.path.dirname(os.path.abspath(__file__))
DOC_TABLE = os.path.join(_ICI, "..", "..", "docs", "syntaxique", "table_slr.md")
from collections import OrderedDict

RULES = [
 ("S'", ["P"]),
 ("P", ["MC_COURSE","IDF","PVIRG","MC_OTHERS","LD","MC_BEGIN","MC_SECTION","MC_MAIN","LI","MC_END","MC_END","POINT"]),
 ("LD", ["LD","DEC"]), ("LD", ["DEC"]),
 ("DEC", ["TYPE","LV","PVIRG"]),
 ("TYPE", ["MC_INT"]), ("TYPE", ["MC_REAL"]),
 ("LV", ["LV","VIRG","IDF"]), ("LV", ["IDF"]),
 ("LI", ["LI","AFF"]), ("LI", ["AFF"]),
 ("AFF", ["IDF","AFFECT","E","PVIRG"]),
 ("E", ["E","PLUS","T"]), ("E", ["E","MOINS","T"]), ("E", ["T"]),
 ("T", ["T","MULT","F"]), ("T", ["T","DIV","F"]), ("T", ["F"]),
 ("F", ["PAR_OUV","E","PAR_FER"]), ("F", ["IDF"]), ("F", ["CST_INT"]), ("F", ["CST_REAL"]),
]
TERMS = ["MC_COURSE","IDF","PVIRG","MC_OTHERS","MC_BEGIN","MC_SECTION","MC_MAIN","MC_END","POINT",
         "MC_INT","MC_REAL","VIRG","AFFECT","PLUS","MOINS","MULT","DIV","PAR_OUV","PAR_FER",
         "CST_INT","CST_REAL","$"]          # $ = '#' fin de fichier
NONTERMS = ["P","LD","DEC","TYPE","LV","LI","AFF","E","T","F"]   # S' exclu des colonnes GOTO
ALLNT = ["S'"] + NONTERMS
assert len(TERMS)-1 == 21 and len(ALLNT) == 11

# ---------- FIRST / FOLLOW ----------
def first_of_nt():
    F = {n:set() for n in ALLNT}
    ch = True
    while ch:
        ch = False
        for l,r in RULES:
            x = r[0]
            add = F[x] if x in F else {x}
            if not add <= F[l]: F[l] |= add; ch = True
    return F
FIRST = first_of_nt()
FOLLOW = {n:set() for n in ALLNT}; FOLLOW["S'"].add("$")
ch = True
while ch:
    ch = False
    for l,r in RULES:
        for i,x in enumerate(r):
            if x in FOLLOW:
                if i+1 < len(r):
                    y = r[i+1]; add = FIRST[y] if y in FIRST else {y}
                else: add = FOLLOW[l]
                if not add <= FOLLOW[x]: FOLLOW[x] |= add; ch = True

# ---------- Collection LR(0) ----------
def closure(items):
    items = set(items); stack = list(items)
    while stack:
        r,d = stack.pop()
        rhs = RULES[r][1]
        if d < len(rhs) and rhs[d] in FIRST:
            for k,(l,_) in enumerate(RULES):
                if l == rhs[d] and (k,0) not in items:
                    items.add((k,0)); stack.append((k,0))
    return frozenset(items)

def goto(I, X):
    return closure({(r,d+1) for r,d in I if d < len(RULES[r][1]) and RULES[r][1][d] == X})

SYMS = ALLNT[1:] + TERMS[:-1]
I0 = closure({(0,0)})
states = [I0]; index = {I0:0}; trans = {}
i = 0
while i < len(states):
    I = states[i]
    for X in SYMS:
        J = goto(I, X)
        if J:
            if J not in index: index[J] = len(states); states.append(J)
            trans[(i,X)] = index[J]
    i += 1
N = len(states)

# ---------- Tables ----------
ACTION = [[("E",0)]*len(TERMS) for _ in range(N)]
GOTO = [[-1]*len(NONTERMS) for _ in range(N)]
conflicts = []
def put(s,a,e):
    c = TERMS.index(a)
    if ACTION[s][c] != ("E",0) and ACTION[s][c] != e: conflicts.append((s,a,ACTION[s][c],e))
    ACTION[s][c] = e
for s,I in enumerate(states):
    for r,d in I:
        rhs = RULES[r][1]
        if d < len(rhs):
            if rhs[d] in TERMS: put(s, rhs[d], ("S", trans[(s,rhs[d])]))
        elif r == 0: put(s,"$",("A",0))
        else:
            for a in FOLLOW[RULES[r][0]]: put(s,a,("R",r))
for (s,X),t in trans.items():
    if X in NONTERMS: GOTO[s][NONTERMS.index(X)] = t

print("Etats :", N, "| Conflits :", len(conflicts))
for c in conflicts: print("  CONFLIT", c)
print("Terminaux :", len(TERMS)-1, "+ # | Non-terminaux :", len(ALLNT))
for n in ALLNT: print(f"  SUIVANT({n}) =", sorted(FOLLOW[n]))

# ---------- Sortie C ----------
def cell(e): return {"E":"ERR","S":"SHIFT","R":"REDUCE","A":"ACCEPT"}[e[0]], e[1]
# ---------- en-tete normalise des fichiers engendres (docs/CONVENTIONS.md) ----------
def entete(nom, role):
    bar = "=" * 72
    L = [f"{nom} -- {role}", "",
         "Projet : mini-compilateur du langage course",
         "         ESI, 2CSSIL 2026/2027, equipe 6",
         "Phase  : 2. analyse syntaxique (version manuelle en C)",
         "Auteur : personne 2 (fichier ENGENDRE par gen_table.py)", "",
         "NE PAS MODIFIER A LA MAIN. Pour changer ce fichier, modifier",
         "gen_table.py puis relancer    python gen_table.py"]
    return ["/* " + bar] + ["   " + l if l else "" for l in L] + ["   " + bar + " */", ""]

h = entete("manual_parser_table.h", "tables ACTION et GOTO du sous-ensemble SLR(1)") +     ["#ifndef MANUAL_PARSER_TABLE_H","#define MANUAL_PARSER_TABLE_H","",
f"#define NB_STATES      {N}", f"#define NB_TERMINALS   {len(TERMS)}   /* 21 terminaux + # */",
f"#define NB_NONTERMS    {len(NONTERMS)}   /* sans S' */", f"#define NB_RULES       {len(RULES)}", "",
"enum { ERR = 0, SHIFT, REDUCE, ACCEPT };","",
"typedef struct { int action; int value; } ActionEntry;   /* value : etat (SHIFT) ou numero de regle (REDUCE) */","",
"/* Colonnes de ACTION (indices des terminaux) */","enum {"]
h += [f"    T_{t if t!='$' else 'EOF'} = {i}," for i,t in enumerate(TERMS)]
h += ["};","","/* Colonnes de GOTO (indices des non-terminaux) */","enum {"]
h += [f"    NT_{n} = {i}," for i,n in enumerate(NONTERMS)]
h += ["};","",
"extern const ActionEntry ACTION[NB_STATES][NB_TERMINALS];",
"extern const int GOTO[NB_STATES][NB_NONTERMS];",
"extern const int RULE_LHS[NB_RULES];   /* colonne GOTO du membre gauche (-1 pour la regle 0) */",
"extern const int RULE_LEN[NB_RULES];   /* longueur du membre droit : nombre de symboles a depiler */",
"extern const char *RULE_TEXT[NB_RULES];",
"extern const char *TERM_NAME[NB_TERMINALS];","",
"/* Convertit un code de token du lexique (tokens.h) en colonne de ACTION.",
"   0 = fin de fichier ; renvoie -1 si le token n'appartient pas au sous-ensemble. */",
"int token_to_col(int token);","","#endif"]
open("manual_parser_table.h","w",encoding="utf-8").write("\n".join(h)+"\n")

c = entete("manual_parser_table.c", "contenu des tables ACTION et GOTO") +     ['#include "manual_parser_table.h"','#include "tokens.h"','',
"const ActionEntry ACTION[NB_STATES][NB_TERMINALS] = {"]
for s in range(N):
    c.append("    {" + ",".join("{%s,%d}"%cell(e) for e in ACTION[s]) + "},  /* "+str(s)+" */")
c += ["};","","const int GOTO[NB_STATES][NB_NONTERMS] = {"]
for s in range(N): c.append("    {" + ",".join("%2d"%g for g in GOTO[s]) + "},  /* "+str(s)+" */")
c += ["};","",
"const int RULE_LHS[NB_RULES] = {" + ",".join(str(NONTERMS.index(l)) if l!="S'" else "-1" for l,_ in RULES) + "};",
"const int RULE_LEN[NB_RULES] = {" + ",".join(str(len(r)) for _,r in RULES) + "};","",
"const char *RULE_TEXT[NB_RULES] = {"]
c += ['    "%s -> %s",'%(l," ".join(r)) for l,r in RULES]
c += ["};","","const char *TERM_NAME[NB_TERMINALS] = {" + ",".join('"%s"'%("#" if t=="$" else t) for t in TERMS) + "};","",
"int token_to_col(int token)","{","    switch (token) {","    case 0: return T_EOF;"]
c += [f"    case {t}: return T_{t};" for t in TERMS[:-1]]
c += ["    default: return -1;","    }","}"]
open("manual_parser_table.c","w",encoding="utf-8").write("\n".join(c)+"\n")

# ---------- Doc ----------
d = ["# Table SLR(1) - sous-ensemble du manuel (Personne 2)","",
f"**{N} \u00e9tats, {len(conflicts)} conflit(s).**","",
"## Grammaire augment\u00e9e",""]
d += [f"{i:2d}. {l} \u2192 {' '.join(r)}" for i,(l,r) in enumerate(RULES)]
d += ["","## Ensembles PREMIER / SUIVANT","","| Non-terminal | PREMIER | SUIVANT |","|---|---|---|"]
for n in ALLNT: d.append(f"| {n} | {' '.join(sorted(FIRST[n]))} | {' '.join(sorted(x if x!='$' else '#' for x in FOLLOW[n]))} |")
d += ["","## Collection des items LR(0)",""]
def it(r,dd):
    l,rh = RULES[r]; return f"{l} \u2192 " + " ".join(rh[:dd]) + " \u2022 " + " ".join(rh[dd:])
for s,I in enumerate(states):
    d.append(f"**I{s}**  ")
    for r,dd in sorted(I): d.append(f"- {it(r,dd)}")
    tr = [f"{X}\u2192I{t}" for (ss,X),t in trans.items() if ss==s]
    if tr: d.append(f"- *transitions :* {', '.join(tr)}")
    d.append("")
d += ["## Table ACTION (s = shift, r = reduce, acc, vide = erreur)","","| \u00e9tat | "+" | ".join("#" if t=="$" else t for t in TERMS)+" |","|"+"---|"*(len(TERMS)+1)]
for s in range(N):
    d.append(f"| {s} | "+" | ".join({"E":"","S":f"s{e[1]}","R":f"r{e[1]}","A":"acc"}[e[0]] for e in ACTION[s])+" |")
d += ["","## Table GOTO","","| \u00e9tat | "+" | ".join(NONTERMS)+" |","|"+"---|"*(len(NONTERMS)+1)]
for s in range(N): d.append(f"| {s} | "+" | ".join("" if g<0 else str(g) for g in GOTO[s])+" |")
open(DOC_TABLE,"w",encoding="utf-8").write("\n".join(d)+"\n")
