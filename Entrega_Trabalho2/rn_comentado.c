#include "rn_comentado.h"

#include <stdio.h>
#include <stdlib.h>

#define NEGRO 0
#define RUBRO 1

No *NIL;
/* Padrao ON: impressao passo a passo sempre, ate stress/demo desligarem. */
static int rn_trace = 1;

// Liga ou desliga o rastro passo a passo das operacoes.
void rn_set_trace(int ligado) {
	rn_trace = ligado ? 1 : 0;
}

// Converte codigo de cor para texto (RUBRO/NEGRO).
static const char *cor_str(int c) {
	return c == RUBRO ? "RUBRO" : "NEGRO";
}

// Devolve a chave do no, ou -1 se for NIL/NULL.
static int chave_ou(No *p) {
	return (p == NIL || p == NULL) ? -1 : p->chave;
}

// Cria o sentinela NIL (preto) uma unica vez.
void rn_iniciar(void) {
	if (NIL != NULL)
		return;
	NIL = (No *)malloc(sizeof(No));
	NIL->cor = NEGRO;
	NIL->chave = 0;
	NIL->esq = NIL->dir = NIL->pai = NIL;
}

// Aloca no novo com filhos/pai NIL, nascendo RUBRO.
static No *novo_no(int x) {
	No *pt = (No *)malloc(sizeof(No));
	pt->chave = x;
	/* NARRA: no inserido sempre como RUBRO */
	pt->cor = RUBRO;
	pt->esq = pt->dir = pt->pai = NIL;
	return pt;
}

// Rotaciona a esquerda em torno de x (filho direito sobe).
/* NARRA: rotacao SIMPLES a esquerda */
static void rot_esq(No **raiz, No *x) {
	if (rn_trace)
		printf("    rotacao SIMPLES ESQUERDA no no %d\n", x->chave);
	No *y = x->dir;
	x->dir = y->esq;
	if (y->esq != NIL)
		y->esq->pai = x;
	y->pai = x->pai;
	if (x->pai == NIL)
		*raiz = y;
	else if (x == x->pai->esq)
		x->pai->esq = y;
	else
		x->pai->dir = y;
	y->esq = x;
	x->pai = y;
}

// Rotaciona a direita em torno de y (filho esquerdo sobe).
/* NARRA: rotacao SIMPLES a direita */
static void rot_dir(No **raiz, No *y) {
	if (rn_trace)
		printf("    rotacao SIMPLES DIREITA no no %d\n", y->chave);
	No *x = y->esq;
	y->esq = x->dir;
	if (x->dir != NIL)
		x->dir->pai = y;
	x->pai = y->pai;
	if (y->pai == NIL)
		*raiz = x;
	else if (y == y->pai->esq)
		y->pai->esq = x;
	else
		y->pai->dir = x;
	x->dir = y;
	y->pai = x;
}

