#include "estacionamento.h"
#include <stdio.h>
#include <stdlib.h>
//tabela hash, indice dos veiculos por ID

//avlTree, indice dos veiculos ESTACIONADOS, ordenado por posicao

//Fila, veiculos esperando para poder estacionar


//Percorre a AVL em ordem, o cursor guarda o a localizacao do cursor do ultimo veiculo visto
//ex: se um carro começa no 100 e tem tamanho 200  entao cursor vai ser 300
static int buscarVaga(No* raiz, int tamanho_cm, long long* cursor, int* inicio) { //funcao estranha. mas funciona.
    if (raiz == NULL) return 0;
    if (buscarVaga(raiz->esq, tamanho_cm, cursor, inicio)) return 1;

    Carro* atual = raiz->carro;
    if (atual == NULL) return 0;

    //checa se tem espaco
    if (((long long)atual->inicio_cm - *cursor) >= tamanho_cm) { //*cursor = conteudo do ponteiro cursor
        *inicio = (int)*cursor;
        return 1;
    }
    // Atualiza o cursor do ultimo veiculo
    *cursor = (long long)atual->inicio_cm + atual->tamanho_cm;

    // Continua pela direita
    return buscarVaga(raiz->dir, tamanho_cm, cursor, inicio);
}

static int procurarVaga(Estacionamento* e, int tamanho_cm, int* inicio) {
    long long cursor = 0;

    if (buscarVaga(e->raiz_avl, tamanho_cm, &cursor, inicio))
        return 1;

    if ((long long)e->tamanho_via_cm - cursor >= tamanho_cm) {
        *inicio = (int)cursor;
        return 1;
    }

    return 0;
}

Estacionamento estacionamento_iniciar(int m, Fila* fila_espera, TabelaHash* hashtable) {
    Estacionamento e = {0};
    if (m <= 0 || fila_espera == NULL || hashtable == NULL) return e;

    e.tamanho_via_cm = m;
    e.fila_espera = fila_espera;
    e.hashtable = hashtable;
    e.raiz_avl = NULL;
    return e;
}

//Cria carro na tabela hash
//Se houver fila de espera coloca o carro no final da fila de espera e RETORNA true(1);
//Procura espaco para estacionar
//Se achou um espaco/vaga
//atualiza os dados de Carro, insere ele na AVL e RETORNA true(1)
//Cano nao ter espaco insere ele na fila RETORNA true(1)
int estacionamento_estacionar(Estacionamento* estacionamento, int id, int tamanho_cm) {
    if (estacionamento == NULL) return 0;
    if(id < 0 || tamanho_cm <= 0 || estacionamento->tamanho_via_cm < tamanho_cm) return 0;
    if (ht_buscar(estacionamento->hashtable, id) != NULL) return 0;

    Carro* carro = ht_inserir(estacionamento->hashtable, id, tamanho_cm); //FINALMENTE ISERIMOS UM CARRO NA HASHTABLE HAHAHAHAHAHAHHH TA ACABANDO
    if (carro == NULL) return 0;

    carro->inicio_cm = -1;
    carro->estacionado = false;

    // Se ja tem carro esperando, vai pro final da fila (FIFO).
    if (estacionamento->fila_espera->frente != NULL) {
        if (!fila_inserir(estacionamento->fila_espera, carro)) { //deu erro ao colocar na fila
            ht_remover(estacionamento->hashtable, id); //ai tem que remover o carro que a gente acabou de colocar na hashtable :(
            return 0;
        }
        return 1; 
    }

    // Agora, se tiver vaga procuramos uma vaga na via
    long long cursor = 0;
    int inicio = -1;

    int encontrou = buscarVaga(estacionamento->raiz_avl, tamanho_cm, &cursor, &inicio);

    // Se nao encontrou vaga (entre os carros) && ve que o espaco depois do ultimo veiculo cabe nosso carro
    if (!encontrou && ((long long)estacionamento->tamanho_via_cm - cursor) >= tamanho_cm) 
    {
        inicio = (int)cursor;
        encontrou = 1;
    }

    //Agora se encontramos
    if (encontrou) {
        carro->inicio_cm = inicio;
        carro->estacionado = true;
        
        //insere na raiz, funciona mesmo se raiz == NULL avl_inserir chama avl_criarNo nesse caso
        estacionamento->raiz_avl = avl_inserir(estacionamento->raiz_avl, carro);

        // Confere se a insercao na AVL funcionou.
        No* no = avl_buscarInicio(estacionamento->raiz_avl, inicio);

        if (no == NULL || no->carro != carro) {
            ht_remover(estacionamento->hashtable, id); //se alguma coisa deu errado os ponteiros estao estranhos entao remove da hashtable
            return 0;
        }
        //achou a vaga e retorna sucesso
        return 1;
    }

    // nao achou vaga coloca o carro na fila esperando, caso der errado remove da hashtable retorna falso(0)
    if (!fila_inserir(estacionamento->fila_espera, carro)) {
        ht_remover(estacionamento->hashtable, id);
        return 0;
    }

    return 1;
}

