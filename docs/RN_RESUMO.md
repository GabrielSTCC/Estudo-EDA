# Rubro-Negra e Árvore Graduada — Resumo

Implementação em [`code/RN.c`](../code/RN.c).  
Aula: [Definição / equivalência / balanceamento](https://www.youtube.com/watch?v=yuKcg4TcTOk) (Szwarcfiter §5.4).  
Referência de prova: sequência `16 7 19 6 12 20 10 13 9 18 17` (inserir) e remover `16`, `12`, `10`.

Nós **externos** (NIL) entram na definição; altura de externo = 0.

## Árvore graduada — posto (vídeo ~01:06–10:06)

ABB com rótulo inteiro **posto(v)** em cada nó. \(T\) é graduada se, para todo \(v\):

| # | Regra |
|---|--------|
| (i) | \(v\) externo ⇒ \(\mathrm{posto}(v) = 0\) |
| (ii) | \(v\) pai de externo ⇒ \(\mathrm{posto}(v) = 1\) |
| (iii) | \(w\) pai de \(v\) ⇒ \(\mathrm{posto}(v) \le \mathrm{posto}(w) \le \mathrm{posto}(v)+1\) |
| (iv) | \(w\) avô de \(v\) ⇒ \(\mathrm{posto}(v) < \mathrm{posto}(w)\) |

Nó **equilibrado** = satisfaz (i)–(iv); árvore graduada = todos equilibrados.  
(iii) = posto sobe no máximo 1 do filho ao pai; (iv) = em dois níveis o posto **obrigatoriamente** sobe (não há “platô” pai–filho–avô).

## Rubro-Negra — cores (vídeo ~10:10–25:17)

ABB com cor **R** ou **N**. \(T\) é rubro-negra se existe coloração tal que:

| # | Regra (Szwarcfiter) |
|---|---------------------|
| (a) | externo ⇒ negro |
| (b) | de qualquer filho de \(v\) até externos, o nº de negros é o mesmo |
| (c) | se \(v\) é rubro e não é raiz ⇒ pai de \(v\) é negro |

Equivalente ao pacote CLRS usado no código: raiz negra na prática (conversão A), sem dois R seguidos, **bh** constante.

No nó (`RN.c`): `chave`, `cor`, `esq`, `dir`, `pai`.

## Equivalência graduada ↔ RN (vídeo ~25:17–45:10)

**Teorema:** \(T\) é graduada **⇔** \(T\) é rubro-negra.

**Conversão A** (posto → cor), de cima para baixo:

- raiz ← **N**
- se \(\mathrm{posto}(v) = \mathrm{posto}(\mathrm{pai})\) → \(v\) **R**; senão → \(v\) **N**

**Conversão B** (cor → posto), de baixo para cima:

- externo → posto \(0\)
- se filho \(q\) é **R** → \(\mathrm{posto}(v) = \mathrm{posto}(q)\)
- se filho \(q\) é **N** → \(\mathrm{posto}(v) = \mathrm{posto}(q)+1\)

(Lema: o posto não depende de qual filho se escolhe; \(\mathrm{posto}(v)\) = nº de negros no caminho de um filho de \(v\) até externo.)

## Balanceamento (vídeo ~45:10–01:24:04)

Ideia: indução na altura / altura negra.

1. \(h(v) \le 2 \cdot \mathrm{posto}(v)\)
2. Subárvore interna: \(|T_I(v)| \ge 2^{\mathrm{posto}(v)} - 1\)
3. Logo, com \(n\) internos: \(h(T) \le 2\lfloor\log(n+1)\rfloor\)

Consequência: busca / inserção / remoção \(O(\log n)\).

## RN × AVL (cai em prova)

| Afirmação | Verdade? |
|-----------|----------|
| Toda RN é AVL | **Não** — RN permite FB até \(2\) em alguns nós |
| Toda AVL é RN | **Não** — AVL não usa cores; dá contraexemplo colorindo |
| Graduada ⇔ RN | **Sim** (Teorema 5.1) |
| Mudar raiz de R → N | **Mantém** RN (só reforça a raiz negra) |

## Rotações

Iguais às da AVL (só ajustam ponteiros + `pai`):

```
Rotação direita em y:          Rotação esquerda em x:

      y                              x
     / \                            / \
    x   C      →                   A   y
   / \                                / \
  A   B                              B   C
```

## Inserção

1. Inserir como ABB; nó novo nasce **R**.
2. Se o pai for N → ok (para).
3. Enquanto pai for R, olhar o **tio**:

| Caso | Situação | Ação |
|------|----------|------|
| 1 | Tio **R** | Pai e tio → N; avô → R; sobe para o avô |
| 2 | Tio **N**, z e pai em “zig-zag” | Rotacionar no pai (vira Caso 3) |
| 3 | Tio **N**, z e pai alinhados | Pai → N; avô → R; rotacionar no avô |

4. Ao fim: **raiz ← N**.

### Esquema Caso 1 (tio rubro)

```
      avô(N)              avô(R)   ← sobe a correção daqui
      /    \              /    \
   pai(R)  tio(R)  →   pai(N)  tio(N)
    /
  z(R)
```

### Casos 2 e 3 (tio negro) — lado esquerdo do avô

- **2 (triângulo):** z é filho **direito** do pai → rotação esquerda no pai.
- **3 (linha):** z é filho **esquerdo** do pai → pintar + rotação direita no avô.

Lado direito: espelho.

## Remoção

1. Remoção estrutural como ABB (folha / 1 filho / 2 filhos → sucessor).
2. Se o nó **removido fisicamente** era **R** → pronto (bh ok).
3. Se era **N**, o filho que o substitui vira “**duplo negro**” (débito de 1 negro no caminho).
4. Enquanto o nó com débito não for a raiz e for N:

| Caso | Irmão / sobrinhos | Ação |
|------|-------------------|------|
| 1 | Irmão **R** | Irmão → N; pai → R; rotacionar no pai (vira 2/3/4) |
| 2 | Irmão **N**, ambos sobrinhos N | Irmão → R; sobe o débito para o pai |
| 3 | Irmão **N**, sobrinho “longe” N, “perto” R | Troca cores irmão/sobrinho perto; rotaciona no irmão (vira 4) |
| 4 | Irmão **N**, sobrinho longe **R** | Copia cor do pai no irmão; pai → N; sobrinho longe → N; rotaciona no pai; fim |

5. Pintar o nó final de N (e a raiz de N).

Lembrete: com **2 filhos**, remove-se o **sucessor** (mínimo da direita); a cor que “sai” da árvore é a do nó **desligado**, não a da chave copiada.

## Complexidade

| Operação | Tempo |
|----------|-------|
| Busca / inserção / remoção | \(O(\log n)\) |
| Rotações por inserção | ≤ 2 |
| Rotações por remoção | ≤ 3 |

## Checklist na prova

1. Desenhar após **cada** inserção/remoção (chave + cor).
2. Conferir: raiz N, sem RR, bh igual em todos os caminhos.
3. Inserção: novo R → casos do tio.
4. Remoção: quem saiu era N? → casos do irmão.
5. In-ordem deve permanecer ordenada.
