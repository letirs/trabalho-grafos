#include "leitor.h"
#include <fstream>
#include <stdexcept>

Grafo lerInstancia(const std::string& caminho) {
    std::ifstream arquivo(caminho);
    if (!arquivo.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo: " + caminho);
    }
    int n, m, ignorado;
    if (!(arquivo >> n >> m >> ignorado) || n <= 0 || m < 0) {
        throw std::runtime_error("Cabecalho da instancia invalido.");
    }
    Grafo grafo(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        if (!(arquivo >> u >> v >> ignorado)) {
            throw std::runtime_error("Erro na leitura das arestas.");
        }
        grafo.adicionarAresta(u, v);
    }
    std::string restante;
    if (arquivo >> restante) {
        throw std::runtime_error("Dados excedentes no arquivo.");
    }
    if (!grafo.conexo()) {
        throw std::runtime_error("O grafo da instancia nao e conexo.");
    }
    return grafo;
}