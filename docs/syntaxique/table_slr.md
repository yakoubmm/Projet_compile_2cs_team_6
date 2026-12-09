# Table SLR(1) - sous-ensemble du manuel (Personne 2)

**46 états, 0 conflit(s).**

## Grammaire augmentée

 0. S' → P
 1. P → MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT
 2. LD → LD DEC
 3. LD → DEC
 4. DEC → TYPE LV PVIRG
 5. TYPE → MC_INT
 6. TYPE → MC_REAL
 7. LV → LV VIRG IDF
 8. LV → IDF
 9. LI → LI AFF
10. LI → AFF
11. AFF → IDF AFFECT E PVIRG
12. E → E PLUS T
13. E → E MOINS T
14. E → T
15. T → T MULT F
16. T → T DIV F
17. T → F
18. F → PAR_OUV E PAR_FER
19. F → IDF
20. F → CST_INT
21. F → CST_REAL

## Ensembles PREMIER / SUIVANT

| Non-terminal | PREMIER | SUIVANT |
|---|---|---|
| S' | MC_COURSE | # |
| P | MC_COURSE | # |
| LD | MC_INT MC_REAL | MC_BEGIN MC_INT MC_REAL |
| DEC | MC_INT MC_REAL | MC_BEGIN MC_INT MC_REAL |
| TYPE | MC_INT MC_REAL | IDF |
| LV | IDF | PVIRG VIRG |
| LI | IDF | IDF MC_END |
| AFF | IDF | IDF MC_END |
| E | CST_INT CST_REAL IDF PAR_OUV | MOINS PAR_FER PLUS PVIRG |
| T | CST_INT CST_REAL IDF PAR_OUV | DIV MOINS MULT PAR_FER PLUS PVIRG |
| F | CST_INT CST_REAL IDF PAR_OUV | DIV MOINS MULT PAR_FER PLUS PVIRG |

## Collection des items LR(0)

**I0**  
- S' →  • P
- P →  • MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT
- *transitions :* P→I1, MC_COURSE→I2

**I1**  
- S' → P • 

**I2**  
- P → MC_COURSE • IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT
- *transitions :* IDF→I3

**I3**  
- P → MC_COURSE IDF • PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT
- *transitions :* PVIRG→I4

**I4**  
- P → MC_COURSE IDF PVIRG • MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT
- *transitions :* MC_OTHERS→I5

**I5**  
- P → MC_COURSE IDF PVIRG MC_OTHERS • LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT
- LD →  • LD DEC
- LD →  • DEC
- DEC →  • TYPE LV PVIRG
- TYPE →  • MC_INT
- TYPE →  • MC_REAL
- *transitions :* LD→I6, DEC→I7, TYPE→I8, MC_INT→I9, MC_REAL→I10

**I6**  
- P → MC_COURSE IDF PVIRG MC_OTHERS LD • MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT
- LD → LD • DEC
- DEC →  • TYPE LV PVIRG
- TYPE →  • MC_INT
- TYPE →  • MC_REAL
- *transitions :* DEC→I11, TYPE→I8, MC_BEGIN→I12, MC_INT→I9, MC_REAL→I10

**I7**  
- LD → DEC • 

**I8**  
- DEC → TYPE • LV PVIRG
- LV →  • LV VIRG IDF
- LV →  • IDF
- *transitions :* LV→I13, IDF→I14

**I9**  
- TYPE → MC_INT • 

**I10**  
- TYPE → MC_REAL • 

**I11**  
- LD → LD DEC • 

**I12**  
- P → MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN • MC_SECTION MC_MAIN LI MC_END MC_END POINT
- *transitions :* MC_SECTION→I15

**I13**  
- DEC → TYPE LV • PVIRG
- LV → LV • VIRG IDF
- *transitions :* PVIRG→I16, VIRG→I17

**I14**  
- LV → IDF • 

**I15**  
- P → MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION • MC_MAIN LI MC_END MC_END POINT
- *transitions :* MC_MAIN→I18

**I16**  
- DEC → TYPE LV PVIRG • 

**I17**  
- LV → LV VIRG • IDF
- *transitions :* IDF→I19

