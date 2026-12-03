#ifndef RANDOMIZADOS_H
#define RANDOMIZADOS_H
#include "grafo.h"
#include "solucao.h"
#include <random>
#include <vector>

Resultado randomizado(const Grafo& grafo, double alfa, int iteracoes, std::mt19937& rng);

Resultado reativo(const Grafo& grafo, const std::vector<double>& alfas, int iteracoes, int bloco, std::mt19937& rng);

#endif