//remove carro da fila, nao exclui carro da existencia (free())
//mas exclui o NoFila da fila/lista encadeada
//parece a logica de uma fila duplamente encadeada, percorrendo com ponteiro proximo e ponteiro anterior
//no inicio e no fim mexe no fila->frente ou fila->tras
//no meio mexe no anterior->prox
static Carro* removerDaFila(Fila* fila, int id) {
    if (fila == NULL) return NULL;

    NoFila* anterior = NULL;
    NoFila* atual = fila->frente;

    //vai andando ate achar o id ou acabar a fila
    while (atual != NULL) {
        if (atual->carro != NULL && atual->carro->id == id) {
            //entrou aqui entao achou o carro com o id que procuravamos
            Carro* carro = atual->carro; //guarda o carro antes de dar free no no

            // 1- tira o no da lista encadeada
            if (anterior == NULL) 
                fila->frente = atual->prox; //anterior NULL entao ta no comeco
            else 
                anterior->prox = atual->prox; //se nao for (ta no meio da lista ou fim) procedimento eh igual
            // [anterior] -> [atual] -> [atual->prox]
            // [anterior] -> [atual->prox] 

            // 2- se ele era o ultimo tem que atualizar o tras tambem
            // senao o tras ficaria apontando pra memoria que a gente acabou de liberar
            if (fila->tras == atual)
                fila->tras = anterior;

            fila->tamanho--;
            free(atual); //libera so o NoFila
            return carro;//Carro volta pra quem chamou
        } 
        //caso id do atual for diferente do id requisitado pula pro proximo
        anterior = atual;
        atual = atual->prox;
    }

    //andou a fila toda e nao achou, retorna NULL
    //quem chamou tem que tratar isso (no removerVeiculo, por exemplo, vira 0)
    return NULL;
}

//processarFila tenta colocar na vaga o maximo de gente da fila de espera
//a ideia é simples: enquanto tiver alguem na fila e couber, vai entrando
//se um dos passos falhar a gente para, nao adianta tentar o proximo se o da frente nao coube
static void processarFila(Estacionamento* e) {
    //vai tirando da fila um por um enquanto tiver espaco
    while (e->fila_espera->frente != NULL) {
        Carro* carro = e->fila_espera->frente->carro;

        //defensivo, nao deveria ser NULL mas va que alguem mexa na fila por fora
        if (carro == NULL) break;

        int inicio;

        //procurarVaga devolve 0 quando nao achou espaco, entao para tudo
        //nao faz sentido tentar o proximo da fila se o da frente nao coube
        if (!procurarVaga(e, carro->tamanho_cm, &inicio))
            break;

        carro->inicio_cm = inicio;
        carro->estacionado = true;

        //insere na avl igual ja fazemos la no avl.c
        e->raiz_avl = avl_inserir(e->raiz_avl, carro);

        //confere se realmente entrou, meio paranoia mas se der algum problema
        //na insercao a gente desfaz e para pra nao corromper o estado da arvore
        No* no = avl_buscarInicio(e->raiz_avl, inicio);

        if (no == NULL || no->carro != carro) {
            carro->inicio_cm = -1;
            carro->estacionado = false;
            break;
        }

        //tirou o carro da fila, agora vai pro proximo
        fila_remover(e->fila_espera);
    }
}


