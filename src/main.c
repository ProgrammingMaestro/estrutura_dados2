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



#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#include "carro.h"
#include "hashtable.h"
#include "sleep.h"
//#include "avl.h"
//#include "fila.h"

#define TAMANHO_HASHTABLE_CARROS 101 //Interessante esse numero ser primo ex perto de 100: 97, 89, 83, 101, 103, 107, etc
Carro *t[TAMANHO_HASHTABLE_CARROS] = {NULL};

int main(void) { //int argc, char *argv[]
    char buffer[64] = {0};
    int opcao = 0;
    printf("Selecione o tamanho M da via (em centimetros inteiros):\n");
    fgets(buffer, sizeof(buffer), stdin);
    int M_cm = (int) (atoi(buffer));
    printf("M: %dcm %.2fm\n", M_cm, (float)(M_cm/100));

    bool deve_fechar = 0;
    while (!deve_fechar) {
        printf("------------- MENU -------------\n");
        printf("00: ENCERRAR\n\n");
        printf("01: ESTACIONAR VEICULO\n");
        printf("02: REMOVER VEICULO\n");
        printf("03: BUSCAR VEICULO\n");
        printf("04: LISTAR VEICULO\n");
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
                printf("selecione um id \n");
                fgets(buffer, sizeof(buffer), stdin);
                int id = atoi(buffer);
                printf("id selecionado %d\n", id);
                break;
            case 2://SAIR DA VAGA
                break;
            case 3://BUSCAR VEICULO
                break;
            case 4://LISTAR VEICULO
                break;
            case 5://MOSTRAR ESTACIONAMENTO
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
    return 0;
}