#include "grafo.h"
#include <algorithm>
#include <stdexcept>
#include <queue>

Grafo::Grafo(int numeroVertices) {
    if (numeroVertices <= 0) {
        throw std::invalid_argument("Quantidade de vertices invalida.");
    }
    n = numeroVertices;
    adj.resize(n + 1);
}

void Grafo::validarVertice(int v) const {
    if (v < 1 || v > n) {
        throw std::out_of_range("Vertice invalido.");
    }
}

int Grafo::numeroVertices() const {
    return n;
}

int Grafo::numeroArestas() const {
    return static_cast<int>(listaArestas.size());
}

void Grafo::adicionarAresta(int u, int v) {
    validarVertice(u);
    validarVertice(v);
    if (u == v) {
        throw std::invalid_argument("Lacos nao sao permitidos.");
    }
    if (existeAresta(u, v)) {
        throw std::invalid_argument("Aresta duplicada.");
    }
    adj[u].push_back(v);
    adj[v].push_back(u);
    listaArestas.emplace_back(u, v);
}

const std::vector<int>& Grafo::vizinhos(int v) const {
    validarVertice(v);
    return adj[v];
}

const std::vector<Aresta>& Grafo::arestas() const {
    return listaArestas;
}

int Grafo::grau(int v) const {
    validarVertice(v);
    return static_cast<int>(adj[v].size());
}

bool Grafo::existeAresta(int u, int v) const {
    validarVertice(u);
    validarVertice(v);
    return std::find(adj[u].begin(), adj[u].end(), v) != adj[u].end();
}

bool Grafo::conexo() const {
    std::vector<bool> visitados(n + 1, false);
    std::queue<int> fila;
    fila.push(1);
    visitados[1] = true;
    int quantidadeVisitados = 1;
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int v : adj[u]) {
            if (!visitados[v]) {
                visitados[v] = true;
                fila.push(v);
                quantidadeVisitados++;
            }
        }
    }
    return quantidadeVisitados == n;
}