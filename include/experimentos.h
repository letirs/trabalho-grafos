#ifndef EXPERIMENTOS_H
#define EXPERIMENTOS_H
#include <string>
#include <cstdint>

struct DadosExecucao {
    std::string instancia;
    std::string algoritmo;
    std::string alfas;
    int iteracoes = 0;
    int bloco = 0;
    uint32_t semente = 0;
    double tempo = 0;
    int melhorValor = -1;
    double media = -1;
    double melhorAlfa = -1;
};

void registrarExecucao(const DadosExecucao& dados);

#endif