// Restaura propriedades RN apos insercao (casos 1-3 e espelhos).
static void inserir_fixup(No **raiz, No *z) {
	while (z->pai->cor == RUBRO) {
		if (z->pai == z->pai->pai->esq) {
			No *tio = z->pai->pai->dir;
			/* INSERCAO CASO 1: tio RUBRO -> recoloracao; sobe ao avo */
			if (tio->cor == RUBRO) {
				if (rn_trace)
					printf("  [INSERCAO CASO 1] tio %d RUBRO -> recoloracao; sobe ao avo %d\n",
					       chave_ou(tio), z->pai->pai->chave);
				z->pai->cor = NEGRO;
				tio->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				if (rn_trace)
					printf("    cores: pai %d=NEGRO, tio %d=NEGRO, avo %d=RUBRO\n",
					       z->pai->chave, chave_ou(tio), z->pai->pai->chave);
				z = z->pai->pai;
			} else {
				int fez_dupla = 0;
				/* INSERCAO CASO 2: tio NEGRO + zig-zag -> rotacao no pai (simples) */
				if (z == z->pai->dir) {
					if (rn_trace)
						printf("  [INSERCAO CASO 2] tio NEGRO + zig-zag -> 1a metade da DUPLA\n");
					z = z->pai;
					rot_esq(raiz, z); /* 1a metade da dupla */
					fez_dupla = 1;
				}
				/* INSERCAO CASO 3: linha -> pai NEGRO, avo RUBRO, rot no avo (dupla = 2+3) */
				/* rotacao dupla: o no novo sobe p/ lugar do avo; o avo vira filho a direita */
				if (rn_trace)
					printf("  [INSERCAO CASO 3]%s pai=NEGRO avo=RUBRO + rot no avo\n",
					       fez_dupla ? " (2a metade DUPLA)" : "");
				z->pai->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				if (rn_trace)
					printf("    cores: pai %d=NEGRO, avo %d=RUBRO\n",
					       z->pai->chave, z->pai->pai->chave);
				rot_dir(raiz, z->pai->pai); /* 2a metade: no sobe, avo desce a direita */
			}
		} else {
			No *tio = z->pai->pai->esq;
			/* INSERCAO CASO 1 (espelho): tio RUBRO */
			if (tio->cor == RUBRO) {
				if (rn_trace)
					printf("  [INSERCAO CASO 1 espelho] tio RUBRO -> recoloracao\n");
				z->pai->cor = NEGRO;
				tio->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				if (rn_trace)
					printf("    cores: pai %d=NEGRO, tio %d=NEGRO, avo %d=RUBRO\n",
					       z->pai->chave, chave_ou(tio), z->pai->pai->chave);
				z = z->pai->pai;
			} else {
				int fez_dupla = 0;
				/* INSERCAO CASO 2 (espelho): rot_dir no pai */
				if (z == z->pai->esq) {
					if (rn_trace)
						printf("  [INSERCAO CASO 2 espelho] 1a metade da DUPLA\n");
					z = z->pai;
					rot_dir(raiz, z); /* 1a metade da dupla (espelho) */
					fez_dupla = 1;
				}
				/* INSERCAO CASO 3 (espelho): rot_esq no avo */
				/* rotacao dupla: o no novo sobe p/ lugar do avo; o avo vira filho a esquerda */
				if (rn_trace)
					printf("  [INSERCAO CASO 3 espelho]%s\n",
					       fez_dupla ? " (2a metade DUPLA)" : "");
				z->pai->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				if (rn_trace)
					printf("    cores: pai %d=NEGRO, avo %d=RUBRO\n",
					       z->pai->chave, z->pai->pai->chave);
				rot_esq(raiz, z->pai->pai); /* 2a metade: no sobe, avo desce a esquerda */
			}
		}
	}
	/* NARRA: raiz sempre pintada de PRETO no fim */
	(*raiz)->cor = NEGRO;
	if (rn_trace)
		printf("  raiz %d pintada de NEGRO\n", (*raiz)->chave);
}

// Insere chave x (BST) e chama fix-up; ignora duplicata.
int inserir_rn(No **raiz, int x) {
	if (rn_trace)
		printf(">> INSERIR %d (nasce RUBRO)\n", x);
	No *z = novo_no(x);
	No *y = NIL;
	No *pt = *raiz;

	while (pt != NIL) {
		y = pt;
		if (x == pt->chave) {
			if (rn_trace)
				printf("  (duplicata, ignora)\n");
			free(z);
			return 0;
		}
		pt = (x < pt->chave) ? pt->esq : pt->dir;
	}

	z->pai = y;
	if (y == NIL)
		*raiz = z;
	else if (x < y->chave)
		y->esq = z;
	else
		y->dir = z;

	inserir_fixup(raiz, z);
	return 1;
}

// Substitui a subarvore enraizada em u pela enraizada em v.
static void transplantar(No **raiz, No *u, No *v) {
	if (u->pai == NIL)
		*raiz = v;
	else if (u == u->pai->esq)
		u->pai->esq = v;
	else
		u->pai->dir = v;
	v->pai = u->pai;
}

