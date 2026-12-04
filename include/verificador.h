#ifndef VERIFICADOR_H
#define VERIFICADOR_H
#include "grafo.h"
#include "solucao.h"
#include <string>
#include <vector>
#include <ostream>

struct ResultadoVerificacao {
    bool viavel = false;            
    bool valorCorreto = false;      
    int valorRecalculado = -1;
    std::vector<std::string> erros; 
    bool aprovada() const { return viavel && valorCorreto; }
};

int recalcularObjetivo(int n, const std::vector<Aresta>& arestas);

ResultadoVerificacao verificar(const Grafo& grafo, const Solucao& solucao);

void imprimirRelatorio(std::ostream& saida, const ResultadoVerificacao& r);

void imprimirCsAcademy(std::ostream& saida, int n, const std::vector<Aresta>& arestas);

bool verificar(const Grafo& grafo, const Solucao& solucao, std::string& mensagem);

void imprimirSolucao(const Grafo& grafo, const Solucao& solucao, std::ostream& saida);

#endif