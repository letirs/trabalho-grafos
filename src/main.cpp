#include "grafo.h"
#include "leitor.h"
#include "guloso.h"
#include "randomizados.h"
#include "verificador.h"
#include "experimentos.h"
#include <iostream>
#include <chrono>
#include <random>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <limits>

double lerAlfa(const std::string& texto) {
    std::size_t pos;
    double alfa = std::stod(texto, &pos);
    if (pos != texto.size() || !std::isfinite(alfa) || alfa < 0 || alfa > 1) {
        throw std::invalid_argument("Alfa deve estar entre 0 e 1.");
    }
    return alfa;
}

std::vector<double> lerAlfas(const std::string& texto) {
    std::vector<double> alfas;
    std::stringstream stream(texto);
    std::string valor;
    if (texto.empty() || texto.back() == ',') {
        throw std::invalid_argument("Lista de alfas invalida.");
    }
    while (std::getline(stream, valor, ',')) {
        alfas.push_back(lerAlfa(valor));
    }
    return alfas;
}

int lerInteiro(const std::string& texto) {
    std::size_t pos;
    int valor = std::stoi(texto, &pos);
    if (pos != texto.size()) {
        throw std::invalid_argument("Parametro inteiro invalido.");
    }
    return valor;
}

uint32_t obterSemente(int argc, char* argv[], int posicao) {
    if (argc > posicao) {
        std::string texto = argv[posicao];
        if (texto.empty() || texto.find_first_not_of("0123456789") != std::string::npos) {
            throw std::invalid_argument("Semente invalida.");
        }
        unsigned long long valor = std::stoull(texto);
        if (valor > std::numeric_limits<uint32_t>::max()) {
            throw std::invalid_argument("Semente fora do intervalo permitido.");
        }
        return static_cast<uint32_t>(valor);
    }
    return static_cast<uint32_t>(
        std::chrono::system_clock::now().time_since_epoch().count()
    );
}

void imprimirUso() {
    std::cout << "Modo de uso:\n";
    std::cout << "./grafos <instancia> ler [semente]\n";
    std::cout << "./grafos <instancia> guloso [semente]\n";
    std::cout << "./grafos <instancia> randomizado <alfa> <iteracoes> [semente]\n";
    std::cout << "./grafos <instancia> reativo <alfas> <iteracoes> <bloco> [semente]\n";
}

int main(int argc, char* argv[]) {
    try {
        if (argc < 3) {
            imprimirUso();
            return 1;
        }

        DadosExecucao dados;
        dados.instancia = argv[1];
        dados.algoritmo = argv[2];
        std::vector<double> alfas;
        int posicaoSemente;

        if (dados.algoritmo == "ler" || dados.algoritmo == "guloso") {
            if (argc > 4) {
                throw std::invalid_argument("Quantidade de parametros invalida.");
            }
            posicaoSemente = 3;
            if (dados.algoritmo == "guloso") {
                dados.alfas = "0";
                dados.iteracoes = 1;
            }
        } else if (dados.algoritmo == "randomizado") {
            if (argc < 5 || argc > 6) {
                throw std::invalid_argument("Informe alfa e iteracoes.");
            }
            dados.alfas = argv[3];
            alfas.push_back(lerAlfa(dados.alfas));
            dados.iteracoes = lerInteiro(argv[4]);
            if (dados.iteracoes < 30) {
                throw std::invalid_argument("O randomizado exige pelo menos 30 iteracoes.");
            }
            posicaoSemente = 5;
        } else if (dados.algoritmo == "reativo") {
            if (argc < 6 || argc > 7) {
                throw std::invalid_argument("Informe alfas, iteracoes e bloco.");
            }
            dados.alfas = argv[3];
            alfas = lerAlfas(dados.alfas);
            dados.iteracoes = lerInteiro(argv[4]);
            dados.bloco = lerInteiro(argv[5]);
            if (dados.iteracoes < 300) {
                throw std::invalid_argument("O reativo exige pelo menos 300 iteracoes.");
            }
            if (dados.bloco < 30 || dados.bloco > 50) {
                throw std::invalid_argument("O bloco deve estar entre 30 e 50.");
            }
            posicaoSemente = 6;
        } else {
            throw std::invalid_argument("Algoritmo invalido.");
        }

        dados.semente = obterSemente(argc, argv, posicaoSemente);
        std::mt19937 rng(dados.semente);
        std::cout << "Semente: " << dados.semente << "\n";

        Grafo grafo = lerInstancia(dados.instancia);
        std::cout << "Vertices: " << grafo.numeroVertices() << "\n";
        std::cout << "Arestas: " << grafo.numeroArestas() << "\n";

        if (dados.algoritmo == "ler") {
            std::cout << "Instancia conexa, leitura concluida.\n";
            return 0;
        }

        Resultado resultado;
        auto inicio = std::chrono::steady_clock::now();

        if (dados.algoritmo == "guloso") {
            resultado.melhor = construir(grafo, 0.0, rng);
            resultado.media = resultado.melhor.valor;
            resultado.melhorAlfa = 0.0;
        } else if (dados.algoritmo == "randomizado") {
            resultado = randomizado(grafo, alfas[0], dados.iteracoes, rng);
        } else {
            resultado = reativo(grafo, alfas, dados.iteracoes, dados.bloco, rng);
        }

        auto fim = std::chrono::steady_clock::now();
        dados.tempo = std::chrono::duration<double>(fim - inicio).count();

        std::string mensagem;
        if (!verificar(grafo, resultado.melhor, mensagem)) {
            std::cerr << "Solucao invalida: " << mensagem << "\n";
            return 1;
        }

        dados.melhorValor = resultado.melhor.valor;
        dados.media = resultado.media;
        dados.melhorAlfa = resultado.melhorAlfa;

        std::cout << "Solucao valida!\n";
        std::cout << "Melhor valor: " << dados.melhorValor << "\n";
        std::cout << "Media: " << dados.media << "\n";
        std::cout << "Melhor alfa: " << dados.melhorAlfa << "\n";
        std::cout << "Tempo: " << dados.tempo << " segundos\n";

        imprimirSolucao(grafo, resultado.melhor, std::cout);
        registrarExecucao(dados);

        return 0;
    } catch (const std::exception& erro) {
        std::cerr << "Erro: " << erro.what() << "\n";
        imprimirUso();
        return 1;
    }
}