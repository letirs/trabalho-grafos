#ifndef GULOSO_H
#define GULOSO_H
#include "grafo.h"
#include "solucao.h"
#include <random>

int calcularObjetivo(const Grafo& grafo, const Solucao& solucao);

Solucao construir(const Grafo& grafo, double alfa, std::mt19937& rng);

#endif