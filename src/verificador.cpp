#include "verificador.h"
#include <queue>
#include <set>
#include <algorithm>


static int encontrar(std::vector<int>& pai, int v) {
    int raiz = v;
    while (pai[raiz] != raiz) {
        raiz = pai[raiz];
    }
    while (pai[v] != raiz) {      
        int proximo = pai[v];
        pai[v] = raiz;
        v = proximo;
    }
    return raiz;
}

int recalcularObjetivo(int n, const std::vector<Aresta>& arestas) {
    std::vector<int> grau(n + 1, 0);
    for (const Aresta& a : arestas) {
        if (a.first >= 1 && a.first <= n && a.second >= 1 && a.second <= n) {
            grau[a.first]++;
            grau[a.second]++;
        }
    }

    int contador = 0;
    for (int v = 1; v <= n; v++) {
        if (grau[v] > 2) {
            contador++;
        }
    }
    return contador;
}

ResultadoVerificacao verificar(const Grafo& grafo, const Solucao& solucao) {
    ResultadoVerificacao r;
    const int n = grafo.numeroVertices();
    const std::vector<Aresta>& arestas = solucao.arestas;

    if (static_cast<int>(arestas.size()) != n - 1) {
        r.erros.push_back("Numero de arestas e " + std::to_string(arestas.size()) +
                          ", mas deveria ser |V|-1 = " + std::to_string(n - 1) + ".");
    }

    std::vector<Aresta> boas;
    std::set<Aresta> jaVistas;        
    for (const Aresta& a : arestas) {
        int u = a.first;
        int v = a.second;
        std::string nome = "(" + std::to_string(u) + "," + std::to_string(v) + ")";

        if (u < 1 || u > n || v < 1 || v > n) {
            r.erros.push_back("Aresta " + nome + " tem extremo fora do intervalo [1," +
                              std::to_string(n) + "].");
            continue;                 
        }
        if (u == v) {
            r.erros.push_back("Aresta " + nome + " e um laco.");
            continue;
        }
        Aresta normalizada(std::min(u, v), std::max(u, v));
        if (jaVistas.count(normalizada) > 0) {
            r.erros.push_back("Aresta " + nome + " esta repetida.");
            continue;
        }
        jaVistas.insert(normalizada);
        if (!grafo.existeAresta(u, v)) {
            r.erros.push_back("Aresta " + nome + " nao existe em G.");
        }
        boas.push_back(a);
    }

    std::vector<int> pai(n + 1);
    for (int v = 1; v <= n; v++) {
        pai[v] = v;
    }
    for (const Aresta& a : boas) {
        int raizU = encontrar(pai, a.first);
        int raizV = encontrar(pai, a.second);
        if (raizU == raizV) {
            r.erros.push_back("Aresta (" + std::to_string(a.first) + "," +
                              std::to_string(a.second) + ") fecha um ciclo.");
        } else {
            pai[raizU] = raizV;       // junta os dois conjuntos
        }
    }

    std::vector<std::vector<int>> adjArvore(n + 1);
    for (const Aresta& a : boas) {
        adjArvore[a.first].push_back(a.second);
        adjArvore[a.second].push_back(a.first);
    }
    std::vector<bool> visitado(n + 1, false);
    std::queue<int> fila;
    fila.push(1);                     
    visitado[1] = true;
    int alcancados = 1;
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int w : adjArvore[u]) {
            if (!visitado[w]) {
                visitado[w] = true;
                alcancados++;
                fila.push(w);
            }
        }
    }
    if (alcancados < n) {
        int foraDoAlcance = 1;
        while (visitado[foraDoAlcance]) {
            foraDoAlcance++;
        }
        r.erros.push_back("Nao e conexa: a BFS a partir do vertice 1 alcancou " +
                          std::to_string(alcancados) + " de " + std::to_string(n) +
                          " vertices (ex.: vertice " + std::to_string(foraDoAlcance) +
                          " nao foi alcancado).");
    }

    r.viavel = r.erros.empty();

    r.valorRecalculado = recalcularObjetivo(n, arestas);
    r.valorCorreto = (r.valorRecalculado == solucao.valor);
    if (!r.valorCorreto) {
        r.erros.push_back("Valor informado e " + std::to_string(solucao.valor) +
                          ", mas o valor recalculado e " +
                          std::to_string(r.valorRecalculado) + ".");
    }

    return r;
}

// Saídas
void imprimirRelatorio(std::ostream& saida, const ResultadoVerificacao& r) {
    saida << "Verificador: " << (r.aprovada() ? "APROVADA" : "REPROVADA") << "\n";
    saida << "  arvore geradora: " << (r.viavel ? "sim" : "nao") << "\n";
    saida << "  valor recalculado: " << r.valorRecalculado
          << (r.valorCorreto ? " (confere)" : " (NAO confere)") << "\n";
    for (const std::string& erro : r.erros) {
        saida << "  - " << erro << "\n";
    }
}

void imprimirCsAcademy(std::ostream& saida, int n, const std::vector<Aresta>& arestas) {
    for (int v = 1; v <= n; v++) {
        saida << v << "\n";
    }
    for (const Aresta& a : arestas) {
        saida << a.first << " " << a.second << "\n";
    }
}

bool verificar(const Grafo& grafo, const Solucao& solucao, std::string& mensagem) {
    ResultadoVerificacao r = verificar(grafo, solucao);
    mensagem = "";
    for (const std::string& erro : r.erros) {
        mensagem += erro + " ";
    }
    return r.aprovada();
}

void imprimirSolucao(const Grafo& grafo, const Solucao& solucao, std::ostream& saida) {
    imprimirCsAcademy(saida, grafo.numeroVertices(), solucao.arestas);
}
