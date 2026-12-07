#include "experimentos.h"
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>          // <- acrescente este include

namespace {
const char* const arquivoCsv = "resultados.csv";
}

void registrarExecucao(const DadosExecucao& dados) {
    const bool novo = !std::ifstream(arquivoCsv).good();

    std::ofstream saida(arquivoCsv, std::ios::app);
    if (!saida) {
        throw std::runtime_error(std::string("Nao foi possivel abrir ") + arquivoCsv);
    }
    if (novo) {
        saida << "instancia,algoritmo,alfas,iteracoes,bloco,semente,tempo,"
                 "melhor_valor,media,melhor_alfa\n";
    }

    // --- correção: troca vírgula por ponto e vírgula nos alfas ---
    std::string alfas = dados.alfas;
    for (char& c : alfas) {
        if (c == ',') c = ';';
    }
    // -------------------------------------------------------------

    saida << dados.instancia << ',' << dados.algoritmo << ',' << alfas << ','   // <- era dados.alfas
          << dados.iteracoes << ',' << dados.bloco << ',' << dados.semente << ','
          << std::setprecision(6) << dados.tempo << ',' << dados.melhorValor << ','
          << dados.media << ',' << dados.melhorAlfa << '\n';
}