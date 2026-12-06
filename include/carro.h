#ifndef CARRO_H
#define CARRO_H

#include <stdbool.h>
#include <stdio.h>
/**
 * @brief struct para armazenar dados de Carro.
 Na tabela hash ele serve como um No, por isso necessita o ponteiro para o proximo Carro (proximo No)
 Na fila serve apenas como dado.
 Na AVL serve apenas como dado, também.
 */
typedef struct Carro {
    int id;
    int tamanho_cm;
    int inicio_cm;
    struct Carro *prox;
    bool estacionado;
} Carro;

inline static void carro_imprime(Carro* carro) {
    if (carro != NULL)
    printf("{id:%d, tamanho_cm:%d, inicio_cm:%d, estacionado:%s}", 
        carro->id, carro->tamanho_cm, carro->inicio_cm < 0 ? (-1) : carro->inicio_cm, carro->estacionado ? "true" : "false");
}

#endif /* CARRO_H */