# Folha rápida — Prova 2 (RN / Graduada / B)

Treinar no papel; conferir com:
```bash
gcc -std=c11 -o code/build/RN code/RN.c && ./code/build/RN compact
./code/build/RN 2024 compact
gcc -std=c11 -o code/build/BTREE code/BTREE.c && ./code/build/BTREE compact
./code/build/BTREE 2024 compact
```

## Graduada (posto)

| # | Regra |
|---|--------|
| (i) | externo → posto 0 |
| (ii) | pai de externo → posto 1 |
| (iii) | filho ≤ pai ≤ filho+1 |
| (iv) | avô > neto (posto sobe em 2 níveis) |

**A (posto→cor):** raiz N; mesmo posto do pai → R; senão N.  
**B (cor→posto):** R herda posto do filho; N = posto(filho)+1.  
Graduada ⇔ RN. \(h \le 2\lfloor\log(n+1)\rfloor\). Toda RN é AVL? **Não.**

## RN — inserção (novo R)

| Caso | Tio | Ação |
|------|-----|------|
| 1 | R | pai/tio→N, avô→R, sobe |
| 2 | N, zig-zag | rot no pai → vira 3 |
| 3 | N, linha | pai→N, avô→R, rot no avô |

Fim: raiz ← N.

## RN — remoção (débito se saiu N)

| Caso | Irmão | Ação |
|------|-------|------|
| 1 | R | irmão→N, pai→R, rot no pai |
| 2 | N, sobrinhos N | irmão→R, sobe débito |
| 3 | N, perto R / longe N | troca + rot no irmão → 4 |
| 4 | N, longe R | copia cor pai; pai/longe→N; rot no pai; fim |

## Árvore B (\(t=2\))

Cheio = 3 chaves; mín. não-raiz = 1; máx. 4 filhos.  
Inserção → **cisão** (mediana sobe). Remoção → **empresta** ou **fusão**.  
Raiz vazia com 1 filho → altura diminui.

## Sequências (desenhe, depois confira)

**A (clássica):** ins `16 7 19 6 12 20 10 13 9 18 17`  
- RN rem `16 12 10` → pré final `13N 7N 6N 9N 19N 17N 18R 20N`  
- B rem `19 13` → `[12] / [7] [18] / [6] [9 10] [16 17] [20]`

**B (provas 2023/2024):** ins `17 22 16 29 7 4 32 2 3 34 33 1`  
- RN rem `22 34 29` → pré final `7N 3N 2N 1R 4N 17N 16N 32N 33R`  
- B rem `34 7` → `[16] / [3] [29] / [1 2] [4] [17 22] [32 33]`
