#ifndef ESTACIONAMENTO_H
#define ESTACIONAMENTO_H

#include "hashtable.h"

/*
- Tamanho da via M.
- Fila de veículos.
- Tabela hash.
- Raiz da árvore AVL.
- Quantidade de veículos presentes.
*/

typedef struct Estacionamento {
    int tamanho_via_cm;
    //Fila fila_veiculos;
    TabelaHash h;
    No* raiz_avl;
} Estacionamento;

Estacionamento iniciar(int m, ) 
void estacionar(int id, int tamanho);

#endif /* ESTACIONAMENTO_H */