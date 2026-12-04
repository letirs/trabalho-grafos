#include "grafo.h"
#include "leitor.h"
#include "solucao.h"
#include "verificador.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

static int falhas = 0;

static void conferir(bool condicao, const std::string& descricao) {
    std::cout << "  [" << (condicao ? "ok" : "FALHA") << "] " << descricao << "\n";
    if (!condicao) {
        falhas++;
    }
}

static bool temErro(const ResultadoVerificacao& r, const std::string& trecho) {
    for (const std::string& erro : r.erros) {
        if (erro.find(trecho) != std::string::npos) {
            return true;
        }
    }
    return false;
}

static bool conexoSimples(int n, const std::vector<Aresta>& arestas) {
    std::vector<int> rotulo(n + 1);
    for (int v = 1; v <= n; v++) {
        rotulo[v] = v;
    }
    bool mudou = true;
    while (mudou) {
        mudou = false;
        for (const Aresta& a : arestas) {
            int menor = std::min(rotulo[a.first], rotulo[a.second]);
            if (rotulo[a.first] != menor || rotulo[a.second] != menor) {
                rotulo[a.first] = menor;
                rotulo[a.second] = menor;
                mudou = true;
            }
        }
    }
    for (int v = 1; v <= n; v++) {
        if (rotulo[v] != 1) {
            return false;
        }
    }
    return true;
}

struct ForcaBruta {
    const Grafo& grafo;
    std::vector<Aresta> escolhidas;
    int arvores = 0;
    int melhorValor = -1;
    Solucao melhor;

    ForcaBruta(const Grafo& g) : grafo(g) {}

    void enumerar(int inicio) {
        const std::vector<Aresta>& todas = grafo.arestas();
        int faltam = (grafo.numeroVertices() - 1) - static_cast<int>(escolhidas.size());
        if (faltam == 0) {
            Solucao s;
            s.arestas = escolhidas;
            s.valor = -1;            
            ResultadoVerificacao r = verificar(grafo, s);
            if (r.viavel) {
                arvores++;
                if (melhorValor < 0 || r.valorRecalculado < melhorValor) {
                    melhorValor = r.valorRecalculado;
                    melhor = s;
                    melhor.valor = r.valorRecalculado;
                }
            }
            return;
        }
        for (int i = inicio; i < static_cast<int>(todas.size()); i++) {
            escolhidas.push_back(todas[i]);
            enumerar(i + 1);
            escolhidas.pop_back();
        }
    }
};

struct CasoDeTeste {
    std::string nome;
    int arvoresEsperadas;
    int otimoEsperado;                
    std::vector<Aresta> solucaoAMao;  
};

int main() {

    std::vector<CasoDeTeste> casos = {
        {"p1_casa", 11, 0, {{5,1}, {1,2}, {2,3}, {3,4}}},
        {"p2_roda", 121, 0, {{2,1}, {1,3}, {3,4}, {4,5}, {5,6}}},
        {"p3_aranha", 3, 1, {{1,2}, {2,3}, {1,4}, {4,5}, {1,6}, {6,7}}},
        {"p4_petersen", 2000, 0, {{9,7}, {7,10}, {10,5}, {5,4}, {4,3}, {3,2}, {2,1}, {1,6}, {6,8}}},
        {"p5_halteres", 256, 0, {{3,1}, {1,2}, {2,4}, {4,5}, {5,6}, {6,7}, {7,8}}},
    };

    for (const CasoDeTeste& caso : casos) {
        Grafo g = lerInstancia("instancias_pequenas/" + caso.nome + ".txt");
        int n = g.numeroVertices();
        std::cout << caso.nome << " (n=" << n << ", m=" << g.numeroArestas() << ")\n";

        ForcaBruta fb(g);
        fb.enumerar(0);
        std::cout << "  arvores geradoras: " << fb.arvores
                  << " | otimo por forca bruta: " << fb.melhorValor << "\n";
        conferir(fb.arvores == caso.arvoresEsperadas,
                 "numero de arvores geradoras = " + std::to_string(caso.arvoresEsperadas));
        conferir(fb.melhorValor == caso.otimoEsperado,
                 "otimo = " + std::to_string(caso.otimoEsperado));

        Solucao otima = fb.melhor;
        conferir(verificar(g, otima).aprovada(), "solucao otima APROVADA");

        Solucao aMao;
        aMao.arestas = caso.solucaoAMao;
        aMao.valor = caso.otimoEsperado;
        conferir(verificar(g, aMao).aprovada(), "solucao feita a mao (relatorio) APROVADA");


        Solucao valorErrado = otima;
        valorErrado.valor = otima.valor + 1;
        ResultadoVerificacao ra = verificar(g, valorErrado);
        conferir(!ra.aprovada() && ra.viavel && !ra.valorCorreto,
                 "valor errado (otimo+1) REPROVADA");

        Solucao semAresta = otima;
        semAresta.arestas.pop_back();
        semAresta.valor = recalcularObjetivo(n, semAresta.arestas);  // valor "honesto"
        ResultadoVerificacao rb = verificar(g, semAresta);
        conferir(!rb.aprovada() && temErro(rb, "Nao e conexa"),
                 "uma aresta a menos REPROVADA (desconexa)");

        Aresta naoAresta(0, 0);
        for (int u = 1; u <= n && naoAresta.first == 0; u++) {
            for (int v = u + 1; v <= n; v++) {
                if (!g.existeAresta(u, v)) {
                    naoAresta = Aresta(u, v);
                    break;
                }
            }
        }
        Solucao comNaoAresta = otima;
        comNaoAresta.arestas[0] = naoAresta;
        comNaoAresta.valor = recalcularObjetivo(n, comNaoAresta.arestas);
        ResultadoVerificacao rc = verificar(g, comNaoAresta);
        conferir(!rc.aprovada() && temErro(rc, "nao existe em G"),
                 "troca por (" + std::to_string(naoAresta.first) + "," +
                 std::to_string(naoAresta.second) + ") que nao e aresta de G REPROVADA");

        bool achou = false;
        Solucao comCiclo;
        for (const Aresta& f : g.arestas()) {
            bool fNaArvore = false;
            for (const Aresta& a : otima.arestas) {
                if ((a.first == f.first && a.second == f.second) ||
                    (a.first == f.second && a.second == f.first)) {
                    fNaArvore = true;
                }
            }
            if (fNaArvore) continue;
            for (int i = 0; i < static_cast<int>(otima.arestas.size()) && !achou; i++) {
                Solucao tentativa = otima;
                tentativa.arestas[i] = f;
                if (!conexoSimples(n, tentativa.arestas)) {
                    comCiclo = tentativa;
                    achou = true;
                }
            }
            if (achou) break;
        }
        if (achou) {
            comCiclo.valor = recalcularObjetivo(n, comCiclo.arestas);
            ResultadoVerificacao rd = verificar(g, comCiclo);
            conferir(!rd.aprovada() && temErro(rd, "fecha um ciclo"),
                     "troca por aresta de G que fecha ciclo REPROVADA");
        } else {
            conferir(false, "nao foi possivel montar a corrupcao com ciclo");
        }
        std::cout << "\n";
    }

    if (falhas == 0) {
        std::cout << "TODOS OS TESTES PASSARAM\n";
        return 0;
    }
    std::cout << falhas << " TESTE(S) FALHARAM\n";
    return 1;
}
