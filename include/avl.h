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
 * @brief Compara se a > b e retorna o maior valor 
 * 
 * @param a 
 * @param b 
 * @return int 
 */
int  avl_maior(int a, int b);

/**
 * @brief 
 * 
 * @param n 
 */
void avl_atualizarAltura(No *n);

/**
 * @brief 
 * 
 * @param n 
 * @return int 
 */
int  avl_fatorBalanceamento(No *n);

/**
 * @brief 
 * 
 * @param y 
 * @return No* 
 */
No* avl_rotacaoDireita(No *y);

/**
 * @brief 
 * 
 * @param x 
 * @return No* 
 */
No* avl_rotacaoEsquerda(No *x);

/**
 * @brief 
 * 
 * @param n 
 * @return No* 
 */
No* avl_minimo(No *n);

/**
 * @brief 
 * 
 * @param raiz 
 * @param chave 
 * @return No* 
 */
No* avl_inserir(No *raiz, int chave);

/**
 * @brief 
 * 
 * @param raiz 
 * @param chave 
 * @return No* 
 */
No* avl_remover(No *raiz, int chave);

/**
 * @brief 
 * 
 * @param n 
 * @return int 
 */
int avl_alturaReal(No *n);

/**
 * @brief 
 * 
 * @param n 
 * @return int 
 */
int avl_ehAVL(No *n);

/**
 * @brief 
 * 
 * @param raiz 
 */
void avl_emOrdem(No *raiz);

/**
 * @brief 
 * 
 * @param raiz 
 */
void avl_liberarArvore(No *raiz);

#endif // AVL_H