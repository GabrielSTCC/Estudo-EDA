#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Arvore B — ordem minima t = 2 (Prova 2: "ordem 2")
 *
 * Sequencia: 16 7 19 6 12 20 10 13 9 18 17
 * Remocoes: 19, depois 13
 *
 * No cheio: 2t-1 = 3 chaves. Minimo (nao-raiz): t-1 = 1 chave.
 */

#define T 2
#define MAX_CH (2*T - 1)  /* 3 */
#define MAX_FL (2*T)      /* 4 */
#define MIN_CH (T - 1)    /* 1 */

typedef struct no {
	int n;                 /* nº de chaves */
	int folha;
	int chave[MAX_CH];
	struct no *filho[MAX_FL];
} No;

static No *raiz;

static No *novo_no(int folha){
	No *pt = (No*)calloc(1, sizeof(No));
	pt->folha = folha;
	return pt;
}

static void cindir(No *y, int i){
	/* y->filho[i] esta cheio; sobe mediana para y na posicao i */
	No *z = novo_no(y->filho[i]->folha);
	No *x = y->filho[i];
	z->n = T - 1;

	for(int j = 0; j < T - 1; j++)
		z->chave[j] = x->chave[j + T];

	if(!x->folha){
		for(int j = 0; j < T; j++)
			z->filho[j] = x->filho[j + T];
	}

	x->n = T - 1;

	for(int j = y->n; j >= i + 1; j--)
		y->filho[j + 1] = y->filho[j];
	y->filho[i + 1] = z;

	for(int j = y->n - 1; j >= i; j--)
		y->chave[j + 1] = y->chave[j];
	y->chave[i] = x->chave[T - 1];
	y->n++;
}

static void inserir_nao_cheio(No *x, int k){
	int i = x->n - 1;
	if(x->folha){
		while(i >= 0 && k < x->chave[i]){
			x->chave[i + 1] = x->chave[i];
			i--;
		}
		if(i >= 0 && x->chave[i] == k){
			printf("elem. ja existe (%d)\n", k);
			return;
		}
		x->chave[i + 1] = k;
		x->n++;
	}else{
		while(i >= 0 && k < x->chave[i]) i--;
		i++;
		if(i > 0 && i <= x->n && x->chave[i - 1] == k){
			printf("elem. ja existe (%d)\n", k);
			return;
		}
		if(x->filho[i]->n == MAX_CH){
			cindir(x, i);
			if(k > x->chave[i]) i++;
			else if(k == x->chave[i]){
				printf("elem. ja existe (%d)\n", k);
				return;
			}
		}
		inserir_nao_cheio(x->filho[i], k);
	}
}

void inserir_b(int k){
	No *r = raiz;
	if(r->n == MAX_CH){
		No *s = novo_no(0);
		raiz = s;
		s->filho[0] = r;
		cindir(s, 0);
		inserir_nao_cheio(s, k);
	}else{
		inserir_nao_cheio(r, k);
	}
}

static void juntar(No *x, int i){
	/* fusao: filho[i] + chave[i] + filho[i+1] */
	No *y = x->filho[i];
	No *z = x->filho[i + 1];

	y->chave[y->n] = x->chave[i];
	for(int j = 0; j < z->n; j++)
		y->chave[y->n + 1 + j] = z->chave[j];

	if(!y->folha){
		for(int j = 0; j <= z->n; j++)
			y->filho[y->n + 1 + j] = z->filho[j];
	}
	y->n += z->n + 1;

	for(int j = i + 1; j < x->n; j++)
		x->chave[j - 1] = x->chave[j];
	for(int j = i + 2; j <= x->n; j++)
		x->filho[j - 1] = x->filho[j];
	x->n--;
	free(z);
}

static void emprestar_esq(No *x, int i){
	No *filho = x->filho[i];
	No *irmao = x->filho[i - 1];

	for(int j = filho->n; j >= 1; j--)
		filho->chave[j] = filho->chave[j - 1];
	if(!filho->folha){
		for(int j = filho->n + 1; j >= 1; j--)
			filho->filho[j] = filho->filho[j - 1];
	}
	filho->chave[0] = x->chave[i - 1];
	if(!filho->folha)
		filho->filho[0] = irmao->filho[irmao->n];

	x->chave[i - 1] = irmao->chave[irmao->n - 1];
	filho->n++;
	irmao->n--;
}

static void emprestar_dir(No *x, int i){
	No *filho = x->filho[i];
	No *irmao = x->filho[i + 1];

	filho->chave[filho->n] = x->chave[i];
	if(!filho->folha)
		filho->filho[filho->n + 1] = irmao->filho[0];
	filho->n++;

	x->chave[i] = irmao->chave[0];

	for(int j = 1; j < irmao->n; j++)
		irmao->chave[j - 1] = irmao->chave[j];
	if(!irmao->folha){
		for(int j = 1; j <= irmao->n; j++)
			irmao->filho[j - 1] = irmao->filho[j];
	}
	irmao->n--;
}

