#include <stddef.h>
#include "hashtable.h"

Carro* ht_buscar(Carro *t[], int k) {
    return t[k];
}

void ht_inserir(Carro *t[], Carro *a) {
    t[a->matricula] = a;
}

void ht_remover(Carro *t[], int k) {
    t[k] = NULL;
}

double ht_probColisao(int n, int m) {
    double semColisao = 1.0;
    for (int i = 0; i < n; i++)
        semColisao *= (double)(m - i) / m;
    return 1.0 - semColisao;
}

int ht_hDiv(int k, int m) {
    return ((k % m) + m) % m;
}

unsigned int ht_hMult(uint32_t k, unsigned int p) {
    return (uint32_t)(k * 2654435769u) >> (32 - p);
}

unsigned int ht_hTexto(const char *s, unsigned int m) {
    unsigned int h = 0;
    while (*s)
        h = (h * 31 + (unsigned char)*s++) % m;
    return h;
}