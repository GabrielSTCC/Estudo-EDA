# AVL — Resumo (algoritmo do professor)

Material alinhado a **Algoritmo 58: InserirAVL** e **Algoritmo 26: Caso1**  
(arquivo `AVL - Algoritmo Inserir.PDF`). Implementação em [`code/AVL.c`](../code/AVL.c).

## O que reaproveitar da ABB?

O professor destaca que várias funções da ABB continuam iguais (ver `code/ABB.c` → `code/AVL.c`):

| Da ABB (reusa) | Na AVL |
|----------------|--------|
| `pre_ordem`, `in_ordem`, `pos_ordem` | campo extra `bal` no nó |
| `buscar` | `InserirAVL` + `Caso1` / `Caso2` |
| **remoção estrutural** (folha / 1 filho / 2 filhos + sucessor) | só às vezes precisa de rotação |

Percursos e busca só usam `chave` / `esq` / `dir` — o `bal` é ignorado.

**Inserção:** não dá para copiar a `inserir` da ABB (sempre pode precisar balancear no retorno).

**Remoção:** a parte de **ponteiros** é a mesma da ABB. Em vários casos a árvore **continua balanceada** depois: basta atualizar `bal` (sem `Caso1`/`Caso2`). Rotação só quando algum ancestral iria para `|bal| = 2`.

## O que é uma AVL?

ABB em que todo nó guarda um fator de balanceamento `bal` com:

\[
|bal| \le 1
\]

Busca, inserção e remoção ficam \(O(\log n)\).

## Campo `bal` (não altura)

No nó: `chave`, `bal`, `esq`, `dir`.

Convenção do professor (igual a \(altura(dir) - altura(esq)\)):

| `bal` | Significado |
|-------|-------------|
| `-1` | mais alta à **esquerda** |
| `0` | equilibrada |
| `+1` | mais alta à **direita** |

Flag **`h`**: `V` = a altura da subárvore mudou; `F` = não mudou (para de propagar).

## InserirAVL(x, pt, h) — ideia

1. Se `pt = λ` → `iniciarNó(pt, x)`, `bal = 0`, `h ← V`.
2. Se `x = pt.chave` → `"elem. já existe"` e para (`h ← F`).
3. Se `x < pt.chave` → `InserirAVL` à esquerda; se `h = V`:
   - `bal` era `1` → `bal ← 0`, `h ← F`
   - `bal` era `0` → `bal ← -1` (`h` continua `V`)
   - `bal` era `-1` → **Caso1(pt, h)** (vai para `-2`)
4. Se `x > pt.chave` → simétrico à direita; se `bal` era `1` → **Caso2(pt, h)**.

`pt` é passado por referência (`No **` em C), porque rotação e `iniciarNó` reatribuem a raiz da subárvore.

## Caso1 — esquerda pesada (EE / ED)

Chamado quando a esquerda cresceu e `pt.bal` já era `-1`.

- `ptu ← pt.esq`
- Se `ptu.bal = -1` → **simples direita (EE)**  
  `pt.esq ← ptu.dir`; `ptu.dir ← pt`; `pt ← ptu`; `pt.dir.bal ← 0`
- Senão → **dupla ED** via `ptv ← ptu.dir`, depois ajusta `pt.bal` / `ptu.bal` conforme `ptv.bal`:

| `ptv.bal` | `pt.bal` | `ptu.bal` |
|-----------|----------|-----------|
| `1` | `0` | `-1` |
| `0` | `0` | `0` |
| `-1` | `1` | `0` |

- Ao fim: `pt.bal ← 0`, `h ← F`.

## Caso2 — direita pesada (DD / DE)

Espelho do Caso1 (o PDF cita Caso2 no InserirAVL; o código implementa o espelho):

- `ptu ← pt.dir`
- Se `ptu.bal = 1` → **simples esquerda (DD)**
- Senão → **dupla DE** via `ptv ← ptu.esq`
- Ao fim: `pt.bal ← 0`, `h ← F`

## Tabela rápida EE / ED / DD / DE

| Caminho da inserção | Nome | Rotina |
|---------------------|------|--------|
| esq → esq | EE | Caso1 (simples direita) |
| esq → dir | ED | Caso1 (dupla) |
| dir → dir | DD | Caso2 (simples esquerda) |
| dir → esq | DE | Caso2 (dupla) |

## Esquemas das rotações simples

**Direita (EE):**
```
      pt                ptu
     /                 /   \
   ptu        →      A     pt
   / \                     /
  A   B                   B
```

**Esquerda (DD):** espelho.

## Remoção

O PDF da aula cobre sobretudo **inserção**. Em `AVL.c`, `remover_avl` faz:

1. **Igual à ABB:** desligar o nó (folha, 1 filho) ou trocar pelo sucessor (2 filhos).
2. No caminho de volta, se a altura diminuiu (`h = V`):
   - `bal` era `0` → vira `±1` e **`h ← F`**: sem rotação (continuou AVL).
   - `bal` “compensava” o lado que encolheu → vira `0`: sem rotação.
   - `bal` já puxava para o outro lado → ia a `±2` → **`Caso1`/`Caso2` de remoção**.

Exemplo típico “só ABB”: árvore `20` com filhos `10` e `30` (`bal=0`). Remover `10` → fica `20` com direito `30` e `bal=+1`. Continua AVL, **sem rotação**.

Na remoção (diferente da inserção), depois de uma rotação `h` às vezes continua `V` e pode ser preciso balancear de novo mais acima.

## Complexidade

| Operação | Tempo |
|----------|-------|
| Busca / inserção / remoção | \(O(\log n)\) |

## Checklist na prova

1. Inserir como ABB.
2. Subir atualizando `bal` e `h`.
3. Se `bal` ia para \(\pm 2\) → Caso1 ou Caso2.
4. Após rotação, `h ← F` (inserção).
5. Desenhar a árvore e conferir in-ordem.
