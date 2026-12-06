# Exercícios — Árvore B

Use **ordem mínima \(t = 2\)** (nó cheio = 3 chaves; mínimo não-raiz = 1 chave).  
Implementação: [`code/BTREE.c`](../code/BTREE.c). Resumo: [`BTREE_RESUMO.md`](BTREE_RESUMO.md).

---

## Exercícios

### E1 — Propriedades
Quantas chaves no máximo e no mínimo (não-raiz) tem um nó com \(t=2\)?  
Quantos filhos no máximo?

### E2 — Cisão
Mostre a cisão de uma folha cheia `[6 7 12]` cujo pai é `[16]` (folha é o filho esquerdo).  
Qual chave sobe? Como ficam os nós?

### E3 — Sequência da Prova 2
Inserir: **16, 7, 19, 6, 12, 20, 10, 13, 9, 18, 17** em árvore B de ordem 2.  
Desenhe a árvore **final** (páginas por nível).

### E4 — Remoção (Prova 2)
Na árvore de E3, remova **19** e depois **13**.  
Em cada remoção: houve empresta, fusão, ou só remoção na folha/interno?

### E5 — Altura diminui
Dê um exemplo de árvore B de ordem 2 e altura 3 em que a remoção de **uma** chave qualquer reduz a altura.  
(Dica: raiz com 1 chave e filhos no mínimo.)

### E6 — Cisão vs fusão
Explique com um desenho pequeno:
(a) cisão na inserção;  
(b) fusão (concatenação) na remoção.

### E7 — Código
```bash
gcc -std=c11 -o code/build/BTREE code/BTREE.c && ./code/build/BTREE compact
```
Confira o resultado final de E3/E4 com a saída do programa.

### E8 — Sequência provas 2023/2024
Inserir: **17, 22, 16, 29, 7, 4, 32, 2, 3, 34, 33, 1** (ordem 2).  
Remover **34**, depois **7**. Confira: `./code/build/BTREE 2024 compact`.

---

## Gabarito

**E1** — Máx. **3** chaves; mín. **1**; máx. **4** filhos.

**E2** — Mediana **7** sobe.  
Pai vira `[7 16]`; folhas `[6]` e `[12]`.

**E3** (conforme `BTREE.c`):
```
[12]
[7]  [16 19]
[6]  [9 10]  [13]  [17 18]  [20]
```

**E4**  
- Remover **19**: estava em nó interno `[16 19]` → troca por sucessor/ajustes; resultado típico `[16 18]` com filhos `[13]`, `[17]`, `[20]` (sem fusão da raiz).  
- Remover **13**: folha com 1 chave → empresta ou fusão com irmão; no `BTREE.c` a árvore fica:
```
[12]
[7]  [18]
[6]  [9 10]  [16 17]  [20]
```

**E5** — Ex.: raiz `[50]`, filhos esquerdo e direito todos no mínimo e “cheios o bastante” só na altura; ao fundir os dois filhos da raiz com a chave da raiz, a raiz esvazia e a altura cai. Qualquer árvore mínima completa de altura 3 serve se a remoção forçar fusão até a raiz.

**E6** — Ver esquemas em [`BTREE_RESUMO.md`](BTREE_RESUMO.md).

**E7** — Deve bater com E3/E4.

**E8** — Após inserções:
```
[17]
[3 7]  [29]
[1 2]  [4]  [16]  [22]  [32 33 34]
```
Após rem `34`: raiz `[7]`, depois rem `7`: raiz `[16]` com
```
[16]
[3]  [29]
[1 2]  [4]  [17 22]  [32 33]
```

---

## Como treinar

1. Faça E3 no papel **antes** de rodar o código.  
2. Memorize: inserção → cisão; remoção → empresta / fusão.  
3. Questão clássica: “mostre cisão e fusão” (E6) vale pontos fáceis.  
4. Folha: [`PROVA2_FOLHA.md`](PROVA2_FOLHA.md).
