#include "rn.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CHAVE_MAX 100000
#define INSERIR 10000
#define REMOVER 1000
#define ARVORES 1000
#define DEMO_INS 100
#define DEMO_REM 10

static void embaralhar(int *v, int n) {
	for (int i = n - 1; i > 0; i--) {
		int j = rand() % (i + 1);
		int tmp = v[i];
		v[i] = v[j];
		v[j] = tmp;
	}
}

static int *montar_chaves(int n) {
	int *chaves = malloc((CHAVE_MAX + 1) * sizeof(int));
	if (chaves == NULL)
		return NULL;
	for (int i = 0; i <= CHAVE_MAX; i++)
		chaves[i] = i;
	embaralhar(chaves, CHAVE_MAX + 1);
	(void)n;
	return chaves;
}

static int uma_arvore(int n_ins, int n_rem, int verbose) {
	int *chaves = montar_chaves(n_ins);
	No *raiz = NIL;
	int nos;

	if (chaves == NULL)
		return 0;

	for (int i = 0; i < n_ins; i++)
		inserir_rn(&raiz, chaves[i]);

	nos = contar_nos(raiz);
	if (verbose)
		printf("  apos %d insercoes: nos=%d eh_rn=%d\n", n_ins, nos, eh_rn(raiz));
	if (nos != n_ins || !eh_rn(raiz)) {
		free(chaves);
		rn_reiniciar(&raiz);
		return 0;
	}

	for (int i = 0; i < n_rem; i++)
		remover_rn(&raiz, chaves[i]);

	nos = contar_nos(raiz);
	if (verbose)
		printf("  apos %d remocoes: nos=%d eh_rn=%d\n", n_rem, nos, eh_rn(raiz));
	if (nos != n_ins - n_rem || !eh_rn(raiz)) {
		free(chaves);
		rn_reiniciar(&raiz);
		return 0;
	}

	free(chaves);
	rn_reiniciar(&raiz);
	return 1;
}

static int demo(void) {
	printf("=== Demo apresentacao (%d inserts, %d removes) ===\n", DEMO_INS, DEMO_REM);
	srand(1);
	if (!uma_arvore(DEMO_INS, DEMO_REM, 1)) {
		fprintf(stderr, "demo falhou\n");
		return 0;
	}
	printf("demo OK\n");
	return 1;
}

static int stress(void) {
	printf("=== Stress Trabalho 2: %d arvores x %d inserts / %d removes ===\n",
	       ARVORES, INSERIR, REMOVER);
	srand(1);
	for (int a = 0; a < ARVORES; a++) {
		if (!uma_arvore(INSERIR, REMOVER, 0)) {
			fprintf(stderr, "falha na arvore %d\n", a);
			return 0;
		}
		if ((a + 1) % 100 == 0)
			printf("  %d/%d OK\n", a + 1, ARVORES);
	}
	printf("stress OK (%d arvores)\n", ARVORES);
	return 1;
}

int main(int argc, char **argv) {
	rn_iniciar();

	if (argc >= 2 && strcmp(argv[1], "demo") == 0)
		return demo() ? 0 : 1;

	return stress() ? 0 : 1;
}
