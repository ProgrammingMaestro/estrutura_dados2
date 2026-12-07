#ifndef AVL_H
#define AVL_H

#include "carro.h"
/*
 * avl.h - Arvore AVL (Estrutura de Dados 2)
 *
 * Convencao adotada (a mesma das aulas e da prova):
 *   FB(n) = altura(n->esq) - altura(n->dir)
 */

/**
 * @brief struct do No com ponteiro para a subarvore da direita e subarvore da esquerda e o campo inteiro para altura do no
 * 
 */
typedef struct No {
    Carro* carro;
    struct No *esq;
    struct No *dir;
    int altura;
} No;

No* avl_criarNo(Carro* carro);

int avl_altura(No *raiz);

int  avl_maior(int a, int b);

void avl_atualizarAltura(No *raiz);

int  avl_fatorBalanceamento(No *raiz);

No* avl_rotacaoDireita(No *y);

No* avl_rotacaoEsquerda(No *x);

No* avl_minimo(No *raiz);

No* avl_inserir(No *raiz, Carro* carro);

No* avl_remover(No *raiz, int inicio_cm);

No* avl_buscarInicio(No *raiz, int inicio_cm);

int avl_alturaReal(No *raiz);

int avl_ehAVL(No *raiz);

void avl_emOrdem(No *raiz);

void avl_liberarArvore(No *raiz);

#endif // AVL_H