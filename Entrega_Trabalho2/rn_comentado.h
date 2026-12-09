/* rn_comentado.h — mesmo contrato de rn.h + rastreio para apresentacao */
#ifndef RN_H
#define RN_H

typedef struct no {
	int chave;
	int cor; /* 0 = NEGRO, 1 = RUBRO */
	struct no *esq, *dir, *pai;
} No;

/* Sentinela NIL (negro). Chamar rn_iniciar() antes de usar. */
extern No *NIL;

void rn_iniciar(void); /* cria NIL negro */
void rn_reiniciar(No **raiz); /* libera arvore e zera raiz */

/* Liga/desliga printf passo a passo (casos, rotacoes, cores). */
void rn_set_trace(int ligado);

int inserir_rn(No **raiz, int x); /* 1 ok, 0 duplicata; no nasce RUBRO + inserir_fixup */
int remover_rn(No **raiz, int x); /* 1 ok, 0 nao existe; se y negro -> remover_fixup CASOS 1-4 */

int contar_nos(No *pt); /* pedido PDF: contar nos */
/* 1 se RN valida (raiz negra, sem RR, alturas negras iguais). */
int eh_rn(No *raiz); /* pedido PDF: raiz negra, sem RR, bh iguais */
void liberar_rn(No *pt);

#endif
