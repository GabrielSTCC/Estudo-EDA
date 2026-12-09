# Q5 — Árvore B ordem 2 (\(t=2\)): inserções e remoções

**Parâmetros (\(t=2\)):** máx. **3** chaves por nó; mín. **1** chave em não-raiz; máx. **4** filhos.  
**Cisão:** quando o nó está cheio (3 chaves) — cisão antecipada no caminho (estilo Cormen / `code/BTREE.c`).  
**Mediana que sobe:** a chave do meio.

**Sequência de inserção:** `17, 22, 16, 29, 7, 4, 32, 2, 3, 34, 33, 1`  
**Remoções:** `34`, depois `7`.

Convenção ASCII: chaves entre `[ ]`; `|` separa chaves no mesmo nó.

---

## 1) Inserções (passo a passo)

### Inserir **17**

```
[17]
```

### Inserir **22**

```
[17 | 22]
```

### Inserir **16**

```
[16 | 17 | 22]
```

*(nó raiz cheio — próxima inserção força cisão)*

### Inserir **29** — **CISÃO** da raiz

Raiz cheia `[16 | 17 | 22]`. Mediana **17** sobe; esquerda `[16]`, direita `[22]`; depois **29** entra à direita.

```
ANTES (raiz cheia):     [16 | 17 | 22]

DEPOIS da cisão + 29:

          [17]
         /    \
      [16]    [22 | 29]
```

### Inserir **7**

Desce à esquerda de 17 → folha `[16]`.

```
          [17]
         /    \
   [7 | 16]   [22 | 29]
```

### Inserir **4**

Mesma folha esquerda.

```
          [17]
         /    \
 [4 | 7 | 16]  [22 | 29]
```

### Inserir **32**

Folha direita.

```
          [17]
         /    \
 [4 | 7 | 16]  [22 | 29 | 32]
```

*(folha direita cheia; folha esquerda também cheia)*

### Inserir **2** — **CISÃO** da folha esquerda

Caminho: raiz `[17]` (não cheia) → filho esquerdo `[4 | 7 | 16]` **cheio** → cisão antes de descer.  
Mediana **7** sobe para o pai; esquerda `[4]`, direita `[16]`; depois **2** entra em `[4]`.

```
ANTES:

          [17]
         /    \
 [4 | 7 | 16]  [22 | 29 | 32]

DEPOIS da cisão + 2:

           [7 | 17]
          /   |    \
     [2 | 4] [16]  [22 | 29 | 32]
```

### Inserir **3**

Folha `[2 | 4]`.

```
           [7 | 17]
          /   |    \
 [2 | 3 | 4] [16]  [22 | 29 | 32]
```

### Inserir **34** — **CISÃO** da folha direita

Caminho: raiz → filho direito `[22 | 29 | 32]` **cheio** → cisão.  
Mediana **29** sobe; esquerda `[22]`, direita `[32]`; depois **34** entra à direita.

```
ANTES:

           [7 | 17]
          /   |    \
 [2 | 3 | 4] [16]  [22 | 29 | 32]

DEPOIS da cisão + 34:

            [7 | 17 | 29]
           /    |    |    \
 [2 | 3 | 4]  [16] [22]  [32 | 34]
```

*(raiz agora cheia)*

### Inserir **33** — **CISÃO** da raiz (antecipada)

Raiz `[7 | 17 | 29]` está **cheia** → cisão **antes** de descer (mesmo a folha alvo não estando cheia).  
Mediana **17** vira nova raiz; esquerda `[7]`, direita `[29]`; depois **33** entra em `[32 | 34]`.

```
ANTES (raiz cheia):

            [7 | 17 | 29]
           /    |    |    \
 [2 | 3 | 4]  [16] [22]  [32 | 34]

DEPOIS da cisão da raiz + 33:

              [17]
             /    \
          [7]      [29]
         /  \      /   \
 [2|3|4] [16]  [22] [32|33|34]
```

### Inserir **1** — **CISÃO** da folha `[2|3|4]`

Caminho: `[17]` → `[7]` → folha `[2|3|4]` **cheia** → cisão.  
Mediana **3** sobe para `[7]` → `[3|7]`; esquerda `[2]`, direita `[4]`; depois **1** entra em `[2]`.

