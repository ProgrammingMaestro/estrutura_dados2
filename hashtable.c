#include <stddef.h>
#include "hashtable.h"

Carro* buscar(Carro *t[], int k) {
    return t[k];
}

void inserir(Carro *t[], Carro *a) {
    t[a->matricula] = a;
}

void remover(Carro *t[], int k) {
    t[k] = NULL;
}

double probColisao(int n, int m) {
    double semColisao = 1.0;
    for (int i = 0; i < n; i++)
        semColisao *= (double)(m - i) / m;
    return 1.0 - semColisao;
}

int hDiv(int k, int m) {
    return ((k % m) + m) % m;
}

unsigned int hMult(uint32_t k, unsigned int p) {
    return (uint32_t)(k * 2654435769u) >> (32 - p);
}

unsigned int hTexto(const char *s, unsigned int m) {
    unsigned int h = 0;
    while (*s)
        h = (h * 31 + (unsigned char)*s++) % m;
    return h;
}