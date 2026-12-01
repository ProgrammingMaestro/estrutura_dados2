#include <stdio.h>
#include "hashtable.h"

int main() {
    Carro *t[100] = {NULL}; /* t[k]: carro posicao k */

    printf("");
    Carro *encontrado = buscar(t, 15);
    if (encontrado != NULL) {
        printf("Encontrado na pos 15: %s\n", encontrado->nome);
    }

    remover(t, 15);
    printf("Pos 15 apos remocao: %s\n", buscar(t, 15) == NULL ? "NULL" : "Ocupado");

    printf("hDiv(-7, 11) = %d\n", hDiv(-7, 11));
    printf("hMult(123456, 14) = %u\n", hMult(123456u, 14u));
    printf("hTexto(\"roma\", 11) = %u\n", hTexto("roma", 11));

    do {
        int opcao = 0;
        switch (opcao) {
        case 0:
            break;
        case 1:
            break;
        default:
            break;
        }
        break;
    } while (1);
    return 0;
}
