#include "verificador.h"
#include <stdexcept>

bool verificar(const Grafo& grafo, const Solucao& solucao, std::string& mensagem) {
    mensagem = "Verificador ainda nao implementado.";
    return false;
}

void imprimirSolucao(const Grafo& grafo, const Solucao& solucao, std::ostream& saida) {
    throw std::logic_error("Impressao da solucao ainda nao implementada.");
}