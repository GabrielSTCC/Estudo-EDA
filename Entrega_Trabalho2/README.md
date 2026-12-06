# Trabalho 2 — Árvore Rubro-Negra

Arquivos: `rn.h`, `rn.c`, `teste_rn.c`.

## Compilar

```bash
gcc -std=c11 -O2 -Wall -Wextra -o teste_rn rn.c teste_rn.c
```

## Rodar

```bash
./teste_rn demo     # apresentacao: 100 inserts + 10 removes
./teste_rn          # stress: 1000 arvores x 10000 inserts / 1000 removes
```

## O que implementar (enunciado)

- `inserir_rn` / `remover_rn` (Cormen)
- `contar_nos` — quantidade de nos internos
- `eh_rn` — alturas negras iguais + sem pai/filho ambos rubros + raiz negra
