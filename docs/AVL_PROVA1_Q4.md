# Resolução — Prova 1, Questão 4 (AVL)

Convenção do professor: campo `bal` (mesmo sinal de \(altura(dir)-altura(esq)\)).  
Rotinas: **InserirAVL** + **Caso1** (EE/ED) + **Caso2** (DD/DE).  
Sequência: **11, 16, 17, 9, 7, 10, 13, 19, 12, 14, 15, 18, 20**  
Depois: remover **12**, depois **9**.

Validado com [`code/AVL.c`](../code/AVL.c) (`pre+bal` = pré-ordem com `bal` entre parênteses).

---

## Parte A — Inserções

### 1) Inserir 11
```
11
```
Sem rotação.

### 2) Inserir 16
```
  11
    \
    16
```
`bal(11)=+1`. OK.

### 3) Inserir 17 — **simples esquerda (DD)**
Antes do balanceamento:
```
  11          bal(11)=+2
    \         bal(16)=+1  → Caso2 (DD)
    16
      \
      17
```
Rotação simples esquerda em **11**:
```
    16
   /  \
 11    17
```
pre+bal: `16(0) 11(0) 17(0)`

### 4) Inserir 9
```
    16
   /  \
 11    17
 /
9
```
OK.

### 5) Inserir 7 — **simples direita (EE)**
Antes:
```
      16
     /  \
   11    17
   /
  9
 /
7
```
`bal(11)` ia a `-2`, `bal(9)=-1` → **Caso1** (EE). Simples direita em **11**:
```
      16
     /  \
    9    17
   / \
  7  11
```
pre+bal: `16(-1) 9(0) 7(0) 11(0) 17(0)`

### 6) Inserir 10 — **dupla ED**
Antes:
```
      16
     /  \
    9    17
   / \
  7  11
     /
   10
```
`bal(16)` ia a `-2`, `bal(9)=+1` → **Caso1** (ED).  
1) esquerda em **9** → 2) direita em **16**:
```
      11
     /  \
    9    16
   / \     \
  7  10    17
```
pre+bal: `11(0) 9(0) 7(0) 10(0) 16(1) 17(0)`

### 7) Inserir 13
```
      11
     /  \
    9    16
   / \   / \
  7  10 13  17
```
OK.

### 8) Inserir 19
```
      11
     /  \
    9    16
   / \   / \
  7  10 13  17
              \
              19
```
OK.

### 9) Inserir 12
```
        11
       /  \
      9    16
     / \   / \
    7  10 13  17
         /      \
       12       19
```
OK.

### 10) Inserir 14
```
        11
       /  \
      9    16
     / \   / \
    7  10 13  17
         / \    \
       12  14   19
```
OK.

### 11) Inserir 15 — **dupla DE**
Antes:
```
        11
       /  \
      9    16
     / \   / \
    7  10 13  17
         / \    \
       12  14   19
             \
             15
```
`bal(11)` ia a `+2`, `bal(16)=-1` → **Caso2** (DE).  
1) direita em **16** → 2) esquerda em **11**:
```
          13
         /  \
       11    16
      / \    / \
     9  12 14  17
    / \      \   \
   7  10     15  19
```
pre+bal: `13(0) 11(-1) 9(0) 7(0) 10(0) 12(0) 16(0) 14(1) 15(0) 17(1) 19(0)`

### 12) Inserir 18
18 entra entre 17 e 19; depois de reorganizar filhos de 17/19:
```
          13
         /  \
       11    16
      / \    / \
     9  12 14  18
    / \      \ / \
   7  10    15 17 19
```
( equivalente em pre+bal do programa: `13(0) ... 18(0) 17(0) 19(0)` )  
Sem desbalanceamento na raiz.

### 13) Inserir 20
```
          13
         /  \
       11    16
      / \    / \
     9  12 14  18
    / \      \ / \
   7  10    15 17 19
                    \
                    20
```
pre+bal final da inserção:  
`13(1) 11(-1) 9(0) 7(0) 10(0) 12(0) 16(1) 14(1) 15(0) 18(1) 17(0) 19(1) 20(0)`

**Árvore após todas as inserções (pré-ordem):**  
`13 11 9 7 10 12 16 14 15 18 17 19 20`  
**In-ordem:** `7 9 10 11 12 13 14 15 16 17 18 19 20`

---

## Parte B — Remoções

### Remover 12 — **simples direita (EE) em 11**
12 é folha (filho direito de 11). Após tirar 12:
```
        13
       /  \
      11   16
      /    ...
     9
    / \
   7  10
```
`bal(11)` ia a `-2`, `bal(9)=0` → **Caso1** remoção (EE). Simples direita em **11**:
```
          13
         /  \
        9    16
       / \   / \
      7  11 14  18
         /    \ / \
        10   15 17 19
                     \
                     20
```
pre+bal: `13(1) 9(1) 7(0) 11(-1) 10(0) 16(1) 14(1) 15(0) 18(1) 17(0) 19(1) 20(0)`

### Remover 9 — sucessor + **simples esquerda (DD) em 13**
9 tem dois filhos. Sucessor em-ordem = **10**.  
Copia 10 para o lugar de 9 e remove a folha/nó 10:
```
          13
         /  \
       10    16
       / \   ...
      7  11
```
Agora `bal(13)` ia a `+2`, `bal(16)≥0` → **Caso2** remoção (DD). Simples esquerda em **13**:
```
            16
           /  \
         13    18
         / \   / \
       10  14 17 19
       / \   \     \
      7  11  15    20
```
pre+bal: `16(0) 13(0) 10(0) 7(0) 11(0) 14(1) 15(0) 18(1) 17(0) 19(1) 20(0)`

---

## Resposta final

| Momento | Raiz | Pré-ordem | In-ordem |
|---------|------|-----------|----------|
| Após inserções | 13 | `13 11 9 7 10 12 16 14 15 18 17 19 20` | `7 9 10 11 12 13 14 15 16 17 18 19 20` |
| Após remover 12 | 13 | `13 9 7 11 10 16 14 15 18 17 19 20` | `7 9 10 11 13 14 15 16 17 18 19 20` |
| Após remover 9 | **16** | `16 13 10 7 11 14 15 18 17 19 20` | `7 10 11 13 14 15 16 17 18 19 20` |

### Rotações que caíram na prova
1. Inserir **17** → Caso2 / DD (simples esquerda)  
2. Inserir **7** → Caso1 / EE (simples direita)  
3. Inserir **10** → Caso1 / ED (dupla)  
4. Inserir **15** → Caso2 / DE (dupla)  
5. Remover **12** → Caso1 rem / EE  
6. Remover **9** → Caso2 rem / DD (após substituição pelo sucessor)

Para repetir no terminal:
```bash
gcc -std=c11 -o code/build/AVL code/AVL.c && ./code/build/AVL
```
