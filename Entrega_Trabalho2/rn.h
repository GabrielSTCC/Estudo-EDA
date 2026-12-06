#ifndef RN_H
#define RN_H

typedef struct no {
	int chave;
	int cor; /* 0 = NEGRO, 1 = RUBRO */
	struct no *esq, *dir, *pai;
} No;

/* Sentinela NIL (negro). Chamar rn_iniciar() antes de usar. */
extern No *NIL;

void rn_iniciar(void);
void rn_reiniciar(No **raiz); /* libera arvore e zera raiz */

int inserir_rn(No **raiz, int x); /* 1 ok, 0 duplicata */
int remover_rn(No **raiz, int x); /* 1 ok, 0 nao existe */

int contar_nos(No *pt);
/* 1 se RN valida (raiz negra, sem RR, alturas negras iguais). */
int eh_rn(No *raiz);
void liberar_rn(No *pt);

#endif
