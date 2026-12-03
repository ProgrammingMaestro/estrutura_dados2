#ifndef AVL_H
#define AVL_H

/*
 * avl.h - Arvore AVL (Estrutura de Dados 2)
 *
 * Convencao adotada (a mesma das aulas e da prova):
 *   - altura de arvore vazia (NULL) = -1
 *   - altura de folha               =  0
 *   - FB(n) = altura(n->esq) - altura(n->dir)
 */

/**
 * @brief struct do No com ponteiro para a subarvore da direita e subarvore da esquerda e o campo inteiro para altura do no
 * 
 */
typedef struct No {
    int chave;
    struct No *esq;
    struct No *dir;
    int altura;
} No;

/**
 * @brief Cria e retorna um novo ponteiro No com a chave 
 * 
 * @param chave 
 * @return No* 
 */
No* avl_criarNo(int chave);

/**
 * @brief Acessa o No pelo ponteiro e retorna a sua altura
 * 
 * @param n 
 * @return int 
 */
int avl_altura(No *n);

/**
 * @brief Compara se a > b e retorna 0 (falso) ou 1 (verdadeiro) em int 
 * 
 * @param a 
 * @param b 
 * @return int 
 */
int  avl_maior(int a, int b);
void avl_atualizarAltura(No *n);
int  avl_fatorBalanceamento(No *n);

/* ---- Parte 5: rotacoes ---- */
No* avl_rotacaoDireita(No *y);
No* avl_rotacaoEsquerda(No *x);

/* ---- Parte 6: insercao ---- */
No* avl_inserir(No *raiz, int chave);

/* ---- Parte 7: remocao ---- */
No* avl_minimo(No *n);
No* avl_remover(No *raiz, int chave);

/* ---- Verificacao do invariante (caderno de remocao) ---- */
int avl_alturaReal(No *n);
int avl_ehAVL(No *n);

/* ---- Auxiliares (nao fazem parte do material das aulas) ---- */
void avl_emOrdem(No *raiz);     /* imprime o percurso em ordem */
void avl_liberarArvore(No *raiz);

#endif /* AVL_H */