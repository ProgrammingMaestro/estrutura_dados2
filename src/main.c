/**
 * @file estaciona.c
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
//#include "hashtable.h"
//#include "avl.h"

#define MAX_INPUT_CHARS 15

int main(void) {
    char input[MAX_INPUT_CHARS + 1] = {0};
    double M = 0.0;
    while (1) {
    }
    return 0;
}