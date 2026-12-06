# Prova 2 — Checklist e simulado

**Data:** 18/11/2026 · **Dúvidas:** 16/11/2026  
Material: [`PROVA2_FOLHA.md`](PROVA2_FOLHA.md) · [`RN_RESUMO.md`](RN_RESUMO.md) · [`BTREE_RESUMO.md`](BTREE_RESUMO.md) · provas em `drive-download-.../`

## Checklist (véspera)

### Rubro-Negra / Graduada
- [ ] Posto (i)–(iv) de cabeça
- [ ] Cores (a)–(c) de cabeça
- [ ] Conversões A (posto→cor) e B (cor→posto)
- [ ] Graduada ⇔ RN; \(h \le 2\lfloor\log(n+1)\rfloor\)
- [ ] “Toda RN é AVL?” → **não** + contraexemplo
- [ ] Pintar raiz R→N → **continua RN**
- [ ] Inserção: novo R; tabela tio R / tio N (linha e triângulo)
- [ ] Remoção: débito (duplo negro); casos do irmão
- [ ] Refazer no papel: inserir `16 7 19 6 12 20 10 13 9 18 17` e remover `16`, `12`, `10`
- [ ] Conferir com `./code/build/RN`

### Árvore B (\(t=2\))
- [ ] Cheio = 3 chaves; mínimo não-raiz = 1; máx. 4 filhos
- [ ] Cisão (mediana sobe) e fusão (chave do pai desce)
- [ ] Empresta vs fusão
- [ ] Exemplo em que remoção **diminui altura**
- [ ] Refazer: mesma sequência de inserção; remover `19` e `13`
- [ ] Conferir com `./code/build/BTREE`

### Método na prova
1. Leia tudo; comece pela questão de propriedade (rápida).
2. Em passo a passo: desenhe **após cada** operação (cor / página).
3. Escreva a **ideia** (vale metade dos pontos nas provas antigas).

---

## Simulado curto (estilo Prova 2 antiga)

**Tempo sugerido:** 60–70 min. Depois compare com os gabaritos dos exercícios e com o código.

### Q1 — Prove ou contraexemplo (2 pts)
(a) Toda árvore rubro-negra é AVL.  
(b) Se uma RN tem raiz rubra e essa raiz for pintada de negra, a árvore permanece RN.

### Q2 — Rubro-Negra passo a passo (3 pts)
Inserções: `16 7 19 6 12 20 10 13 9 18 17`.  
Depois exclua `16`, depois `12`, depois `10`.  
Mostre a árvore (chave+cor) nos pontos pedidos pelo enunciado (no mínimo: após todas as inserções e após cada exclusão).

### Q3 — Altura da Árvore B (1 pt)
Mostre um exemplo de árvore B de ordem 2 e altura 3 em que a remoção de uma chave qualquer altera a altura.

### Q4 — Cisão e fusão (2 pts)
Explique e desenhe um exemplo de **cisão** e um de **fusão** (concatenação) de páginas.

### Q5 — Árvore B passo a passo (2 pts)
Mesma sequência de Q2 em árvore B de ordem 2.  
Depois exclua `19` e em seguida `13`. Explique o que ocorre em cada remoção.

---

## Gabarito resumido do simulado

**Q1** — (a) Falso (RN pode ter FB=2). (b) Verdadeiro. Detalhes em [`RN_EXERCICIOS.md`](RN_EXERCICIOS.md) E1.

**Q2** — Após inserções: raiz `12N`, pré `12N 7N 6N 10N 9R 16N 13N 19R 18N 17R 20N`.  
Após as 3 remoções: pré `13N 7N 6N 9N 19N 17N 18R 20N`. Ver [`RN_EXERCICIOS.md`](RN_EXERCICIOS.md) E5–E6.

**Q3** — Árvore mínima: fusão sobe até a raiz esvaziar → filho único vira raiz. Ver [`BTREE_EXERCICIOS.md`](BTREE_EXERCICIOS.md) E5.

**Q4** — Esquemas em [`BTREE_RESUMO.md`](BTREE_RESUMO.md).

**Q5** — Final após inserções e remoções em [`BTREE_EXERCICIOS.md`](BTREE_EXERCICIOS.md) E3–E4.

---

## Simulado B — estilo provas 2023/2024 (60 min)

Mesmas Q1/Q3/Q4 do simulado acima. Troque as sequências:

**Q2 RN:** ins `17 22 16 29 7 4 32 2 3 34 33 1`; rem `22`, `34`, `29`.  
Gabarito: [`RN_EXERCICIOS.md`](RN_EXERCICIOS.md) E9 · `./code/build/RN 2024 compact`

**Q5 B:** mesma inserção; rem `34`, depois `7`.  
Gabarito: [`BTREE_EXERCICIOS.md`](BTREE_EXERCICIOS.md) E8 · `./code/build/BTREE 2024 compact`

---

## Ordem de estudo (prazo imediato)

1. Folha [`PROVA2_FOLHA.md`](PROVA2_FOLHA.md) + E0/E1 de RN  
2. Uma sequência no papel (A ou B) RN + B; conferir com `compact`  
3. Este simulado cronometrado; só depois o gabarito  
4. Se sobrar: Simulado B ou 1 prova antiga na pasta `drive-download-20260909...`
