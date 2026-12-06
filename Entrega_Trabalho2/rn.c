#include "rn.h"

#include <stdlib.h>

#define NEGRO 0
#define RUBRO 1

No *NIL;

void rn_iniciar(void) {
	if (NIL != NULL)
		return;
	NIL = (No *)malloc(sizeof(No));
	NIL->cor = NEGRO;
	NIL->chave = 0;
	NIL->esq = NIL->dir = NIL->pai = NIL;
}

static No *novo_no(int x) {
	No *pt = (No *)malloc(sizeof(No));
	pt->chave = x;
	pt->cor = RUBRO;
	pt->esq = pt->dir = pt->pai = NIL;
	return pt;
}

static void rot_esq(No **raiz, No *x) {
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

static void rot_dir(No **raiz, No *y) {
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

static void inserir_fixup(No **raiz, No *z) {
	while (z->pai->cor == RUBRO) {
		if (z->pai == z->pai->pai->esq) {
			No *tio = z->pai->pai->dir;
			if (tio->cor == RUBRO) {
				z->pai->cor = NEGRO;
				tio->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				z = z->pai->pai;
			} else {
				if (z == z->pai->dir) {
					z = z->pai;
					rot_esq(raiz, z);
				}
				z->pai->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				rot_dir(raiz, z->pai->pai);
			}
		} else {
			No *tio = z->pai->pai->esq;
			if (tio->cor == RUBRO) {
				z->pai->cor = NEGRO;
				tio->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				z = z->pai->pai;
			} else {
				if (z == z->pai->esq) {
					z = z->pai;
					rot_dir(raiz, z);
				}
				z->pai->cor = NEGRO;
				z->pai->pai->cor = RUBRO;
				rot_esq(raiz, z->pai->pai);
			}
		}
	}
	(*raiz)->cor = NEGRO;
}

int inserir_rn(No **raiz, int x) {
	No *z = novo_no(x);
	No *y = NIL;
	No *pt = *raiz;

	while (pt != NIL) {
		y = pt;
		if (x == pt->chave) {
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

static void transplantar(No **raiz, No *u, No *v) {
	if (u->pai == NIL)
		*raiz = v;
	else if (u == u->pai->esq)
		u->pai->esq = v;
	else
		u->pai->dir = v;
	v->pai = u->pai;
}

static No *minimo(No *pt) {
	while (pt->esq != NIL)
		pt = pt->esq;
	return pt;
}

static void remover_fixup(No **raiz, No *x) {
	while (x != *raiz && x->cor == NEGRO) {
		if (x == x->pai->esq) {
			No *w = x->pai->dir;
			if (w->cor == RUBRO) {
				w->cor = NEGRO;
				x->pai->cor = RUBRO;
				rot_esq(raiz, x->pai);
				w = x->pai->dir;
			}
			if (w->esq->cor == NEGRO && w->dir->cor == NEGRO) {
				w->cor = RUBRO;
				x = x->pai;
			} else {
				if (w->dir->cor == NEGRO) {
					w->esq->cor = NEGRO;
					w->cor = RUBRO;
					rot_dir(raiz, w);
					w = x->pai->dir;
				}
				w->cor = x->pai->cor;
				x->pai->cor = NEGRO;
				w->dir->cor = NEGRO;
				rot_esq(raiz, x->pai);
				x = *raiz;
			}
		} else {
			No *w = x->pai->esq;
			if (w->cor == RUBRO) {
				w->cor = NEGRO;
				x->pai->cor = RUBRO;
				rot_dir(raiz, x->pai);
				w = x->pai->esq;
			}
			if (w->dir->cor == NEGRO && w->esq->cor == NEGRO) {
				w->cor = RUBRO;
				x = x->pai;
			} else {
				if (w->esq->cor == NEGRO) {
					w->dir->cor = NEGRO;
					w->cor = RUBRO;
					rot_esq(raiz, w);
					w = x->pai->esq;
				}
				w->cor = x->pai->cor;
				x->pai->cor = NEGRO;
				w->esq->cor = NEGRO;
				rot_dir(raiz, x->pai);
				x = *raiz;
			}
		}
	}
	x->cor = NEGRO;
}

int remover_rn(No **raiz, int x) {
	No *z = *raiz;
	while (z != NIL && z->chave != x)
		z = (x < z->chave) ? z->esq : z->dir;

	if (z == NIL)
		return 0;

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

	if (y_cor_orig == NEGRO)
		remover_fixup(raiz, x_no);
	return 1;
}

int contar_nos(No *pt) {
	if (pt == NIL || pt == NULL)
		return 0;
	return 1 + contar_nos(pt->esq) + contar_nos(pt->dir);
}

/* Altura negra da subarvore; -1 se invalida (RR ou bh diferente). */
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

int eh_rn(No *raiz) {
	if (raiz != NIL && raiz->cor != NEGRO)
		return 0;
	return altura_negra(raiz) >= 0;
}

void liberar_rn(No *pt) {
	if (pt == NIL || pt == NULL)
		return;
	liberar_rn(pt->esq);
	liberar_rn(pt->dir);
	free(pt);
}

void rn_reiniciar(No **raiz) {
	liberar_rn(*raiz);
	*raiz = NIL;
}