//remove um veiculo pelo id tanto na via ou na fila
int estacionamento_removerVeiculo(Estacionamento* estacionamento, int id) {
    if (estacionamento == NULL || estacionamento->hashtable == NULL) return 0;

    //acha o carro na hash primeiro pra saber se ele existe mesmo
    Carro* carro = ht_buscar(estacionamento->hashtable, id);
    if (carro == NULL) return 0;

    //guarda se o carro estava estacionado ANTES de remover da hash
    //porque depois do ht_remover o ponteiro carro fica solto e nao da mais pra ler
    bool estava_estacionado = carro->estacionado;

    if (estava_estacionado) {
        //se esta estacionado tem que sair da avl pela chave dele
        int inicio = carro->inicio_cm;

        estacionamento->raiz_avl = avl_remover(estacionamento->raiz_avl, inicio);

        //so para ter certeza verifica se foi removido mesmo 
        if (avl_buscarInicio(estacionamento->raiz_avl, inicio) != NULL) return 0;
    } 
    else 
    {
        //se nao esta no estacionamento ele esta na fila
        if (removerDaFila(estacionamento->fila_espera, id) == NULL)
            return 0;
    }

    // libera a memoria do carro na hashtable
    ht_remover(estacionamento->hashtable, id);

    // liberou uma vaga entao tenta estacionar o proximo da fila
    // nao acessa o ponteiro Carro porque aqui carro ja foi liberado
    if (estava_estacionado)
        processarFila(estacionamento);

    return 1;
}



//Professor, acabou meu tempo, eu não consegui implementar tudo infelizmente
//Como eu queria pelo menos visualizar a via eu copiei o codigo e joguei para a
//IA fazer essas duas funcoes aqui embaixo para poder imprimir no terminal
// Marca os espacos ocupados pelos veiculos no array de chars via[]. 
// "#" significa preenchido "." vazio
static void marcarVeiculos(No* raiz, char via[], int M) {
    if (raiz == NULL) return;

    marcarVeiculos(raiz->esq, via, M);

    Carro* carro = raiz->carro;

    if (carro != NULL && carro->estacionado &&
        carro->inicio_cm >= 0 && carro->tamanho_cm > 0) {

        long long fim_cm = (long long)carro->inicio_cm + carro->tamanho_cm;

        if (fim_cm <= M) {
            int inicio = (int)((long long)carro->inicio_cm * LARGURA_VIA_TERMINAL / M);
            int fim = (int)((fim_cm * LARGURA_VIA_TERMINAL + M - 1) / M);

            if (fim <= inicio) fim = inicio + 1;

            for (int i = inicio; i < fim && i < LARGURA_VIA_TERMINAL; i++)
                via[i] = '#';
        }
    }

    marcarVeiculos(raiz->dir, via, M);
}

// Mostra a ocupacao da via.
void estacionamento_mostrarVia(Estacionamento* estacionamento) {
    if (estacionamento == NULL || estacionamento->tamanho_via_cm <= 0)
        return;

    char via[LARGURA_VIA_TERMINAL + 1];

    for (int i = 0; i < LARGURA_VIA_TERMINAL; i++)
        via[i] = '.';

    via[LARGURA_VIA_TERMINAL] = '\0';

    marcarVeiculos(estacionamento->raiz_avl, via, estacionamento->tamanho_via_cm);
    printf("\n========== ESTACIONAMENTO ==========\n");
    printf("|%s|\n", via);
    printf("Legenda: # Ocupado | . Livre\n");
    printf("Tamanho da via: %d cm\n", estacionamento->tamanho_via_cm);
    printf("\nFila de espera:\n");
    fila_imprime(estacionamento->fila_espera);
    printf("====================================\n");
}

void estacionamento_destruir(Estacionamento* estacionamento) {
    if (estacionamento == NULL) return;

    fila_destruir(estacionamento->fila_espera);
    avl_liberarArvore(estacionamento->raiz_avl);
    ht_destruir(estacionamento->hashtable);

    estacionamento->tamanho_via_cm = 0;
    estacionamento->fila_espera = NULL;
    estacionamento->hashtable = NULL;
    estacionamento->raiz_avl = NULL;
}
