#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdint.h>

/**
 * @brief struct para armazenar dados de Carro
 */
typedef struct Carro {
    int matricula;
    const char *nome;
} Carro;

/**
 * @brief busca o ponteiro carro pela chave k na tabela t
 * 
 * @param t array com ponteiros para Carro
 * @param k chave
 * @return Carro* ponteiro carro OU NULL
 */
Carro* ht_buscar(Carro *t[], int k);

/**
 * @brief Inserir ponteiro Carro a na tabela de ponteiros de Carro t 
 * 
 * @param t array com ponteiros para Carro
 * @param a ponteiro Carro para inserir
 */
void ht_inserir(Carro *t[], Carro *a);

/**
 * @brief remove a chave k na tabela t
 * 
 * @param t array com ponteiros para Carro
 * @param k chave para remover
 */
void ht_remover(Carro *t[], int k);

/**
 * @brief probabilidade de colisao 
 * 
 * @param n qtd chaves
 * @param m tamanho tabela
 * @return double resultado em decimal
 */
double ht_probColisao(int n, int m);

/**
 * @brief metodo da divisao
 * 
 * @param k chave
 * @param m tamanho tabela
 * @return int 
 */
int ht_hDiv(int k, int m);

/**
 * @brief metodo da multiplicacao
 * 
 * @param k Chave de 32 bits sem sinal
 * @param p Expoente da potencia de 2
 * @return unsigned int indice
 */
unsigned int ht_hMult(uint32_t k, unsigned int p);

/**
 * @brief 
 * 
 * @param s string entrada
 * @param m tamanho tabela
 * @return unsigned int incide
 */
unsigned int ht_hTexto(const char *s, unsigned int m);

#endif