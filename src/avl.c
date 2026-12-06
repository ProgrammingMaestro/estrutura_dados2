/**
 * @file avl.c
 * @author Juan Carlos (juan.lopes3@estudante.ifms.edu.br)
 * @brief Funcoes da avl retiradas dos materiais das aulas
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

No* avl_criarNo(int chave) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        fprintf(stderr, "Sem memoria!\n");
        exit(EXIT_FAILURE);
    }
    novo->chave = chave;
    novo->esq = NULL;
    novo->dir = NULL;
    novo->altura = 0;
    return novo;
}

int avl_altura(No *n) {
    if (n == NULL) return -1;
    return n->altura;
}

int avl_maior(int a, int b) {
    return (a > b) ? a : b;
}

void avl_atualizarAltura(No *n) {
    if (n == NULL) return;
    n->altura = 1 + avl_maior(avl_altura(n->esq),
                          avl_altura(n->dir));
}

int avl_fatorBalanceamento(No *n) {
    if (n == NULL) return 0;
    return avl_altura(n->esq) - avl_altura(n->dir);
}

/*
x e quem comeca subindo virando a subarvore esquerda de y
cria uma subarvore usando a subarvore direita de x  
y desce para a subarvore direita de x
e a antiga subarvore direita de x vai para a subarvore esquerda de y
IMPORTANTE: atualizar as alturas PRIMEIRO do no que desceu (y) 
depois de quem subiu (x).
Agora returna a nova raiz x.
*/
No* avl_rotacaoDireita(No *y) {
    No *x = y->esq; //desce
    No *T2 = x->dir; //auxiliar/backup

    x->dir = y; //desce
    y->esq = T2; //retorna subarvore pro no que desceu,

    avl_atualizarAltura(y);
    avl_atualizarAltura(x);

    return x;
}

/*
Praticamente a mesma coisa da rotacao para direita só que invertida
*/
No* avl_rotacaoEsquerda(No *x) {
    No *y = x->dir; //sobe o y
    No *T2 = y->esq; //auxiliar/backup

    y->esq = x;//desce o x para esquerda de y
    x->dir = T2; //troca o pai da subarvore

    avl_atualizarAltura(x);
    avl_atualizarAltura(y);

    return y;
}

/*
Curiosamente eu fui olhar nos pdfs das aulas e a parte 6 do conteúdo falando da Insersão na AVL não está no Moodle
Então tive que fazer ela meio que na mão meio que no frankstein de outros códigos, tentando manter o mesmo estilo limpinho das outras funções
*/
No* avl_inserir(No *raiz, int chave) {
    if (raiz == NULL) return avl_criarNo(chave); //caso base, raiz vazia = criar arvore

    if (chave < raiz->chave)
        raiz->esq = avl_inserir(raiz->esq, chave); //No preenchido e chave menor que a atual entao chama a funcao denovo na esquerda
    else if (chave > raiz->chave)
        raiz->dir = avl_inserir(raiz->dir, chave); //No preenchido e chave maior então entra pra direita
    else
        return raiz; //caso a chave for igual apenas retorna o no atual sem fazer nada.

    //inseriu agora tem que mudar a altura do nos por causa da recursao ele vai chamando a funcao (e todo o codigo abaixo) de volta ate a raiz
    avl_atualizarAltura(raiz);

    // Rebalancear, essa parte estava nos pdfs eu peguei esse código de lá.
    int fb = avl_fatorBalanceamento(raiz);
    if (fb > 1 && chave < raiz->esq->chave)         /* LL */
        return avl_rotacaoDireita(raiz);
    if (fb > 1 && chave > raiz->esq->chave) {       /* LR */
        raiz->esq = avl_rotacaoEsquerda(raiz->esq);
        return avl_rotacaoDireita(raiz);
    }
    if (fb < -1 && chave > raiz->dir->chave)        /* RR */
        return avl_rotacaoEsquerda(raiz);
    if (fb < -1 && chave < raiz->dir->chave) {      /* RL */
        raiz->dir = avl_rotacaoDireita(raiz->dir);
        return avl_rotacaoEsquerda(raiz);
    }

    //passou por tudo isso agora retorna a raiz original de onde voce inseriu
    //tem um pequeno bug que tecnicamente se voce passar qualquer no mesmo que ele nao seja a raiz verdadeira da arvore
    //vai ser capaz de inserir nesse no como se ele fosse a verdadeira raiz da arvore, dependendo do uso pode ser um comportamento indesejado 
    //porem, irrelevante para o nosso caso de uso, apenas uma observacao
    return raiz;
}

