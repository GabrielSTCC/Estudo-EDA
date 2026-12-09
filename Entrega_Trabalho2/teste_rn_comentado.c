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
#define LOTE_IDS 20 /* IDs concretos por linha no stress */

// Pausa interativa entre modos: espera Enter ou Espaço (e limpa o resto da linha).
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

// Embaralha o vetor in-place (Fisher–Yates) para ordem aleatória das chaves.
static void embaralhar(int *v, int n) {
	for (int i = n - 1; i > 0; i--) {
		int j = rand() % (i + 1);
		int tmp = v[i];
		v[i] = v[j];
		v[j] = tmp;
	}
}

// Monta o pool 0..CHAVE_MAX embaralhado; base das inserções de uma_arvore.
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

// Helper de print: IDs reais do intervalo [i0, i1) numa linha compacta.
static void imprimir_lote_ids(const int *chaves, int i0, int i1) {
	printf("  lote %d..%d:", i0, i1 - 1);
	for (int i = i0; i < i1; i++)
		printf(" %d", chaves[i]);
	printf("\n");
}

// Um ciclo completo: inserir, validar eh_rn, remover, validar de novo e resumir.
// dump_ids=1: lotes de insert, vetor de remoção em lotes, progresso de remoção.
static int uma_arvore(int arvore_num, int n_ins, int n_rem, int dump_ids) {
	int *chaves = montar_chaves(n_ins);
	No *raiz = NIL;
	int nos;
	int ok = 1;

	if (chaves == NULL)
		return 0;

	if (dump_ids)
		printf("\n=== Árvore %d — inserindo %d chaves (0..%d embaralhadas) ===\n",
		       arvore_num, n_ins, CHAVE_MAX);

	for (int i = 0; i < n_ins; i++) {
		inserir_rn(&raiz, chaves[i]);
		/* So na arvore 1: eh_rn apos CADA inserir_rn */
		if (arvore_num == 1) {
			if (eh_rn(raiz))
				printf("Inserção %d: árvore continua rubro-negra\n", i + 1);
			else {
				printf("Inserção %d: FALHOU\n", i + 1);
				ok = 0;
				break;
			}
		}
		if (dump_ids && ((i + 1) % LOTE_IDS == 0 || i + 1 == n_ins)) {
			int i0 = (i / LOTE_IDS) * LOTE_IDS;
			imprimir_lote_ids(chaves, i0, i + 1);
		}
	}

	/* (2) Apos TODAS as insercoes: eh_rn explicito (arvores 2..N; arvore 1 tambem resume) */
	if (ok && eh_rn(raiz) && contar_nos(raiz) == n_ins) {
		printf("Árvore %d: é rubro-negra\n", arvore_num);
	} else {
		printf("Árvore %d: FALHOU\n", arvore_num);
		ok = 0;
	}
	if (!ok) {
		free(chaves);
		rn_reiniciar(&raiz);
		return 0;
	}

	/* Vetor aleatorio de n_rem chaves entre as n_ins ja inseridas (novo shuffle). */
	int *a_remover = malloc((size_t)n_ins * sizeof(int));
	if (a_remover == NULL) {
		free(chaves);
		rn_reiniciar(&raiz);
		return 0;
	}
	for (int i = 0; i < n_ins; i++)
		a_remover[i] = chaves[i];
	embaralhar(a_remover, n_ins);

	if (dump_ids) {
		printf("--- Árvore %d — vetor de remoção (%d chaves aleatórias das %d inseridas) ---\n",
		       arvore_num, n_rem, n_ins);
		for (int i = 0; i < n_rem; i++) {
			if ((i + 1) % LOTE_IDS == 0 || i + 1 == n_rem) {
				int i0 = (i / LOTE_IDS) * LOTE_IDS;
				imprimir_lote_ids(a_remover, i0, i + 1);
			}
		}
		printf("--- Árvore %d — removendo %d chaves ---\n", arvore_num, n_rem);
	}

	for (int i = 0; i < n_rem; i++) {
		remover_rn(&raiz, a_remover[i]);
		/* progresso de remocao (apos conjunto parcial), sem eh_rn a cada passo */
		if (dump_ids && ((i + 1) % 200 == 0 || i + 1 == n_rem))
			printf("  remocoes: %d/%d\n", i + 1, n_rem);
	}
	free(a_remover);

	/* (3) Apos o conjunto de remocoes: eh_rn de novo */
	nos = contar_nos(raiz);
	if (eh_rn(raiz) && nos == n_ins - n_rem) {
		printf("Árvore %d: é rubro-negra\n", arvore_num);
	} else {
		printf("Árvore %d: FALHOU\n", arvore_num);
		ok = 0;
	}

	/* (4) Resumo literal com constantes / contagem real */
	printf("%d inseridos, %d removidos, %d nós restantes\n",
	       n_ins, n_rem, nos);

	free(chaves);
	rn_reiniciar(&raiz);
	return ok;
}

static const int VETOR_INS[] = {17, 22, 16, 29, 7, 4, 32, 2, 3, 34, 33, 1};
static const int VETOR_REM[] = {22, 34, 29, 1}; /* subset da arvore de PASSOS */

// Modo PASSOS: inserções do vetor fixo com trace; NÃO libera a árvore (fica para remocao).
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

// Modo REMOCAO: remove o subset VETOR_REM na MESMA árvore do PASSOS (trace de fix-up).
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

// Modo DEMO: uma_arvore pequena (DEMO_INS/DEMO_REM) com trace ligado para apresentação.
static int demo(void) {
	printf("=== 3) Demo apresentacao (%d inserts, %d removes) ===\n",
	       DEMO_INS, DEMO_REM);
	srand(1);
	/* igual passos/remoção: cada op com chave + casos de fix-up */
	rn_set_trace(1);
	if (!uma_arvore(0, DEMO_INS, DEMO_REM, 0)) {
		rn_set_trace(0);
		fprintf(stderr, "demo falhou\n");
		return 0;
	}
	rn_set_trace(0);
	printf("demo OK\n");
	return 1;
}

// Modo STRESS: ARVORES×(INSERIR/REMOVER), sem trace; dump de IDs em lotes + eh_rn pós-lotes.
static int stress(void) {
	printf("=== 4) Stress: %d arvores x %d inserts / %d removes ===\n",
	       ARVORES, INSERIR, REMOVER);
	printf("(IDs reais em lotes de %d; eh_rn apos inserts e apos remocoes)\n",
	       LOTE_IDS);
	srand(1);
	rn_set_trace(0);
	for (int a = 0; a < ARVORES; a++) {
		if (!uma_arvore(a + 1, INSERIR, REMOVER, 1)) {
			fprintf(stderr, "falha na arvore %d\n", a + 1);
			return 0;
		}
		if ((a + 1) % 100 == 0)
			printf("  progresso stress: %d/%d OK\n", a + 1, ARVORES);
	}
	printf("stress OK (%d arvores)\n", ARVORES);
	return 1;
}

// Entrada: argv isola um modo; sem args, encadeia PASSOS→REMOCAO→DEMO→STRESS com pausas.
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
