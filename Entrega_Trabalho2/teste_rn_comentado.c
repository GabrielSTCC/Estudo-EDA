/* teste_rn_comentado.c — modos em sequência com pausa (Enter/Espaço)
 *
 *   gcc -O2 -o teste rn_comentado.c teste_rn_comentado.c && ./teste
 */
#include "rn_comentado.h"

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

static void pausar(const char *proximo) {
	int c;
	printf("\n>>> Pressione Enter ou Espaco para continuar");
	if (proximo && *proximo)
		printf(" (%s)", proximo);
	printf("...\n");
	fflush(stdout);
	do {
		c = getchar();
		if (c == EOF)
			return;
	} while (c != '\n' && c != ' ' && c != '\r');
	/* se leu espaco, limpa o resto da linha ate Enter */
	if (c == ' ') {
		while ((c = getchar()) != EOF && c != '\n')
			;
	}
}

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

static const int VETOR_INS[] = {17, 22, 16, 29, 7, 4, 32, 2, 3, 34, 33, 1};
static const int VETOR_REM[] = {22, 34, 29, 1}; /* subset da arvore de PASSOS */

/* 1) Insercoes com trace; NAO libera a arvore (fica para REMOCAO). */
static int passos(No **raiz) {
	int n_ins = (int)(sizeof(VETOR_INS) / sizeof(VETOR_INS[0]));

	printf("=== 1) Modo PASSOS — INSERCAO (trace) ===\n");
	printf("Vetor de insercao: [");
	for (int i = 0; i < n_ins; i++)
		printf("%d%s", VETOR_INS[i], i + 1 < n_ins ? ", " : "");
	printf("]\n");
	rn_set_trace(1);

	for (int i = 0; i < n_ins; i++)
		inserir_rn(raiz, VETOR_INS[i]);

	printf("-- resumo: nos=%d eh_rn=%d --\n", contar_nos(*raiz), eh_rn(*raiz));
	rn_set_trace(0);
	printf("passos (insercao) OK — arvore mantida para remocao\n");
	return 1;
}

/* 2) Remocoes na MESMA arvore do modo PASSOS (sem re-inserir). */
static int remocao(No **raiz) {
	int n_rem = (int)(sizeof(VETOR_REM) / sizeof(VETOR_REM[0]));

	printf("=== 2) Modo REMOCAO (trace de fix-up) ===\n");
	printf("Reutilizando arvore do modo PASSOS (nos=%d eh_rn=%d)\n",
	       contar_nos(*raiz), eh_rn(*raiz));
	printf("Vetor de remocao: [");
	for (int i = 0; i < n_rem; i++)
		printf("%d%s", VETOR_REM[i], i + 1 < n_rem ? ", " : "");
	printf("]\n");

	rn_set_trace(1);
	for (int i = 0; i < n_rem; i++)
		remover_rn(raiz, VETOR_REM[i]);

	printf("-- resumo apos remocoes: nos=%d eh_rn=%d --\n",
	       contar_nos(*raiz), eh_rn(*raiz));
	rn_set_trace(0);
	printf("remocao OK\n");
	return 1;
}

static int demo(void) {
	printf("=== 3) Demo apresentacao (%d inserts, %d removes) ===\n",
	       DEMO_INS, DEMO_REM);
	srand(1);
	/* igual passos/remoção: cada op com chave + casos de fix-up */
	rn_set_trace(1);
	if (!uma_arvore(DEMO_INS, DEMO_REM, 1)) {
		rn_set_trace(0);
		fprintf(stderr, "demo falhou\n");
		return 0;
	}
	rn_set_trace(0);
	printf("demo OK\n");
	return 1;
}

static int stress(void) {
	printf("=== 4) Stress: %d arvores x %d inserts / %d removes ===\n",
	       ARVORES, INSERIR, REMOVER);
	srand(1);
	rn_set_trace(0);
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
	No *raiz;

	rn_iniciar();
	raiz = NIL; /* so depois de rn_iniciar: NIL ja existe */

	/* Um modo isolado via argumento (sem cadeia de pausas). */
	if (argc >= 2) {
		int ok = 0;
		if (strcmp(argv[1], "passos") == 0) {
			ok = passos(&raiz);
			rn_reiniciar(&raiz);
			return ok ? 0 : 1;
		}
		if (strcmp(argv[1], "remocao") == 0) {
			/* precisa da arvore: monta com PASSOS sem pause */
			if (!passos(&raiz))
				return 1;
			ok = remocao(&raiz);
			rn_reiniciar(&raiz);
			return ok ? 0 : 1;
		}
		if (strcmp(argv[1], "demo") == 0)
			return demo() ? 0 : 1;
		if (strcmp(argv[1], "stress") == 0)
			return stress() ? 0 : 1;
		fprintf(stderr, "uso: %s [passos|remocao|demo|stress]\n", argv[0]);
		return 1;
	}

	/* Padrao: PASSOS guarda a arvore; REMOCAO usa a mesma. */
	if (!passos(&raiz))
		return 1;
	pausar("modo REMOCAO (mesma arvore)");
	if (!remocao(&raiz))
		return 1;
	rn_reiniciar(&raiz);
	pausar("modo DEMO");
	if (!demo())
		return 1;
	pausar("modo STRESS (demora)");
	if (!stress())
		return 1;

	printf("\n=== todos os modos OK ===\n");
	return 0;
}