```
ANTES:

              [17]
             /    \
          [7]      [29]
         /  \      /   \
 [2|3|4] [16]  [22] [32|33|34]

DEPOIS da cisão + 1:

               [17]
              /    \
         [3|7]      [29]
        /  |  \     /   \
    [1|2] [4] [16] [22] [32|33|34]
```

---

## 2) Estado final após as 12 inserções

```
               [17]
              /    \
         [3|7]      [29]
        /  |  \     /   \
    [1|2] [4] [16] [22] [32|33|34]
```

Por níveis (como em `BTREE.c`):

```
[17]
[3 7] [29]
[1 2] [4] [16] [22] [32 33 34]
```

**Cisões ocorridas:** ao inserir **29** (raiz), **2** (folha esq.), **34** (folha dir.), **33** (raiz antecipada), **1** (folha `[2|3|4]`).

---

## 3) Remover **34**

### Antes

```
               [17]
              /    \
         [3|7]      [29]
        /  |  \     /   \
    [1|2] [4] [16] [22] [32|33|34]
```

### O que acontece (empresta, não fusão)

Na remoção CLRS / `BTREE.c`, ao descer garante-se que o filho visitado tenha **pelo menos \(t=2\) chaves** (exceto a raiz).

1. Em `[17]`, destino é o filho direito `[29]`, que tem **só 1 chave** (`< t`).
2. Irmão esquerdo `[3|7]` tem **2 chaves** (`≥ t`) → **EMPRESTA** da esquerda:
   - chave **7** sobe para a raiz;
   - chave da raiz **17** desce para o nó direito;
   - filho `[16]` migra junto com o empréstimo.
3. Só então remove **34** da folha `[32|33|34]` → `[32|33]` (folha continua válida; sem novo rebalanceamento).

**Não houve fusão:** o irmão tinha chaves suficientes para emprestar.

### Depois

```
               [7]
              /   \
           [3]     [17|29]
          /  \     /   |   \
      [1|2] [4] [16] [22] [32|33]
```

Por níveis:

```
[7]
[3] [17 29]
[1 2] [4] [16] [22] [32 33]
```

---

## 4) Remover **7**

### Antes

```
               [7]
              /   \
           [3]     [17|29]
          /  \     /   |   \
      [1|2] [4] [16] [22] [32|33]
```

### O que acontece (sucessor + fusão)

**7** está na **raiz** (nó interno).

1. Filho esquerdo `[3]` tem 1 chave (`< t`); filho direito `[17|29]` tem 2 (`≥ t`) → usa **sucessor** de 7: mínimo da subárvore direita = **16**.
2. Substitui 7 por **16** na raiz → raiz `[16]`.
3. Remove **16** da subárvore direita (`[17|29]`):
   - desce ao filho `[16]` (folha com 1 chave, `< t`);
   - irmão direito `[22]` também tem só 1 chave → **não dá para emprestar**;
   - **FUSÃO:** `[16] + 17 + [22]` → `[16|17|22]`; pai vira `[29]`.
4. Remove **16** da folha fundida → `[17|22]`.

Resumo: **empresta não**; a correção no caminho do sucessor foi **fusão** (concatenação). A raiz não esvaziou (só trocou de chave), então a altura **não** diminuiu.

### Depois

```
               [16]
              /    \
           [3]      [29]
          /  \      /   \
      [1|2] [4] [17|22] [32|33]
```

Por níveis:

```
[16]
[3] [29]
[1 2] [4] [17 22] [32 33]
```

---

## Checklist rápido

| Passo | Evento |
|-------|--------|
| +29 | Cisão da raiz `[16\|17\|22]` (mediana 17) |
| +2 | Cisão da folha `[4\|7\|16]` (mediana 7) |
| +34 | Cisão da folha `[22\|29\|32]` (mediana 29) |
| +33 | Cisão antecipada da raiz cheia `[7\|17\|29]` (mediana 17) |
| +1 | Cisão da folha `[2\|3\|4]` (mediana 3) |
| −34 | **Empresta** de `[3\|7]` ao descer para `[29]`; depois remove na folha |
| −7 | Troca por sucessor **16**; no caminho, **fusão** `[16]+17+[22]` |

Conferência: `gcc -std=c11 -o code/build/BTREE code/BTREE.c && ./code/build/BTREE 2024`
