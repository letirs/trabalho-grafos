#include "guloso.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

// Candidato a entrar na arvore: uma aresta (u, v) com u ja na arvore e v
// fora dela. Inserir essa aresta faz o grau de u aumentar em uma unidade.
struct Candidato {
    int u;        // extremo que ja pertence a arvore
    int v;        // extremo que sera inserido na arvore
    int aumento;  // aumento imediato da funcao objetivo
    int futuro;   // vizinhos de v que ainda estao fora da arvore
    int grauU;    // grau atual de u dentro da arvore
};

// Criterio guloso:
//   1. menor aumento imediato da funcao objetivo;
//   2. em caso de empate, menor quantidade de vizinhos de v ainda fora da
//      arvore. Assim, damos preferencia a vertices que ficam "sem saida"
//      (grau 1 na arvore), evitando que precisem receber novas arestas e
//      virar ramificacoes mais adiante;
//   3. em caso de empate, maior grau de u: reutilizar uma ramificacao que
//      ja existe nao aumenta a contagem de vertices de ramificacao.
//
// O aumento so ocorre quando u tem grau exatamente 2, pois a aresta o
// transforma em grau 3 (uma nova ramificacao).
bool compararGuloso(const Candidato& a, const Candidato& b) {
    if (a.aumento != b.aumento) {
        return a.aumento < b.aumento;
    }
    if (a.futuro != b.futuro) {
        return a.futuro < b.futuro;
    }
    return a.grauU > b.grauU;
}

// Desempate deterministico usado pelo guloso puro (alfa = 0), para que a
// mesma instancia gere sempre a mesma solucao.
bool compararGulosoDeterministico(const Candidato& a, const Candidato& b) {
    if (compararGuloso(a, b)) {
        return true;
    }
    if (compararGuloso(b, a)) {
        return false;
    }
    if (a.u != b.u) {
        return a.u < b.u;
    }
    return a.v < b.v;
}

const Candidato& melhorCandidato(const std::vector<Candidato>& candidatos) {
    return *std::min_element(candidatos.begin(), candidatos.end(),
                             compararGulosoDeterministico);
}

}  // namespace

// Funcao objetivo do problema: numero de vertices de ramificacao da arvore,
// isto e, vertices cujo grau na arvore e maior que 2.
int calcularObjetivo(const Grafo& grafo, const Solucao& solucao) {
    const int n = grafo.numeroVertices();
    std::vector<int> grau(n + 1, 0);

    for (const Aresta& aresta : solucao.arestas) {
        const int u = aresta.first;
        const int v = aresta.second;
        if (u < 1 || u > n || v < 1 || v > n) {
            throw std::invalid_argument(
                "Solucao contem aresta com vertice fora do intervalo.");
        }
        grau[u]++;
        grau[v]++;
    }

    int total = 0;
    for (int v = 1; v <= n; ++v) {
        if (grau[v] > 2) {
            total++;
        }
    }
    return total;
}

// Construcao gulosa randomizada (GRASP).
//
// A arvore comeca em um vertice fixo e cresce uma aresta por vez. Em cada
// passo, todos os pares (u, v) com u na arvore e v fora dela sao avaliados
// pelo criterio guloso. A Lista Restrita de Candidatos (LRC) e montada por
// postos: ordenados os candidatos, ficam disponiveis os melhores
// ceil(alfa * |candidatos|). Um candidato da LRC e sorteado uniformemente.
//
// alfa = 0  -> LRC com apenas o melhor candidato (guloso puro/deterministico)
// alfa = 1  -> LRC com todos os candidatos (construcao totalmente aleatoria)
Solucao construir(const Grafo& grafo, double alfa, std::mt19937& rng) {
    if (alfa < 0.0 || alfa > 1.0) {
        throw std::invalid_argument("Alfa deve estar entre 0 e 1.");
    }

    const int n = grafo.numeroVertices();
    Solucao solucao;

    std::vector<int> grau(n + 1, 0);
    std::vector<bool> naArvore(n + 1, false);
    naArvore[1] = true;

    for (int adicionadas = 0; adicionadas < n - 1; ++adicionadas) {
        std::vector<Candidato> candidatos;

        for (int u = 1; u <= n; ++u) {
            if (!naArvore[u]) {
                continue;
            }
            for (int v : grafo.vizinhos(u)) {
                if (naArvore[v]) {
                    continue;
                }
                int futuro = 0;
                for (int w : grafo.vizinhos(v)) {
                    if (!naArvore[w]) {
                        futuro++;
                    }
                }
                const int aumento = (grau[u] == 2) ? 1 : 0;
                candidatos.push_back({u, v, aumento, futuro, grau[u]});
            }
        }

        if (candidatos.empty()) {
            // O leitor ja garante grafo conexo, mas mantemos a protecao.
            throw std::runtime_error(
                "Nao foi possivel construir a arvore: grafo desconexo.");
        }

        Candidato escolhido;
        if (alfa == 0.0) {
            escolhido = melhorCandidato(candidatos);
        } else {
            // Embaralhar antes da ordenacao estavel faz com que candidatos
            // empatados no criterio guloso tenham ordem aleatoria na LRC.
            std::shuffle(candidatos.begin(), candidatos.end(), rng);
            std::stable_sort(candidatos.begin(), candidatos.end(),
                             compararGuloso);

            std::size_t tamanhoLrc = static_cast<std::size_t>(
                std::ceil(alfa * static_cast<double>(candidatos.size())));
            if (tamanhoLrc < 1) {
                tamanhoLrc = 1;
            }

            std::uniform_int_distribution<std::size_t> sorteio(0,
                                                               tamanhoLrc - 1);
            escolhido = candidatos[sorteio(rng)];
        }

        solucao.arestas.emplace_back(escolhido.u, escolhido.v);
        grau[escolhido.u]++;
        grau[escolhido.v]++;
        naArvore[escolhido.v] = true;
    }

    solucao.valor = calcularObjetivo(grafo, solucao);
    return solucao;
}