// Devolve o no de menor chave na subarvore.
static No *minimo(No *pt) {
	while (pt->esq != NIL)
		pt = pt->esq;
	return pt;
}

// Corrige deficit de preto apos remocao (CASOS 1-4 e espelhos).
static void remover_fixup(No **raiz, No *x) {
	while (x != *raiz && x->cor == NEGRO) {
		if (x == x->pai->esq) {
			No *w = x->pai->dir;
			/* CASO 1 remocao: irmao w RUBRO */
			if (w->cor == RUBRO) {
				if (rn_trace)
					printf("  [REMOCAO CASO 1] irmao %d RUBRO\n", w->chave);
				w->cor = NEGRO;
				x->pai->cor = RUBRO;
				if (rn_trace)
					printf("    cores: irmao %d=NEGRO, pai %d=RUBRO\n",
					       w->chave, x->pai->chave);
				rot_esq(raiz, x->pai);
				w = x->pai->dir;
			}
			/* CASO 2: w NEGRO e ambos sobrinhos NEGROS -> sobe deficit */
			if (w->esq->cor == NEGRO && w->dir->cor == NEGRO) {
				if (rn_trace)
					printf("  [REMOCAO CASO 2] irmao %d e sobrinhos NEGROS -> sobe deficit\n",
					       w->chave);
				w->cor = RUBRO;
				if (rn_trace)
					printf("    cores: irmao %d=RUBRO; deficit sobe ao pai %d\n",
					       w->chave, x->pai->chave);
				x = x->pai;
			} else {
				/* CASO 3: longe NEGRO, perto RUBRO -> rot em w */
				if (w->dir->cor == NEGRO) {
					if (rn_trace)
						printf("  [REMOCAO CASO 3] perto RUBRO, longe NEGRO -> rot no irmao\n");
					w->esq->cor = NEGRO;
					w->cor = RUBRO;
					if (rn_trace)
						printf("    cores: perto %d=NEGRO, irmao %d=RUBRO\n",
						       chave_ou(w->esq), w->chave);
					rot_dir(raiz, w);
					w = x->pai->dir;
				}
				/* CASO 4: longe RUBRO -> w herda cor do pai; rot no pai */
				if (rn_trace)
					printf("  [REMOCAO CASO 4] longe RUBRO -> fecha\n");
				w->cor = x->pai->cor;
				x->pai->cor = NEGRO;
				w->dir->cor = NEGRO;
				if (rn_trace)
					printf("    cores: irmao %d=%s, pai %d=NEGRO, longe %d=NEGRO\n",
					       w->chave, cor_str(w->cor), x->pai->chave,
					       chave_ou(w->dir));
				rot_esq(raiz, x->pai);
				x = *raiz;
			}
		} else {
			No *w = x->pai->esq;
			/* CASO 1 espelho */
			if (w->cor == RUBRO) {
				if (rn_trace)
					printf("  [REMOCAO CASO 1 espelho] irmao %d RUBRO\n", w->chave);
				w->cor = NEGRO;
				x->pai->cor = RUBRO;
				if (rn_trace)
					printf("    cores: irmao %d=NEGRO, pai %d=RUBRO\n",
					       w->chave, x->pai->chave);
				rot_dir(raiz, x->pai);
				w = x->pai->esq;
			}
			/* CASO 2 espelho */
			if (w->dir->cor == NEGRO && w->esq->cor == NEGRO) {
				if (rn_trace)
					printf("  [REMOCAO CASO 2 espelho] sobe deficit\n");
				w->cor = RUBRO;
				if (rn_trace)
					printf("    cores: irmao %d=RUBRO; deficit sobe ao pai %d\n",
					       w->chave, x->pai->chave);
				x = x->pai;
			} else {
				/* CASO 3 espelho */
				if (w->esq->cor == NEGRO) {
					if (rn_trace)
						printf("  [REMOCAO CASO 3 espelho]\n");
					w->dir->cor = NEGRO;
					w->cor = RUBRO;
					if (rn_trace)
						printf("    cores: perto %d=NEGRO, irmao %d=RUBRO\n",
						       chave_ou(w->dir), w->chave);
					rot_esq(raiz, w);
					w = x->pai->esq;
				}
				/* CASO 4 espelho */
				if (rn_trace)
					printf("  [REMOCAO CASO 4 espelho]\n");
				w->cor = x->pai->cor;
				x->pai->cor = NEGRO;
				w->esq->cor = NEGRO;
				if (rn_trace)
					printf("    cores: irmao %d=%s, pai %d=NEGRO, longe %d=NEGRO\n",
					       w->chave, cor_str(w->cor), x->pai->chave,
					       chave_ou(w->esq));
				rot_dir(raiz, x->pai);
				x = *raiz;
			}
		}
	}
	x->cor = NEGRO;
	if (rn_trace)
		printf("  fim fixup: pinta substituto de NEGRO (chave=%d)\n", chave_ou(x));
}

