#include "fila.h"
#include <stdlib.h>
#include <stdio.h>

//privada
static NoFila* fila_criar_no(Carro* carro) {
    NoFila *novo = (NoFila*)malloc(sizeof(NoFila));
    if (novo == NULL) return NULL;
    novo->carro = carro;
    novo->prox = NULL;
    return novo;
}

Fila* fila_criar() {
    Fila* fila = (Fila*)(malloc(sizeof(Fila)));

    if (fila == NULL) return NULL;

    fila->frente = NULL;
    fila->tras = NULL;
    fila->tamanho = 0;
    
    return fila;
}

int fila_inserir(Fila* fila, Carro* carro) {
    if (fila == NULL || carro == NULL) return 0;

    NoFila* no = fila_criar_no(carro);
    if (no == NULL) return 0;

    if(fila->frente == NULL)  //fila vazia
    {
        fila->frente = no;
        fila->tras = no;
    } 
    else 
    {
        NoFila* ultimo = fila->tras;
        ultimo->prox = no;
        fila->tras = no;
    }

    fila->tamanho += 1;
    return 1;
}

Carro* fila_remover(Fila* fila) {
    if (fila == NULL || fila->tamanho == 0 || fila->frente == NULL) return NULL; //Redundante mas correto
    
    NoFila* no = fila->frente;
    Carro* c = no->carro;

    fila->frente = no->prox;

    free(no);
    fila->tamanho -= 1;

    if (fila->frente == NULL) fila->tras = NULL;
    return c;
}

Carro* fila_peek(Fila* fila) {
    if (fila == NULL || fila->frente == NULL) return NULL;
    NoFila* no = fila->frente;
    return no->carro;
}

void fila_destruir(Fila* fila) {
    if (fila == NULL) return; 
    NoFila* atual = fila->frente;
    while (atual != NULL) {
        NoFila* prox = atual->prox;
        free(atual);
        atual = prox;
    }
    free(fila);
}

void fila_imprime(Fila* fila) {
    if(!fila) return;
    NoFila* atual = fila->frente;
    printf("fila: ");
    if(fila->frente == NULL) {
        printf("vazia");
    } 
    while (atual != NULL)
    {
        carro_imprime(atual->carro);
        atual = atual->prox;
    }
    printf("\n");
}