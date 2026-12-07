#ifndef ESTACIONAMENTO_H
#define ESTACIONAMENTO_H

#include "hashtable.h"
#include "avl.h"
#include "fila.h"

#define LARGURA_VIA_TERMINAL 60
/*
- Tamanho da via M.
- Fila de veículos.
- Tabela hash.
- Raiz da árvore AVL.
- Quantidade de veículos presentes.
*/

typedef struct Estacionamento {
    int tamanho_via_cm;
    Fila* fila_espera;
    TabelaHash* hashtable;
    No* raiz_avl;
} Estacionamento;

Estacionamento estacionamento_iniciar(int m, Fila* fila_espera, TabelaHash* hashtable);
int estacionamento_estacionar(Estacionamento* estacionamento, int id, int tamanho_cm);
int estacionamento_removerVeiculo(Estacionamento* estacionamento, int id);
void estacionamento_mostrarVia(Estacionamento* estacionamento);
void estacionamento_destruir(Estacionamento* estacionamento);

#endif /* ESTACIONAMENTO_H */