#include "experimentos.h"
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>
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
        saida << "data_hora,instancia,algoritmo,alfas,iteracoes,bloco,semente,tempo,"
                 "melhor_valor,media,melhor_alfa\n";
    }

    const std::time_t agora = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::ostringstream dataHora;
    dataHora << std::put_time(std::localtime(&agora), "%Y-%m-%d %H:%M:%S");

    // --- correção: troca vírgula por ponto e vírgula nos alfas ---
    std::string alfas = dados.alfas;
    for (char& c : alfas) {
        if (c == ',') c = ';';
    }
    // -------------------------------------------------------------

    saida << dataHora.str() << ',' << dados.instancia << ',' << dados.algoritmo << ',' << alfas << ',' 
          << dados.iteracoes << ',' << dados.bloco << ',' << dados.semente << ','
          << std::setprecision(6) << dados.tempo << ',' << dados.melhorValor << ','
          << dados.media << ',' << dados.melhorAlfa << '\n';
}