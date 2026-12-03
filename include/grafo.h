#ifndef GRAFO_H
#define GRAFO_H
#include <vector>
#include <utility>

using Aresta = std::pair<int, int>;

class Grafo {
private:
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<Aresta> listaArestas;
    void validarVertice(int v) const;
public:
    explicit Grafo(int numeroVertices);
    int numeroVertices() const;
    int numeroArestas() const;
    void adicionarAresta(int u, int v);
    const std::vector<int>& vizinhos(int v) const;
    const std::vector<Aresta>& arestas() const;
    int grau(int v) const;
    bool existeAresta(int u, int v) const;
    bool conexo() const;
};
#endif