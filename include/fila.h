#ifndef FILA_H
#define FILA_H

#include "carro.h"

/**
 * @brief No para lista simplesmente encadeada
 * 
 */
typedef struct NoFila {
    Carro* carro;
    struct NoFila* prox;
} NoFila;

/**
 * @brief estrutura queue FIFO(First-In First-Out)
 * 
 */
typedef struct Fila {
    NoFila* frente;
    NoFila* tras;
    int tamanho;
} Fila;


Fila* fila_criar();
/**
 * @brief Insere ponteiro carro como ultimo no da fila
 * 
 * @param fila 
 * @param carro 
 * @return int 
 */
int fila_inserir(Fila* fila, Carro* carro);
/**
 * @brief Remove da fila e retorna o elemento removido
 * 
 * @param fila 
 * @return Carro* 
 */
Carro* fila_remover(Fila* fila);
Carro* fila_peek(Fila* fila);
void fila_destruir(Fila* fila);
void fila_imprime(Fila* fila);

#endif // FILA_H