//aqui são as funções para remoção, também retiradas dos pdfs 
No* avl_minimo(No *n) {
    while (n->esq != NULL)
        n = n->esq;
    return n;
}

//so mexi um pouco nos comentarios e identacao tava usando tabs eu mudei para espacos, toda a logica é a mesma da função da aula 4 pags. 17 e 18
No* avl_remover(No *raiz, int chave) {
    if (raiz == NULL) return NULL; //se o no nao existe nao remove nada

    // 1. remocao normal da ABB
    if (chave < raiz->chave)
        raiz->esq = avl_remover(raiz->esq, chave); //se chave menor descer para a esquerda
    else if (chave > raiz->chave)
        raiz->dir = avl_remover(raiz->dir, chave); //se chave maior descer para a direita
    else {
        // caso zero ou um filho  
        if (raiz->esq == NULL || raiz->dir == NULL) {
            No *filho = raiz->esq ? raiz->esq : raiz->dir;
            free(raiz);
            return filho; //NULL quando o nó é folha
        }
        // caso dois filhos troca a chave pela do sucessor e apaga o sucessor
        No *suc = avl_minimo(raiz->dir);
        raiz->chave = suc->chave;
        raiz->dir   = avl_remover(raiz->dir, suc->chave);
    }

    // 2. manutencao da altura
    avl_atualizarAltura(raiz);

    // 3. rebalanceamento (LL, LR, RR, RL)
    int fb = avl_fatorBalanceamento(raiz);

    if (fb > 1 && avl_fatorBalanceamento(raiz->esq) >= 0)     /* LL */
        return avl_rotacaoDireita(raiz);
    if (fb > 1 && avl_fatorBalanceamento(raiz->esq) < 0) {    /* LR */
        raiz->esq = avl_rotacaoEsquerda(raiz->esq);
        return avl_rotacaoDireita(raiz);
    }

    if (fb < -1 && avl_fatorBalanceamento(raiz->dir) <= 0)    /* RR */
        return avl_rotacaoEsquerda(raiz);
    if (fb < -1 && avl_fatorBalanceamento(raiz->dir) > 0) {   /* RL */
        raiz->dir = avl_rotacaoDireita(raiz->dir);
        return avl_rotacaoEsquerda(raiz);
    }

    return raiz;
}

//funcoes ajudantes extras necessarias para funcionar algumas coisas ou usar depois

int avl_alturaReal(No *n) {
    if (n == NULL) return -1;
    return 1 + avl_maior(avl_alturaReal(n->esq),
                     avl_alturaReal(n->dir));
}

int avl_ehAVL(No *n) {
    if (n == NULL) return 1;

    /* 1. o campo bate com a altura de verdade? */
    if (n->altura != avl_alturaReal(n)) return 0;

    /* 2. o no obedece a regra da AVL? */
    if (abs(avl_fatorBalanceamento(n)) > 1) return 0;

    return avl_ehAVL(n->esq) && avl_ehAVL(n->dir);
}

void avl_emOrdem(No *raiz) {
    if (raiz == NULL) return;
    avl_emOrdem(raiz->esq);
    printf("%d ", raiz->chave);
    avl_emOrdem(raiz->dir);
}

void avl_liberarArvore(No *raiz) {
    if (raiz == NULL) return;
    avl_liberarArvore(raiz->esq);
    avl_liberarArvore(raiz->dir);
    free(raiz);
}