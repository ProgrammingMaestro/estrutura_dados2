#include "fila.h"
#include <stdlib.h>

NoFila* fila_criar_no(Carro* carro) {
    No *novo = (NoFila*)malloc(sizeof(NoFila));
    if (novo == NULL) {
        printf("Erro ao alocar memoria.\n");
        exit(1);
    }
    novo->carro = carro;
    novo->prox = NULL;
    return novo;
}


int fila_inserir(Fila* fila, Carro* carro) {
    if (fila == NULL) return 0;

    NoFila* no = criar_no(carro);
    if (no == NULL) return 0;

    if(fila->frente == NULL)  //fila vazia
    {
        fila->frente = no;
        fila->tras = NULL;
    } 
    else 
    {
        no->proximo = lista->frente;
        lista->frente = no;

    }

    fila->tamanho += 1;
    return 1;
}

Carro* fila_remover(Fila* fila) {
    if (fila == NULL) return 0;
    Carro* c = fila->items[fila->frente];
    NoFila* frente = fila->frente;
    fila->frente = frente->prox;
    fila->tamanho -= 1;
    return c;
}

Carro* fila_peek(Fila*) {
    if (!fila == NULL) return NULL;
    return &fila->items[fila->frente];
}

void fila_destruir(Fila* fila) {
    if (fila == NULL) return; 
    NoFila* no = fila->frente;
    while (no->prox != NULL) {
        NoFila* prox = no->prox;
        free(no);
        no = prox;
    }
    free(fila);
}

void fila_imprime(Fila* fila) {
    if(!fila) return;
    NoFila* atual = fila->frente;
    Carro* c = atual->carro;
    while (atual != NULL)
    {
        carro_imprime(c);
        atual = atual->prox;
        c = atual->carro;
    }
}