#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Rubro-Negra (Cormen / aula)
 *
 * Sequencia da Prova 2 antiga:
 *   inserir: 16 7 19 6 12 20 10 13 9 18 17
 *   remover: 16, depois 12, depois 10
 *
 * Cor: 0 = NEGRO, 1 = RUBRO
 * NIL sentinela: preto, chave irrelevante
 */

#define NEGRO 0
#define RUBRO 1

typedef struct no {
	int chave;
	int cor;
	struct no *esq, *dir, *pai;
} No;

static No *NIL;   /* sentinela global */
static No *raiz;

static No *novo_no(int x){
	No *pt = (No*)malloc(sizeof(No));
	pt->chave = x;
	pt->cor = RUBRO;
	pt->esq = pt->dir = pt->pai = NIL;
	return pt;
}

static void rot_esq(No *x){
	No *y = x->dir;
	x->dir = y->esq;
	if(y->esq != NIL) y->esq->pai = x;
	y->pai = x->pai;
	if(x->pai == NIL) raiz = y;
	else if(x == x->pai->esq) x->pai->esq = y;
	else x->pai->dir = y;
	y->esq = x;
	x->pai = y;
}

static void rot_dir(No *y){
	No *x = y->esq;
	y->esq = x->dir;
	if(x->dir != NIL) x->dir->pai = y;
	x->pai = y->pai;
	if(y->pai == NIL) raiz = x;
	else if(y == y->pai->esq) y->pai->esq = x;
	else y->pai->dir = x;
	x->dir = y;
	y->pai = x;
}

static void inserir_fixup(No *z){
	while(z->pai->cor == RUBRO){
		if(z->pai == z->pai->pai->esq){
			No *tio = z->pai->pai->dir;
			if(tio->cor == RUBRO){                 /* Caso 1 */
				z->pai->cor = NEGRO;
				tio->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				z = z->pai->pai;
			}else{
				if(z == z->pai->dir){              /* Caso 2 */
					z = z->pai;
					rot_esq(z);
				}
				z->pai->cor = NEGRO;              /* Caso 3 */
				z->pai->pai->cor = RUBRO;
				rot_dir(z->pai->pai);
			}
		}else{ /* espelho */
			No *tio = z->pai->pai->esq;
			if(tio->cor == RUBRO){
				z->pai->cor = NEGRO;
				tio->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				z = z->pai->pai;
			}else{
				if(z == z->pai->esq){
					z = z->pai;
					rot_dir(z);
				}
				z->pai->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				rot_esq(z->pai->pai);
			}
		}
	}
	raiz->cor = NEGRO;
}

void inserir_rn(int x){
	No *z = novo_no(x);
	No *y = NIL;
	No *pt = raiz;

	while(pt != NIL){
		y = pt;
		if(x == pt->chave){
			printf("elem. ja existe (%d)\n", x);
			free(z);
			return;
		}
		pt = (x < pt->chave) ? pt->esq : pt->dir;
	}

	z->pai = y;
	if(y == NIL) raiz = z;
	else if(x < y->chave) y->esq = z;
	else y->dir = z;

	inserir_fixup(z);
}

static void transplantar(No *u, No *v){
	if(u->pai == NIL) raiz = v;
	else if(u == u->pai->esq) u->pai->esq = v;
	else u->pai->dir = v;
	v->pai = u->pai;
}

static No *minimo(No *pt){
	while(pt->esq != NIL) pt = pt->esq;
	return pt;
}

static void remover_fixup(No *x){
	while(x != raiz && x->cor == NEGRO){
		if(x == x->pai->esq){
			No *w = x->pai->dir;
			if(w->cor == RUBRO){                   /* Caso 1 */
				w->cor = NEGRO;
				x->pai->cor = RUBRO;
				rot_esq(x->pai);
				w = x->pai->dir;
			}
			if(w->esq->cor == NEGRO && w->dir->cor == NEGRO){ /* Caso 2 */
				w->cor = RUBRO;
				x = x->pai;
			}else{
				if(w->dir->cor == NEGRO){          /* Caso 3 */
					w->esq->cor = NEGRO;
					w->cor = RUBRO;
					rot_dir(w);
					w = x->pai->dir;
				}
				w->cor = x->pai->cor;             /* Caso 4 */
				x->pai->cor = NEGRO;
				w->dir->cor = NEGRO;
				rot_esq(x->pai);
				x = raiz;
			}
		}else{ /* espelho */
			No *w = x->pai->esq;
			if(w->cor == RUBRO){
				w->cor = NEGRO;
				x->pai->cor = RUBRO;
				rot_dir(x->pai);
				w = x->pai->esq;
			}
			if(w->dir->cor == NEGRO && w->esq->cor == NEGRO){
				w->cor = RUBRO;
				x = x->pai;
			}else{
				if(w->esq->cor == NEGRO){
					w->dir->cor = NEGRO;
					w->cor = RUBRO;
					rot_esq(w);
					w = x->pai->esq;
				}
				w->cor = x->pai->cor;
				x->pai->cor = NEGRO;
				w->esq->cor = NEGRO;
				rot_dir(x->pai);
				x = raiz;
			}
		}
	}
	x->cor = NEGRO;
}

void remover_rn(int x){
	No *z = raiz;
	while(z != NIL && z->chave != x)
		z = (x < z->chave) ? z->esq : z->dir;

	if(z == NIL){
		printf("elem. nao existe (%d)\n", x);
		return;
	}

	No *y = z;
	int y_cor_orig = y->cor;
	No *x_no;

	if(z->esq == NIL){
		x_no = z->dir;
		transplantar(z, z->dir);
	}else if(z->dir == NIL){
		x_no = z->esq;
		transplantar(z, z->esq);
	}else{
		y = minimo(z->dir);
		y_cor_orig = y->cor;
		x_no = y->dir;
		if(y->pai == z){
			x_no->pai = y;
		}else{
			transplantar(y, y->dir);
			y->dir = z->dir;
			y->dir->pai = y;
		}
		transplantar(z, y);
		y->esq = z->esq;
		y->esq->pai = y;
		y->cor = z->cor;
	}

	free(z);
	printf("elem. removido (%d)\n", x);

	if(y_cor_orig == NEGRO)
		remover_fixup(x_no);
}

