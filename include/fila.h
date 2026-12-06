#ifndef FILA_H
#define FILA_H

#include "carro.h"

/**
 * @brief 
 * 
 */
typedef struct NoFila {
    Carro* carro;
    struct NoFila* prox;
} NoFila;

/**
 * @brief fila simplesmente encadeada
 * 
 */
typedef struct Fila {
    NoFila* frente;
    NoFila* tras;
    int tamanho;
} Fila;


#endif // FILA_H