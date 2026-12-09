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
#include <limits.h>

#include "avl.h"

No* avl_criarNo(Carro* carro) {
    if (carro == NULL) return NULL;
    
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) return NULL;
    
    novo->carro = carro;
    novo->esq = NULL;
    novo->dir = NULL;
    novo->altura = 0;
    return novo;
}

int avl_altura(No *raiz) {
    if (raiz == NULL) return -1;
    return raiz->altura;
}

int avl_maior(int a, int b) {
    return (a > b) ? a : b;
}

void avl_atualizarAltura(No *raiz) {
    if (raiz == NULL) return;
    raiz->altura = 1 + avl_maior(avl_altura(raiz->esq), avl_altura(raiz->dir));
}

int avl_fatorBalanceamento(No *raiz) {
    if (raiz == NULL) return 0;
    return avl_altura(raiz->esq) - avl_altura(raiz->dir);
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
    if (y == NULL || y->esq == NULL) return y;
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
    if (x == NULL || x->dir == NULL) return x;
    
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
No* avl_inserir(No *raiz, Carro* carro) {
    if (carro == NULL) return raiz;
    if (raiz == NULL) return avl_criarNo(carro); //caso base, raiz vazia = criar arvore
    
    if (raiz->carro == NULL) return raiz;
    int chave = carro->inicio_cm;
    int chave_atual = raiz->carro->inicio_cm;

    if (chave < chave_atual)
        raiz->esq = avl_inserir(raiz->esq, carro); //No preenchido e chave menor que a atual entao chama a funcao denovo na esquerda
    else if (chave > chave_atual)
        raiz->dir = avl_inserir(raiz->dir, carro); //No preenchido e chave maior então entra pra direita
    else
        return raiz; //caso a chave for igual apenas retorna o no atual sem fazer nada.

    //inseriu agora tem que mudar a altura do nos por causa da recursao ele vai chamando a funcao (e todo o codigo abaixo) de volta ate a raiz
    avl_atualizarAltura(raiz);

    // Rebalancear, essa parte estava nos pdfs eu peguei esse código de lá.
    int fb = avl_fatorBalanceamento(raiz);
    if (fb > 1 && chave < raiz->esq->carro->inicio_cm)         /* LL */
        return avl_rotacaoDireita(raiz);
    if (fb > 1 && chave > raiz->esq->carro->inicio_cm) {       /* LR */
        raiz->esq = avl_rotacaoEsquerda(raiz->esq);
        return avl_rotacaoDireita(raiz);
    }
    if (fb < -1 && chave > raiz->dir->carro->inicio_cm)        /* RR */
        return avl_rotacaoEsquerda(raiz);
    if (fb < -1 && chave < raiz->dir->carro->inicio_cm) {      /* RL */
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
No* avl_minimo(No *raiz) {
    if (raiz == NULL) return NULL;
    while (raiz->esq != NULL)
        raiz = raiz->esq;
    return raiz;
}

//so mexi um pouco nos comentarios e identacao tava usando tabs eu mudei para espacos, toda a logica é a mesma da função da aula 4 pags. 17 e 18
No* avl_remover(No *raiz, int inicio_cm) {
    if (raiz == NULL) return NULL; //se o no nao existe nao remove nada
    if (raiz->carro == NULL) return raiz;
    
    // 1. remocao normal da ABB
    int chave_atual = raiz->carro->inicio_cm;
    if (inicio_cm < chave_atual)
        raiz->esq = avl_remover(raiz->esq, inicio_cm); //se chave menor descer para a esquerda
    else if (inicio_cm > chave_atual)
        raiz->dir = avl_remover(raiz->dir, inicio_cm); //se chave maior descer para a direita
    else {
        // caso zero ou um filho  
        if (raiz->esq == NULL || raiz->dir == NULL) {
            No *filho = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            free(raiz);
            return filho; //NULL quando o nó é folha
        }
        // caso dois filhos troca a chave pela do sucessor e apaga o sucessor
        No *sucessor= avl_minimo(raiz->dir);
        raiz->carro = sucessor->carro;
        raiz->dir   = avl_remover(raiz->dir, sucessor->carro->inicio_cm);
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
No* avl_buscarInicio(No* raiz, int inicio_cm) {
    if (raiz == NULL || raiz->carro == NULL) return NULL;
    
    int chave_atual = raiz->carro->inicio_cm;
    if (inicio_cm == chave_atual) return raiz;
    if (inicio_cm < chave_atual) {
        return avl_buscarInicio(raiz->esq, inicio_cm);
    } else {
        return avl_buscarInicio(raiz->dir, inicio_cm);
    }
}

int avl_alturaReal(No *raiz) {
    if (raiz == NULL) return -1;
    return 1 + avl_maior(avl_alturaReal(raiz->esq),
               avl_alturaReal(raiz->dir));
}

//funcao auxiliar recursiva que valida a AVL inteira considerando ordenacao, altura e balanceamento
//minimo e maximo sao os limites da subarvore atual, comeca com LLONG_MIN e LLONG_MAX
int avl_validar(No *raiz, long long minimo, long long maximo) { //Isso aqui funcionaria com int64_t também
    if (raiz == NULL) return 1; //vazia, valida
    if (raiz->carro == NULL) return 0; //sem carro = AVL invalida

    long long chave = raiz->carro->inicio_cm; //pega como long long porque uma chave com valor INT_MAX ou INT_MIN

    // 1- chave esta nos limites 
    if (chave <= minimo || chave >= maximo) return 0;

    // 2- altura tem que ser igual a altura real
    if (raiz->altura != avl_alturaReal(raiz)) return 0;

    // 3- fb entre -1 e 1 (-1 se transforma em 1 com a funcao absoluta)
    if ( (abs(avl_fatorBalanceamento(raiz))) > 1) return 0;

    // 4- vai descendo recursivamente ate tocar todos os filhos
    return avl_validar(raiz->esq, minimo, chave) &&
           avl_validar(raiz->dir, chave, maximo);
}

//wrapper da validacao com os limites "infinitos" para a raiz
int avl_ehAVL(No *raiz) {
    return avl_validar(raiz, LLONG_MIN, LLONG_MAX);
}

void avl_emOrdem(No *raiz) {
    if (raiz == NULL || raiz->carro == NULL) return;
    avl_emOrdem(raiz->esq);
    printf("%d ", raiz->carro->inicio_cm);
    avl_emOrdem(raiz->dir);
}

void avl_liberarArvore(No *raiz) {
    if (raiz == NULL) return;
    avl_liberarArvore(raiz->esq);
    avl_liberarArvore(raiz->dir);
    free(raiz);
}