/**
 * @file main.c
 * @author Juan Carlos (juan.lopes3@estudante.ifms.edu.br)
 * @brief Projeto Final da matéria Estrutura de Dados 2 (2026/2) 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
/*
Comentarios sobre a base de código
Funções da hashtable foram todas retiradas diretamente dos slides das aulas disponiveis no Mooodle
A escolha da arvore é uma AVL balanceada suas funções também retiradas dos slides no Moodle
Por que escolher uma AVL e não uma rubro-negra?
Seu balanceamento rigoroso garante uma altura menor e mais rapidez quando buscar com o menor caminho da raiz até qualquer folha
Isso vem no custo de ter uma inserção e rebalanceamento piores que a Rubro Negra, porem para ESSE CASO, a performance ganha é negligenciavel.
Já a dificuldade de implementação da AVL é bem mais facil que a rubro-negra.
A AVL é mais fácil de fazer e de testar e faz tem o mesmo resultado que a Rubro-Negra
*/

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#include "carro.h"
#include "hashtable.h"
#include "sleep.h"
#include "avl.h"
#include "fila.h"
#include "estacionamento.h"

#define TAMANHO_HASHTABLE_CARROS 101 //Interessante esse numero ser primo ex perto de 100: 97, 89, 83, 101, 103, 107, etc

int pedir_int(const char *mensagem) {
    char buffer[64];
    char *fim;
    long valor;

    while (1) {
        printf("%s", mensagem);

        if (!fgets(buffer, sizeof(buffer), stdin)) return 0;

        errno = 0;
        valor = strtol(buffer, &fim, 10);

        while (isspace((unsigned char)*fim)) fim++; //verifica se é um espaco ate que nao seja

        if (fim == buffer || *fim != '\0' || errno == ERANGE || valor < INT_MIN || valor > INT_MAX) {
            printf("entrada invalida! digite um numero inteiro\n");
            continue;
        }
        return (int)valor;
    }
}

int main(void) { //int argc, char *argv[]
    char buffer[64] = {0};
    int opcao = 0;
    int id = 0;
    int tamanho = 0;
    printf("Selecione o tamanho M da via (em centimetros inteiros):\n");
    fgets(buffer, sizeof(buffer), stdin);
    int M_cm = (int) (atoi(buffer));
    printf("M: %d cm <=> %.2f m\n", M_cm, ((float)M_cm/100));

    Fila* fila = fila_criar();
    TabelaHash* ht = ht_criar(TAMANHO_HASHTABLE_CARROS);

    if (fila == NULL || ht == NULL) {
        fila_destruir(fila);
        ht_destruir(ht);
        return 1;
    }
    Estacionamento estacionamento = estacionamento_iniciar(M_cm, fila, ht);

    bool deve_fechar = 0;
    while (!deve_fechar) {
        printf("------------- MENU -------------\n");
        printf("TAMANHO DA VIA: %d\n", M_cm);
        printf("00: ENCERRAR\n\n");
        printf("01: ESTACIONAR VEICULO\n");
        printf("02: REMOVER VEICULO\n");
        printf("03: BUSCAR VEICULO (NAO IMPLEMENTADA)\n");
        printf("04: LISTAR VEICULO (NAO IMPLEMENTADA)\n");
        printf("05: MOSTRAR ESTACIONAMENTO\n");
        fgets(buffer, sizeof(buffer), stdin);
        opcao = atoi(buffer);

        printf("opcao: %d\n", opcao);
        switch (opcao) {
            case 0: //ENCERRAR
                deve_fechar = true;
                printf("Fechando...");
                break;
            case 1: //ESTACIONAR
                id = pedir_int("digite um id: ");
                tamanho = pedir_int("digite um tamanho: ");
                if (estacionamento_estacionar(&estacionamento, id, tamanho))
                    printf("Veiculo registrado!\n");
                else
                    printf("Nao foi possivel estacionar o veiculo.\n");
                break;
            case 2://SAIR DA VAGA
                id = pedir_int("digite um id: ");
                if (estacionamento_removerVeiculo(&estacionamento, id))
                    printf("Veiculo removido!\n");
                else
                    printf("Veiculo nao encontrado ou nao removido.\n");
                break;
            case 3://BUSCAR VEICULO
                break;
            case 4://LISTAR VEICULO
                break;
            case 5://MOSTRAR ESTACIONAMENTO
                estacionamento_mostrarVia(&estacionamento);
                break;
            default:
                printf("WARN: Opcao invalida/nao existente.\n");
                break;
        }
        if (opcao != 0) {
            printf("Voltando para o Menu em 2 segundos\n");
            sleep_ms(2000);
        }
    }
    estacionamento_destruir(&estacionamento);
    return 0;
}