# Exercícios — AVL (rotações simples e duplas)

Use a convenção `FB = altura(dir) - altura(esq)` (igual ao resumo e ao `AVL.c`).  
Em cada inserção, diga se houve rotação e qual (EE / ED / DD / DE ou “nenhuma”).

---

## Exercícios

### E1 — Qual rotação?
Inserir na ordem: **10, 20, 30**.  
Desenhe a árvore final e nomeie a rotação.

### E2 — Qual rotação?
Inserir: **30, 20, 10**.

### E3 — Qual rotação?
Inserir: **30, 10, 20**.

### E4 — Qual rotação?
Inserir: **10, 30, 20**.

### E5 — Sequência mista
Inserir: **50, 30, 70, 20, 40, 35**.  
a) Em qual inserção ocorre rotação? Qual tipo?  
b) Qual a raiz ao final? Qual a pré-ordem?

### E6 — Sequência crescente
Inserir: **1, 2, 3, 4, 5, 6, 7**.  
a) Qual a raiz final e a pré-ordem?  
b) Qual a altura final (`altura(folha)=1`)?

### E7 — Remoção
Partindo de vazia, inserir **20, 10, 30, 25, 40** e depois **remover 10**.  
Houve rotação? Raiz e pré-ordem finais?

### E8 — Remoção
Construa a AVL com **15, 10, 20, 8, 12, 16, 25**.  
Remova **15**. Mostre a pré-ordem final e diga se houve rotação no caminho.

### E9 — Código
No arquivo [`code/AVL.c`](../code/AVL.c), troque temporariamente a sequência do `main` por:

`8, 3, 10, 1, 6, 14, 4, 7, 13`

Compile, rode e anote:
- pré-ordem final  
- in-ordem final  
- se `|FB| ≤ 1` em todos os nós do `pre+FB`

---

## Gabarito

**E1** — Inserir 30: `FB(10)=+2`, `FB(20)=+1` → **DD** (simples esquerda).  
Final: raiz **20**, filhos 10 e 30.

**E2** — Inserir 10: `FB(30)=-2`, `FB(20)=-1` → **EE** (simples direita).  
Final: raiz **20**, filhos 10 e 30.

**E3** — Inserir 20: `FB(30)=-2`, `FB(10)=+1` → **ED** (dupla).  
Final: raiz **20**, filhos 10 e 30.

**E4** — Inserir 20: `FB(10)=+2`, `FB(30)=-1` → **DE** (dupla).  
Final: raiz **20**, filhos 10 e 30.

**E5**  
a) Ao inserir **35**: `FB(50)=-2` e `FB(30)=+1` → **ED**.  
b) Raiz **40**. Pré-ordem: `40 30 20 35 50 70`.

**E6**  
a) Raiz **4**. Pré-ordem: `4 2 1 3 6 5 7`.  
b) Altura **3**.  
(Rotações DD ao longo da sequência crescente — a AVL “empilha” simples esquerdas.)

**E7** — Sim: após remover 10, `FB(20)=+2` → **DD**.  
Raiz **30**. Pré-ordem: `30 20 25 40`.

**E8** — Sucessor de 15 é **16**; após a substituição a árvore continua balanceada (**sem rotação**).  
Pré-ordem: `16 10 8 12 20 25`.

**E9**  
Pré-ordem: `8 3 1 6 4 7 13 10 14`  
In-ordem: `1 3 4 6 7 8 10 13 14`  
Todos com `|FB| ≤ 1`.  
(Obs.: ao inserir **13** ocorre **DE** em 10, e a subárvore direita vira raiz **13** com filhos 10 e 14.)

---

## Como treinar para a prova

1. Faça E1–E4 de cabeça (as 4 rotações puras).  
2. Refaça a Q4 em [`AVL_PROVA1_Q4.md`](AVL_PROVA1_Q4.md) sem olhar o gabarito.  
3. Confira com:
   ```bash
   gcc -std=c11 -o code/build/AVL code/AVL.c && ./code/build/AVL
   ```
4. Só então olhe o gabarito deste arquivo.
