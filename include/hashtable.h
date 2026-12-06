#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdint.h>
#include "carro.h" //Vai servir como Nó pro vetor de TabelaHash

/**
 * @brief Estrutura da tabela hash
 * @param **vetor vetor de m posicoes 
 */
typedef struct TabelaHash {
    Carro **vetor; //utilizado para fazer encadeamento separado (separate chaining)
    int m; //tamanho/capacidade da tabela
    int n; //número de elementos/chaves
} TabelaHash;


/**
 * @brief cria uma tabela hash vazia de m posicoes
 *
 * @param m tamanho da tabela (primo)
 * @return TabelaHash* tabela criada OU NULL se faltar memoria
 */
TabelaHash* ht_criar(int m);

/**
 * @brief libera todos registros de uma TabelaHash
 */
void ht_destruir(TabelaHash *tabela);

 /**
  * @brief calcula o fator de carga n/m da tabela
  * 
  * @param tabela 
  * @return double 
  */
double ht_fatorCarga(TabelaHash *tabela);

/**
 * @brief busca o ponteiro carro pela chave k na tabela t
 * 
 * @param tabela TabelaHash
 * @param k chave
 * @return Carro* id OU NULL
 */
Carro* ht_buscar(TabelaHash *tabela, int k);

/**
 * @brief Cria um Carro e insere ele na tabela
 * 
 * @param id 
 * @param tam 
 * @return Carro* 
 */
Carro* ht_inserir(TabelaHash *tabela, int id, int tamanho);

/**
 * @brief remove a chave k na tabela t
 * 
 * @param t array com ponteiros para Carro
 * @param k chave para remover
 */
void ht_remover(TabelaHash *tabela, int k);

/**
 * @brief probabilidade de colisao 
 * 
 * @param n qtd chaves
 * @param m tamanho tabela
 * @return double resultado em decimal
 */
double ht_probColisao(TabelaHash *tabela);

/**
 * @brief metodo da divisao: h(k) = k mod m
 * 
 * @param m tamanho da tabela
 * @param k chave
 * @return int indice na tabela
 */
int ht_hDiv(int k, int m);

void ht_imprimir(TabelaHash *tabela);

#endif //HASHTABLE_H