**I18**  
- P → MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN • LI MC_END MC_END POINT
- LI →  • LI AFF
- LI →  • AFF
- AFF →  • IDF AFFECT E PVIRG
- *transitions :* LI→I20, AFF→I21, IDF→I22

**I19**  
- LV → LV VIRG IDF • 

**I20**  
- P → MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI • MC_END MC_END POINT
- LI → LI • AFF
- AFF →  • IDF AFFECT E PVIRG
- *transitions :* AFF→I23, IDF→I22, MC_END→I24

**I21**  
- LI → AFF • 

**I22**  
- AFF → IDF • AFFECT E PVIRG
- *transitions :* AFFECT→I25

**I23**  
- LI → LI AFF • 

**I24**  
- P → MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END • MC_END POINT
- *transitions :* MC_END→I26

**I25**  
- AFF → IDF AFFECT • E PVIRG
- E →  • E PLUS T
- E →  • E MOINS T
- E →  • T
- T →  • T MULT F
- T →  • T DIV F
- T →  • F
- F →  • PAR_OUV E PAR_FER
- F →  • IDF
- F →  • CST_INT
- F →  • CST_REAL
- *transitions :* E→I27, T→I28, F→I29, IDF→I30, PAR_OUV→I31, CST_INT→I32, CST_REAL→I33

**I26**  
- P → MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END • POINT
- *transitions :* POINT→I34

**I27**  
- AFF → IDF AFFECT E • PVIRG
- E → E • PLUS T
- E → E • MOINS T
- *transitions :* PVIRG→I35, PLUS→I36, MOINS→I37

**I28**  
- E → T • 
- T → T • MULT F
- T → T • DIV F
- *transitions :* MULT→I38, DIV→I39

**I29**  
- T → F • 

**I30**  
- F → IDF • 

**I31**  
- E →  • E PLUS T
- E →  • E MOINS T
- E →  • T
- T →  • T MULT F
- T →  • T DIV F
- T →  • F
- F →  • PAR_OUV E PAR_FER
- F → PAR_OUV • E PAR_FER
- F →  • IDF
- F →  • CST_INT
- F →  • CST_REAL
- *transitions :* E→I40, T→I28, F→I29, IDF→I30, PAR_OUV→I31, CST_INT→I32, CST_REAL→I33

**I32**  
- F → CST_INT • 

**I33**  
- F → CST_REAL • 

**I34**  
- P → MC_COURSE IDF PVIRG MC_OTHERS LD MC_BEGIN MC_SECTION MC_MAIN LI MC_END MC_END POINT • 

**I35**  
- AFF → IDF AFFECT E PVIRG • 

**I36**  
- E → E PLUS • T
- T →  • T MULT F
- T →  • T DIV F
- T →  • F
- F →  • PAR_OUV E PAR_FER
- F →  • IDF
- F →  • CST_INT
- F →  • CST_REAL
- *transitions :* T→I41, F→I29, IDF→I30, PAR_OUV→I31, CST_INT→I32, CST_REAL→I33

**I37**  
- E → E MOINS • T
- T →  • T MULT F
- T →  • T DIV F
- T →  • F
- F →  • PAR_OUV E PAR_FER
- F →  • IDF
- F →  • CST_INT
- F →  • CST_REAL
- *transitions :* T→I42, F→I29, IDF→I30, PAR_OUV→I31, CST_INT→I32, CST_REAL→I33

**I38**  
- T → T MULT • F
- F →  • PAR_OUV E PAR_FER
- F →  • IDF
- F →  • CST_INT
- F →  • CST_REAL
- *transitions :* F→I43, IDF→I30, PAR_OUV→I31, CST_INT→I32, CST_REAL→I33

**I39**  
- T → T DIV • F
- F →  • PAR_OUV E PAR_FER
- F →  • IDF
- F →  • CST_INT
- F →  • CST_REAL
- *transitions :* F→I44, IDF→I30, PAR_OUV→I31, CST_INT→I32, CST_REAL→I33

**I40**  
- E → E • PLUS T
- E → E • MOINS T
- F → PAR_OUV E • PAR_FER
- *transitions :* PLUS→I36, MOINS→I37, PAR_FER→I45