// Remove chave x (Cormen) e chama fix-up se o extraido era NEGRO.
int remover_rn(No **raiz, int x) {
	if (rn_trace)
		printf(">> REMOVER %d\n", x);
	No *z = *raiz;
	while (z != NIL && z->chave != x)
		z = (x < z->chave) ? z->esq : z->dir;

	if (z == NIL) {
		if (rn_trace)
			printf("  (chave nao existe)\n");
		return 0;
	}

	No *y = z;
	int y_cor_orig = y->cor;
	No *x_no;

	if (z->esq == NIL) {
		x_no = z->dir;
		transplantar(raiz, z, z->dir);
	} else if (z->dir == NIL) {
		x_no = z->esq;
		transplantar(raiz, z, z->esq);
	} else {
		y = minimo(z->dir);
		y_cor_orig = y->cor;
		x_no = y->dir;
		if (y->pai == z) {
			x_no->pai = y;
		} else {
			transplantar(raiz, y, y->dir);
			y->dir = z->dir;
			y->dir->pai = y;
		}
		transplantar(raiz, z, y);
		y->esq = z->esq;
		y->esq->pai = y;
		y->cor = z->cor;
	}

	free(z);

	if (y_cor_orig == NEGRO) {
		if (rn_trace)
			printf("  no extraido era NEGRO -> remover_fixup\n");
		remover_fixup(raiz, x_no);
	} else if (rn_trace) {
		printf("  no extraido era RUBRO -> sem fixup\n");
	}
	return 1;
}

// Conta nos reais da subarvore (ignora NIL).
int contar_nos(No *pt) {
	if (pt == NIL || pt == NULL)
		return 0;
	return 1 + contar_nos(pt->esq) + contar_nos(pt->dir);
}

// Altura negra da subarvore; -1 se invalida (RR ou bh diferente).
static int altura_negra(No *pt) {
	int he, hd;
	if (pt == NIL)
		return 0;
	if (pt->cor == RUBRO &&
	    (pt->esq->cor == RUBRO || pt->dir->cor == RUBRO))
		return -1;
	he = altura_negra(pt->esq);
	hd = altura_negra(pt->dir);
	if (he < 0 || hd < 0 || he != hd)
		return -1;
	return he + (pt->cor == NEGRO ? 1 : 0);
}

// Verifica se a arvore e RN: raiz negra e alturas negras validas.
int eh_rn(No *raiz) {
	if (raiz != NIL && raiz->cor != NEGRO)
		return 0;
	return altura_negra(raiz) >= 0;
}

// Libera nos reais da subarvore (nao libera NIL).
void liberar_rn(No *pt) {
	if (pt == NIL || pt == NULL)
		return;
	liberar_rn(pt->esq);
	liberar_rn(pt->dir);
	free(pt);
}

// Esvazia a arvore e aponta a raiz para NIL.
void rn_reiniciar(No **raiz) {
	liberar_rn(*raiz);
	*raiz = NIL;
}
