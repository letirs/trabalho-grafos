#ifndef SOLUCAO_H
#define SOLUCAO_H
#include "grafo.h"
#include <vector>

struct Solucao {
    std::vector<Aresta> arestas;
    int valor = -1;
};

struct Resultado {
    Solucao melhor;
    double media = -1;
    double melhorAlfa = -1;
};
#endif