int contar_nos(No *pt){
	if(pt == NIL) return 0;
	return 1 + contar_nos(pt->esq) + contar_nos(pt->dir);
}

/* Altura negra; -1 se invalida (RR ou bh diferente). */
static int altura_negra(No *pt){
	int he, hd;
	if(pt == NIL) return 0;
	if(pt->cor == RUBRO && (pt->esq->cor == RUBRO || pt->dir->cor == RUBRO))
		return -1;
	he = altura_negra(pt->esq);
	hd = altura_negra(pt->dir);
	if(he < 0 || hd < 0 || he != hd) return -1;
	return he + (pt->cor == NEGRO ? 1 : 0);
}

int eh_rn(No *r){
	if(r != NIL && r->cor != NEGRO) return 0;
	return altura_negra(r) >= 0;
}

void in_ordem(No *pt){
	if(pt == NIL) return;
	in_ordem(pt->esq);
	printf("%d%c ", pt->chave, pt->cor == RUBRO ? 'R' : 'N');
	in_ordem(pt->dir);
}

void pre_ordem(No *pt){
	if(pt == NIL) return;
	printf("%d%c ", pt->chave, pt->cor == RUBRO ? 'R' : 'N');
	pre_ordem(pt->esq);
	pre_ordem(pt->dir);
}

void por_niveis(No *r){
	if(r == NIL) return;
	No *fila[256];
	int ini = 0, fim = 0;
	fila[fim++] = r;
	while(ini < fim){
		No *pt = fila[ini++];
		printf("%d%c ", pt->chave, pt->cor == RUBRO ? 'R' : 'N');
		if(pt->esq != NIL) fila[fim++] = pt->esq;
		if(pt->dir != NIL) fila[fim++] = pt->dir;
	}
}

static void imprimir_sub(No *pt, const char *pref){
	char pe[128], pd[128];
	printf("%d%c\n", pt->chave, pt->cor == RUBRO ? 'R' : 'N');
	if(pt->esq == NIL && pt->dir == NIL) return;

	snprintf(pe, sizeof(pe), "%s%s", pref, pt->dir != NIL ? "│      " : "       ");
	snprintf(pd, sizeof(pd), "%s%s", pref, "       ");

	if(pt->esq != NIL){
		printf("%s%s", pref, pt->dir != NIL ? "├──[E] " : "└──[E] ");
		imprimir_sub(pt->esq, pe);
	}
	if(pt->dir != NIL){
		printf("%s└──[D] ", pref);
		imprimir_sub(pt->dir, pd);
	}
}

void mostrar(const char *titulo){
	printf("%s\n", titulo);
	if(raiz == NIL){
		printf("  (vazia)\n\n");
		return;
	}
	printf("  arvore (chave+cor):  [nos=%d eh_rn=%d]\n", contar_nos(raiz), eh_rn(raiz));
	imprimir_sub(raiz, "");
	printf("  pre: ");
	pre_ordem(raiz);
	printf("\n  por niveis: ");
	por_niveis(raiz);
	printf("\n  in-ordem: ");
	in_ordem(raiz);
	printf("\n\n");
}

static void liberar(No *pt){
	if(pt == NIL) return;
	liberar(pt->esq);
	liberar(pt->dir);
	free(pt);
}

/* argv: (vazio)=seq classica; 2024=seq provas 2023/2024; compact=so finais */
int main(int argc, char **argv){
	int seq_a[] = {16, 7, 19, 6, 12, 20, 10, 13, 9, 18, 17};
	int rem_a[] = {16, 12, 10};
	int seq_b[] = {17, 22, 16, 29, 7, 4, 32, 2, 3, 34, 33, 1};
	int rem_b[] = {22, 34, 29};
	int *seq = seq_a, *rem = rem_a, n = 11, nr = 3;
	int compact = 0;
	char titulo[64];

	for(int i = 1; i < argc; i++){
		if(strcmp(argv[i], "2024") == 0){
			seq = seq_b; rem = rem_b; n = 12; nr = 3;
		}else if(strcmp(argv[i], "compact") == 0){
			compact = 1;
		}
	}

	NIL = (No*)malloc(sizeof(No));
	NIL->cor = NEGRO;
	NIL->esq = NIL->dir = NIL->pai = NIL;
	raiz = NIL;

	printf("=== Rubro-Negra Prova 2 ===\nInsercao:");
	for(int i = 0; i < n; i++) printf(" %d", seq[i]);
	printf("\nRemocao:");
	for(int i = 0; i < nr; i++) printf(" %d", rem[i]);
	printf("\n\n");

	for(int i = 0; i < n; i++){
		inserir_rn(seq[i]);
		if(!compact){
			snprintf(titulo, sizeof(titulo), "Apos inserir %d:", seq[i]);
			mostrar(titulo);
		}
	}
	printf("======== APOS INSERCOES ========\n");
	mostrar("Arvore:");

	for(int i = 0; i < nr; i++){
		printf("======== REMOVER %d ========\n", rem[i]);
		remover_rn(rem[i]);
		snprintf(titulo, sizeof(titulo), "Apos remover %d:", rem[i]);
		mostrar(titulo);
	}

	liberar(raiz);
	free(NIL);
	return 0;
}