**I41**  
- E → E PLUS T • 
- T → T • MULT F
- T → T • DIV F
- *transitions :* MULT→I38, DIV→I39

**I42**  
- E → E MOINS T • 
- T → T • MULT F
- T → T • DIV F
- *transitions :* MULT→I38, DIV→I39

**I43**  
- T → T MULT F • 

**I44**  
- T → T DIV F • 

**I45**  
- F → PAR_OUV E PAR_FER • 

## Table ACTION (s = shift, r = reduce, acc, vide = erreur)

| état | MC_COURSE | IDF | PVIRG | MC_OTHERS | MC_BEGIN | MC_SECTION | MC_MAIN | MC_END | POINT | MC_INT | MC_REAL | VIRG | AFFECT | PLUS | MOINS | MULT | DIV | PAR_OUV | PAR_FER | CST_INT | CST_REAL | # |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | s2 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 1 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | acc |
| 2 |  | s3 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 3 |  |  | s4 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 4 |  |  |  | s5 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 5 |  |  |  |  |  |  |  |  |  | s9 | s10 |  |  |  |  |  |  |  |  |  |  |  |
| 6 |  |  |  |  | s12 |  |  |  |  | s9 | s10 |  |  |  |  |  |  |  |  |  |  |  |
| 7 |  |  |  |  | r3 |  |  |  |  | r3 | r3 |  |  |  |  |  |  |  |  |  |  |  |
| 8 |  | s14 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 9 |  | r5 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 10 |  | r6 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 11 |  |  |  |  | r2 |  |  |  |  | r2 | r2 |  |  |  |  |  |  |  |  |  |  |  |
| 12 |  |  |  |  |  | s15 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 13 |  |  | s16 |  |  |  |  |  |  |  |  | s17 |  |  |  |  |  |  |  |  |  |  |
| 14 |  |  | r8 |  |  |  |  |  |  |  |  | r8 |  |  |  |  |  |  |  |  |  |  |
| 15 |  |  |  |  |  |  | s18 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 16 |  |  |  |  | r4 |  |  |  |  | r4 | r4 |  |  |  |  |  |  |  |  |  |  |  |
| 17 |  | s19 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 18 |  | s22 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 19 |  |  | r7 |  |  |  |  |  |  |  |  | r7 |  |  |  |  |  |  |  |  |  |  |
| 20 |  | s22 |  |  |  |  |  | s24 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 21 |  | r10 |  |  |  |  |  | r10 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 22 |  |  |  |  |  |  |  |  |  |  |  |  | s25 |  |  |  |  |  |  |  |  |  |
| 23 |  | r9 |  |  |  |  |  | r9 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 24 |  |  |  |  |  |  |  | s26 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 25 |  | s30 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | s31 |  | s32 | s33 |  |
| 26 |  |  |  |  |  |  |  |  | s34 |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 27 |  |  | s35 |  |  |  |  |  |  |  |  |  |  | s36 | s37 |  |  |  |  |  |  |  |
| 28 |  |  | r14 |  |  |  |  |  |  |  |  |  |  | r14 | r14 | s38 | s39 |  | r14 |  |  |  |
| 29 |  |  | r17 |  |  |  |  |  |  |  |  |  |  | r17 | r17 | r17 | r17 |  | r17 |  |  |  |
| 30 |  |  | r19 |  |  |  |  |  |  |  |  |  |  | r19 | r19 | r19 | r19 |  | r19 |  |  |  |
| 31 |  | s30 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | s31 |  | s32 | s33 |  |
| 32 |  |  | r20 |  |  |  |  |  |  |  |  |  |  | r20 | r20 | r20 | r20 |  | r20 |  |  |  |
| 33 |  |  | r21 |  |  |  |  |  |  |  |  |  |  | r21 | r21 | r21 | r21 |  | r21 |  |  |  |
| 34 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | r1 |
| 35 |  | r11 |  |  |  |  |  | r11 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 36 |  | s30 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | s31 |  | s32 | s33 |  |
| 37 |  | s30 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | s31 |  | s32 | s33 |  |
| 38 |  | s30 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | s31 |  | s32 | s33 |  |
| 39 |  | s30 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | s31 |  | s32 | s33 |  |
| 40 |  |  |  |  |  |  |  |  |  |  |  |  |  | s36 | s37 |  |  |  | s45 |  |  |  |
| 41 |  |  | r12 |  |  |  |  |  |  |  |  |  |  | r12 | r12 | s38 | s39 |  | r12 |  |  |  |
| 42 |  |  | r13 |  |  |  |  |  |  |  |  |  |  | r13 | r13 | s38 | s39 |  | r13 |  |  |  |
| 43 |  |  | r15 |  |  |  |  |  |  |  |  |  |  | r15 | r15 | r15 | r15 |  | r15 |  |  |  |
| 44 |  |  | r16 |  |  |  |  |  |  |  |  |  |  | r16 | r16 | r16 | r16 |  | r16 |  |  |  |
| 45 |  |  | r18 |  |  |  |  |  |  |  |  |  |  | r18 | r18 | r18 | r18 |  | r18 |  |  |  |