static void preencher(No *x, int i){
	if(i > 0 && x->filho[i - 1]->n >= T)
		emprestar_esq(x, i);
	else if(i < x->n && x->filho[i + 1]->n >= T)
		emprestar_dir(x, i);
	else{
		if(i < x->n) juntar(x, i);
		else juntar(x, i - 1);
	}
}

static int pred(No *x){
	No *pt = x;
	while(!pt->folha) pt = pt->filho[pt->n];
	return pt->chave[pt->n - 1];
}

static int succ(No *x){
	No *pt = x;
	while(!pt->folha) pt = pt->filho[0];
	return pt->chave[0];
}

static void remover_de(No *x, int k);

static void remover_de_folha(No *x, int idx){
	for(int i = idx + 1; i < x->n; i++)
		x->chave[i - 1] = x->chave[i];
	x->n--;
}

static void remover_de_interno(No *x, int idx){
	int k = x->chave[idx];
	if(x->filho[idx]->n >= T){
		int p = pred(x->filho[idx]);
		x->chave[idx] = p;
		remover_de(x->filho[idx], p);
	}else if(x->filho[idx + 1]->n >= T){
		int s = succ(x->filho[idx + 1]);
		x->chave[idx] = s;
		remover_de(x->filho[idx + 1], s);
	}else{
		juntar(x, idx);
		remover_de(x->filho[idx], k);
	}
}

static void remover_de(No *x, int k){
	int idx = 0;
	while(idx < x->n && x->chave[idx] < k) idx++;

	if(idx < x->n && x->chave[idx] == k){
		if(x->folha) remover_de_folha(x, idx);
		else remover_de_interno(x, idx);
	}else{
		if(x->folha){
			printf("elem. nao existe (%d)\n", k);
			return;
		}
		int fim = (idx == x->n);
		if(x->filho[idx]->n < T)
			preencher(x, idx);
		if(fim && idx > x->n)
			remover_de(x->filho[idx - 1], k);
		else
			remover_de(x->filho[idx], k);
	}
}

void remover_b(int k){
	if(raiz->n == 0 && raiz->folha){
		printf("elem. nao existe (%d)\n", k);
		return;
	}
	remover_de(raiz, k);
	printf("elem. removido (%d)\n", k);

	if(raiz->n == 0 && !raiz->folha){
		No *velha = raiz;
		raiz = raiz->filho[0];
		free(velha);
	}
}

static void imprimir_no(No *x){
	printf("[");
	for(int i = 0; i < x->n; i++){
		if(i) printf(" ");
		printf("%d", x->chave[i]);
	}
	printf("]");
}

void por_niveis(void){
	if(raiz == NULL || (raiz->n == 0 && raiz->folha)){
		printf("(vazia)\n");
		return;
	}
	No *fila[256];
	int ini = 0, fim = 0;
	fila[fim++] = raiz;
	fila[fim++] = NULL; /* marca de nivel */

	while(ini < fim){
		No *pt = fila[ini++];
		if(pt == NULL){
			printf("\n");
			if(ini < fim) fila[fim++] = NULL;
			continue;
		}
		imprimir_no(pt);
		printf(" ");
		if(!pt->folha){
			for(int i = 0; i <= pt->n; i++)
				fila[fim++] = pt->filho[i];
		}
	}
}

void mostrar(const char *titulo){
	printf("%s\n  ", titulo);
	por_niveis();
	printf("\n");
}

int main(int argc, char **argv){
	int seq_a[] = {16, 7, 19, 6, 12, 20, 10, 13, 9, 18, 17};
	int rem_a[] = {19, 13};
	int seq_b[] = {17, 22, 16, 29, 7, 4, 32, 2, 3, 34, 33, 1};
	int rem_b[] = {34, 7};
	int *seq = seq_a, *rem = rem_a, n = 11, nr = 2;
	int compact = 0;
	char titulo[64];

	for(int i = 1; i < argc; i++){
		if(strcmp(argv[i], "2024") == 0){
			seq = seq_b; rem = rem_b; n = 12; nr = 2;
		}else if(strcmp(argv[i], "compact") == 0){
			compact = 1;
		}
	}

	raiz = novo_no(1);

	printf("=== Arvore B (t=%d) Prova 2 ===\nInsercao:", T);
	for(int i = 0; i < n; i++) printf(" %d", seq[i]);
	printf("\nRemocao:");
	for(int i = 0; i < nr; i++) printf(" %d", rem[i]);
	printf("\n\n");

	for(int i = 0; i < n; i++){
		inserir_b(seq[i]);
		if(!compact){
			snprintf(titulo, sizeof(titulo), "Apos inserir %d:", seq[i]);
			mostrar(titulo);
		}
	}

	printf("======== APOS INSERCOES ========\n");
	mostrar("Arvore final:");

	for(int i = 0; i < nr; i++){
		printf("======== REMOVER %d ========\n", rem[i]);
		remover_b(rem[i]);
		snprintf(titulo, sizeof(titulo), "Apos remover %d:", rem[i]);
		mostrar(titulo);
	}

	return 0;
}
