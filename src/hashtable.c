#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "hashtable.h"

/*
A alteracao de adicionar uma estrutura HashTable(TabelaHash) com vetor de tabelas hash
foi uma ideia que surgiu atraves de conversas com o DeepSeek V4.
Que sugeriu utilizar encadeamento separado (separate chaining)
https://stackoverflow.com/questions/70222620/hashtable-separate-chaining-in-c
https://stackoverflow.com/questions/50787309/im-not-understanding-why-my-hashtable-is-not-working-properly-c

*/

TabelaHash* ht_criar(int m) {
    if (m <= 0) return NULL;
    TabelaHash *tabela = (TabelaHash*)malloc(sizeof(TabelaHash));
    if (tabela == NULL) return NULL;
    tabela->vetor = (Carro**) calloc( (size_t)(m) , sizeof(Carro*) ); //Inicializa o vetor dentro da tabela com a quantidade m de ponteiors para carros (Nos) todos NULL
    if (tabela->vetor == NULL) {
        free(tabela);
        return NULL;
    }
    tabela->m = m;
    tabela->n = 0;
    return tabela;
}

void ht_destruir(TabelaHash *tabela) {
    if (tabela == NULL) return;
    for (int i = 0; i < tabela->m ; i++) { //para cada i menor que o tamanho da tabela de zero ao tamanho da tabela
        Carro* c = tabela->vetor[i]; //chama o inesimo No(Carro) do vetor da tabela. 
        while ( c != NULL) {
            Carro *prox = c->prox; //identifica o proximo carro (No) da tabela   
            free(c); //libera o atual
            c = prox; //chama o proximo como o atual
        }
    }
    //libera a piscina dentro da tabela depois libera a tabela em si e acaba.
    free(tabela->vetor);
    free(tabela);
}

Carro* ht_buscar(TabelaHash *tabela, int k) {
    if(tabela == NULL) return NULL;
    Carro *c = tabela->vetor[ht_hDiv(k, tabela->m)];
    while (c != NULL && c->id != k)
        c = c->prox;
    return c;
}

/*
        Vou explicar-me aqui já que eu demorei para entender esse código,
    Tem um vetor/lista que contem Nos e esses nós apontam para o proximo nó
    Na tabela esses Nos são inseridos na posição do calculo do hash deles
    se dois ids (diferentes) tem o mesmo hash a tabela na função inserir
    vai ver que aquela posição está ocupada e vai percorrendo a lista encadeada
    dos Nos até chegar no ultimo No (prox == NULL) então no lugar que está vazio
    coloca um novo No Carro. é meio Gambiarra, se eu tivesse mais tempo eu faria com
    um No generico para a nossa estrutura e guardaria a estrutura Carro dentro do
    No generico, seria melhor, provavelmente.
*/
Carro* ht_inserir(TabelaHash *tabela, int id, int tamanho_cm) {
    int indice;
    if(tabela == NULL) return NULL;
    if( ht_buscar(tabela, id) != NULL ) return NULL; //nao permite id que ja existe

    Carro* novo = (Carro*)(malloc(sizeof(Carro))); //Esse daqui eh um No que foi criado para inserir no vetor da tabela ou no fim da lista encadeada dos Nos com o mesmo indice
    if (novo == NULL) { //https://stackoverflow.com/questions/79005467/how-do-i-safely-handle-memory-allocation-errors-in-c
        fprintf(stderr, "ht_inserir: falha ao alocar Carro\n");
        exit(1);
    }
    indice = ht_hDiv(id, tabela->m); //calcula o indice usando o metodo da divisao, transformando o id do carro em posicao na tabela 
    novo->id = id;
    novo->tamanho_cm = tamanho_cm;
    novo->inicio_cm = 0; 
    novo->estacionado = false;//comeca nao estacionado
    indice = ht_hDiv(id, tabela->m);
    novo->prox = tabela->vetor[indice]; //insere no comeco da lista >[]< -> [] -> ... 
    tabela->vetor[indice] = novo;
    tabela->n++;
    return novo;
}

void ht_remover(TabelaHash *tabela, int k) {
    if (tabela == NULL) return;

    int i = ht_hDiv(k, tabela->m); //calcula o qual o indice da chave na tabela
    Carro **pp = &tabela->vetor[i]; //se chama pp por ser um ponteiro para ponteiro esta apontando para um lugar que tem um ponteiro para um No (pp = endereco) (*pp = conteudo do endereço -> Carro *)
    while (*pp != NULL) { //Carro* != NULL
        if ((*pp)->id == k) { //checa se o id do Carro eh igual a chave
            Carro *c = *pp; //transforma *pp que é o conteudo de do ponteiro de ponteiro que eh um ponteiro Carro, chamamos ele de c
            *pp = c->prox; //agora pegamos o proximo Carro* e colocamos no conteudo de onde esta pp. IMPORTANTE para não causar um vazamento de memoria com Nos perdidos 
            free(c); //liberamos o Carro* que estava na tabela
            tabela->n--; //diminui a qtd de items dentro da tabela
            return;
        } //se o id for diferente da chave
        pp = &(*pp)->prox; // pp vai pular para o proximo
    }
}

double ht_probColisao(TabelaHash *tabela) {
    if (tabela == NULL || tabela->m == 0) return 0.0;
    int m = tabela->m;
    int n = tabela->n;
    double semColisao = 1.0;
    for (int i = 0; i < n; i++)
        semColisao *= (double)(m - i) / m;
    return 1.0 - semColisao;
}

int ht_hDiv(int k, int m) {
    if (m <= 0) return;
    return ((k % m) + m) % m;
}

double ht_fatorCarga(TabelaHash *tabela) {
    if (tabela == NULL || tabela->m == 0) return 0.0;
    return (double)tabela->n / (double)tabela->m;
}


void ht_imprimir(TabelaHash *tabela) {
    int tamanho_metros_inteiro, tamanho_metros_decimal, inicio_metros_inteiro, inicio_metros_decimal;
    if (tabela == NULL) {
        printf("(tabela NULL)\n");
        return;
    }
    for (int i = 0; i < tabela->m ; i++) {
        printf("[%d] ->", i);
        Carro *atual = tabela->vetor[i];
        while (atual != NULL) 
        {
            tamanho_metros_inteiro = atual->tamanho_cm / 100;
            tamanho_metros_decimal = atual->tamanho_cm % 100;
            inicio_metros_inteiro = atual->inicio_cm / 100;
            inicio_metros_decimal = atual->inicio_cm % 100;
            if(atual->estacionado == true) 
            {
                printf("{id>%d, tamanho>%d.%02d m, inicio>%d.%02d m, Estacionado}", atual->id, tamanho_metros_inteiro, tamanho_metros_decimal, inicio_metros_inteiro, inicio_metros_decimal);
            }
            else 
            {
                printf("{id>%d, tamanho>%d.%02d m, Não Estacionado}", atual->id, tamanho_metros_inteiro, tamanho_metros_decimal);
            }
            atual = atual->prox;
        }
        printf("NULL\n");
    }
    printf("Fator de carga = %d/%d = %.2f\n", tabela->n, tabela->m, ht_fatorCarga(tabela));
}