## Table GOTO

| état | P | LD | DEC | TYPE | LV | LI | AFF | E | T | F |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 | 1 |  |  |  |  |  |  |  |  |  |
| 1 |  |  |  |  |  |  |  |  |  |  |
| 2 |  |  |  |  |  |  |  |  |  |  |
| 3 |  |  |  |  |  |  |  |  |  |  |
| 4 |  |  |  |  |  |  |  |  |  |  |
| 5 |  | 6 | 7 | 8 |  |  |  |  |  |  |
| 6 |  |  | 11 | 8 |  |  |  |  |  |  |
| 7 |  |  |  |  |  |  |  |  |  |  |
| 8 |  |  |  |  | 13 |  |  |  |  |  |
| 9 |  |  |  |  |  |  |  |  |  |  |
| 10 |  |  |  |  |  |  |  |  |  |  |
| 11 |  |  |  |  |  |  |  |  |  |  |
| 12 |  |  |  |  |  |  |  |  |  |  |
| 13 |  |  |  |  |  |  |  |  |  |  |
| 14 |  |  |  |  |  |  |  |  |  |  |
| 15 |  |  |  |  |  |  |  |  |  |  |
| 16 |  |  |  |  |  |  |  |  |  |  |
| 17 |  |  |  |  |  |  |  |  |  |  |
| 18 |  |  |  |  |  | 20 | 21 |  |  |  |
| 19 |  |  |  |  |  |  |  |  |  |  |
| 20 |  |  |  |  |  |  | 23 |  |  |  |
| 21 |  |  |  |  |  |  |  |  |  |  |
| 22 |  |  |  |  |  |  |  |  |  |  |
| 23 |  |  |  |  |  |  |  |  |  |  |
| 24 |  |  |  |  |  |  |  |  |  |  |
| 25 |  |  |  |  |  |  |  | 27 | 28 | 29 |
| 26 |  |  |  |  |  |  |  |  |  |  |
| 27 |  |  |  |  |  |  |  |  |  |  |
| 28 |  |  |  |  |  |  |  |  |  |  |
| 29 |  |  |  |  |  |  |  |  |  |  |
| 30 |  |  |  |  |  |  |  |  |  |  |
| 31 |  |  |  |  |  |  |  | 40 | 28 | 29 |
| 32 |  |  |  |  |  |  |  |  |  |  |
| 33 |  |  |  |  |  |  |  |  |  |  |
| 34 |  |  |  |  |  |  |  |  |  |  |
| 35 |  |  |  |  |  |  |  |  |  |  |
| 36 |  |  |  |  |  |  |  |  | 41 | 29 |
| 37 |  |  |  |  |  |  |  |  | 42 | 29 |
| 38 |  |  |  |  |  |  |  |  |  | 43 |
| 39 |  |  |  |  |  |  |  |  |  | 44 |
| 40 |  |  |  |  |  |  |  |  |  |  |
| 41 |  |  |  |  |  |  |  |  |  |  |
| 42 |  |  |  |  |  |  |  |  |  |  |
| 43 |  |  |  |  |  |  |  |  |  |  |
| 44 |  |  |  |  |  |  |  |  |  |  |
| 45 |  |  |  |  |  |  |  |  |  |  |
