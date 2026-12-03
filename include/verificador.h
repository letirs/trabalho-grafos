#ifndef VERIFICADOR_H
#define VERIFICADOR_H
#include "grafo.h"
#include "solucao.h"
#include <string>
#include <ostream>

bool verificar(const Grafo& grafo, const Solucao& solucao, std::string& mensagem);

void imprimirSolucao(const Grafo& grafo, const Solucao& solucao, std::ostream& saida);

#endif