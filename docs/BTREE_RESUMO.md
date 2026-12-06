# Árvore B — Resumo

Implementação em [`code/BTREE.c`](../code/BTREE.c) (ordem mínima \(t = 2\), como nas provas).

## Definição

Árvore de busca multiway para disco / muitos filhos por nó (**página**).

Parâmetro **ordem mínima \(t \ge 2\)** (Cormen):

| Quantidade | Folha / interno | Raiz |
|------------|-----------------|------|
| Chaves | entre \(t-1\) e \(2t-1\) | entre \(1\) e \(2t-1\) (se não vazia) |
| Filhos (interno) | entre \(t\) e \(2t\) | entre \(2\) e \(2t\) |

- Todas as **folhas na mesma profundidade** (altura única).
- Em um nó com \(n\) chaves: \(k_1 < k_2 < \cdots < k_n\).
- Filho \(i\): chaves no intervalo \((k_{i-1}, k_i)\) (sentinelas \(\pm\infty\)).

**Ordem 2** nas provas ⇒ \(t=2\): nó não-raiz tem **1 a 3** chaves e **2 a 4** filhos; cheio = 3 chaves.

(Alguns textos chamam “ordem \(m\)” = máx. de filhos = \(2t\). Em dúvida, use \(t\) do Cormen.)

## Por que altura baixa?

Com \(t \ge 2\), altura \(h\) satisfaz \(n \ge 1 + 2((t)^{h}-1)/(t-1)\) → \(h = O(\log_t n)\).

## Busca

Igual ABB multiway: no nó, achar intervalo da chave; descer no filho correspondente (ou achar a chave).

## Inserção — cisão (split)

1. Se a **raiz** está cheia (\(2t-1\) chaves) → cisão da raiz (altura sobe 1) **antes** de descer.
2. Descer até a folha **só por filhos não cheios** (cisão antecipada no caminho).
3. Inserir a chave ordenada na folha.

**Cisão** de nó cheio \(x\) (filho \(i\) de \(y\)):

- Chave mediana de \(x\) sobe para \(y\).
- Metade esquerda fica em \(x\); direita vira novo irmão \(z\).
- \(y\) ganha ponteiro para \(z\).

```
Antes (t=2, x cheio):   y: [ ... ]
                          |
                        x: [a | b | c]     ← b sobe

Depois:                 y: [ ... | b | ... ]
                          /         \
                     x: [a]         z: [c]
```

## Remoção — empresta e fusão

Se a chave está em **folha**: remove e, se o nó ficou com \(< t-1\) chaves, rebalanceia.

Se está em **interno**: troca pela predecessora (máx. da esquerda) ou sucessora (mín. da direita) e remove na folha.

Quando um nó \(x\) (não raiz) fica **subcheio** (\(< t-1\) chaves):

| Situação | Nome | Ação |
|----------|------|------|
| Irmão adjacente com \(\ge t\) chaves | **Empresta** | Chave do pai desce para \(x\); chave do irmão sobe para o pai |
| Ambos irmãos com \(t-1\) chaves | **Fusão (concatenação)** | Junta \(x\) + chave do pai + irmão num só nó |

Se a raiz ficar sem chaves e tiver um filho → esse filho vira raiz (**altura diminui**).

```
Empresta (irmao direito rico):

  pai: [ ... p ... ]          pai: [ ... s ... ]
       /         \      →          /         \
   x:[a]      ir:[s|t]          x:[a|p]    ir:[t]

Fusão:

  pai: [ ... p ... ]          pai: [ ... ... ]
       /         \      →          |
   x:[a]      ir:[b]            [a|p|b]
```

## Complexidade

| Operação | Tempo |
|----------|-------|
| Busca / inserção / remoção | \(O(t \log_t n)\) (na prática \(O(\log n)\) com \(t\) fixo) |

## Checklist na prova

1. Fixar \(t=2\) → cheio = 3 chaves; mínimo (não-raiz) = 1 chave.
2. Inserção: cisão **antes** de descer em nó cheio.
3. Remoção: empresta se puder; senão fusão; altura só muda se a raiz “esvaziar”.
4. Desenhar páginas com chaves entre colchetes e filhos abaixo.
