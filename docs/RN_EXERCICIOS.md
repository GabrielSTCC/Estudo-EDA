# Exercícios — Rubro-Negra

Convenção: **R** = rubro, **N** = negro. Nó novo nasce **R**. Raiz sempre **N** ao final.  
Implementação: [`code/RN.c`](../code/RN.c). Resumo: [`RN_RESUMO.md`](RN_RESUMO.md).

---

## Exercícios

### E0 — Posto → cor (aula / vídeo)
Em uma árvore graduada, a raiz tem posto 2, filho esquerdo posto 2, filho direito posto 1 (folhas externas sob os filhos).  
Aplique a **Conversão A**: quais cores ficam na raiz e nos dois filhos? A árvore resultante é RN?

### E1 — Propriedades
Prove ou dê contraexemplo:
(a) Toda árvore rubro-negra é AVL.  
(b) Se a raiz de uma RN é rubra e pintamos de negra, a árvore continua RN.  
(c) Toda árvore graduada é rubro-negra (e reciprocamente).

### E2 — Inserção mínima (Caso 1)
Inserir na ordem: **10, 5, 15, 3**.  
Em qual inserção ocorre Caso 1 (tio rubro)? Desenhe a árvore final (chave+cor).

### E3 — Linha / triângulo
Inserir: **10, 20, 30**.  
Qual caso de inserção ocorre ao colocar 30? Raiz final?

### E4 — Espelho
Inserir: **30, 20, 10**.  
Mesmas perguntas que E3.

### E5 — Sequência da Prova 2
Inserir: **16, 7, 19, 6, 12, 20, 10, 13, 9, 18, 17**.  
a) Qual a raiz final e a pré-ordem (com cores)?  
b) Qual a in-ordem?

### E6 — Remoção da Prova 2
Partindo da árvore de E5, remover **16**, depois **12**, depois **10**.  
Para cada remoção: a chave desligada era N ou R? Qual a pré-ordem após as três?

### E7 — Duplo negro simples
Construa RN com **20, 10, 30** (tudo negro após fixups). Remova **10**.  
A árvore final continua RN? Desenhe.

### E8 — Código
Compile e rode:
```bash
gcc -std=c11 -o code/build/RN code/RN.c && ./code/build/RN compact
```
Confira se o resultado após inserções bate com o gabarito de E5.

### E9 — Sequência provas 2023/2024
Inserir: **17, 22, 16, 29, 7, 4, 32, 2, 3, 34, 33, 1**.  
Remover **22**, depois **34**, depois **29**.  
Pré após inserções e após as 3 remoções? Confira: `./code/build/RN 2024 compact`.

---

## Gabarito

**E0** — Conversão A: raiz **N**; esquerdo com mesmo posto do pai → **R**; direito com posto menor → **N**. Satisfaz (a)–(c) → é RN.

**E1**  
(a) **Falso.** Contraexemplo clássico: RN com FB = 2 em algum nó (ex.: raiz N com esquerda R profunda e direita folha) — válida como RN, inválida como AVL.  
(b) **Verdadeiro.** Pintar raiz R→N só reforça a raiz negra; não cria RR; bh sobe de forma uniforme.  
(c) **Verdadeiro** (Teorema 5.1 / equivalência do vídeo).

**E2** — Ao inserir **3**: pai 5R, tio 15R → **Caso 1**.  
Final típico: raiz **10N**, esq **5N** (esq **3R**), dir **15N**.

**E3** — Ao inserir 30: pai 20R, tio NIL(N) → triângulo/linha no lado direito → rotações.  
Raiz final **20N**, filhos 10R e 30R.

**E4** — Espelho: raiz **20N**, filhos 10R e 30R.

**E5** (conforme `RN.c`)  
a) Raiz **12N**. Pré: `12N 7N 6N 10N 9R 16N 13N 19R 18N 17R 20N`  
b) In: `6N 7N 9R 10N 12N 13N 16N 17R 18N 19R 20N`

**E6**  
- Remover 16: sucessor 17; nó desligado (17 original) era **R** → sem fixup de débito.  
- Remover 12: sucessor 13; desliga nó negro → fixup.  
- Remover 10: desliga negro → fixup.  
Pré final: `13N 7N 6N 9N 19N 17N 18R 20N`

**E7** — Após remover 10: raiz 20N com direito 30R (ou equivalente válido). Continua RN.

**E8** — Saída do programa deve coincidir com E5/E6.

**E9** — Após inserções: pré `17N 7N 3R 2N 1R 4N 16N 29N 22N 33N 32R 34R`.  
Após rem `22,34,29`: pré `7N 3N 2N 1R 4N 17N 16N 32N 33R`.

---

## Como treinar para a prova

1. Faça E1 no papel (vale ponto fácil).  
2. Refaça E5 e E6 **sem** olhar o gabarito; só depois rode `RN.c`.  
3. Se sobrar tempo, E9 (mesma forma das provas 2023/2024).  
4. Memorize a tabela tio R / tio N (inserção) e irmão (remoção) do resumo.  
5. Folha: [`PROVA2_FOLHA.md`](PROVA2_FOLHA.md).
