#include "randomizados.h"

#include "guloso.h"

#include <algorithm>
#include <stdexcept>

namespace {

// Sorteia um indice de acordo com o vetor de probabilidades.
int sortearIndice(const std::vector<double>& probabilidades,
                  std::mt19937& rng) {
    std::uniform_real_distribution<double> distribuicao(0.0, 1.0);
    const double sorteado = distribuicao(rng);

    double acumulado = 0.0;
    for (std::size_t i = 0; i < probabilidades.size(); ++i) {
        acumulado += probabilidades[i];
        if (sorteado <= acumulado) {
            return static_cast<int>(i);
        }
    }
    // Protecao contra erro de arredondamento no ultimo intervalo.
    return static_cast<int>(probabilidades.size()) - 1;
}

void atualizarMelhor(Resultado& resultado, const Solucao& solucao,
                     double alfa) {
    if (resultado.melhor.valor < 0 ||
        solucao.valor < resultado.melhor.valor) {
        resultado.melhor = solucao;
        resultado.melhorAlfa = alfa;
    }
}

}  // namespace

// Guloso randomizado simples: executa "iteracoes" construcoes independentes,
// todas com o mesmo alfa, e devolve a melhor solucao encontrada, a media dos
// valores obtidos e o alfa utilizado.
Resultado randomizado(const Grafo& grafo, double alfa, int iteracoes,
                      std::mt19937& rng) {
    if (iteracoes <= 0) {
        throw std::invalid_argument(
            "O numero de iteracoes deve ser positivo.");
    }

    Resultado resultado;
    resultado.melhorAlfa = alfa;

    long long soma = 0;
    for (int i = 0; i < iteracoes; ++i) {
        Solucao solucao = construir(grafo, alfa, rng);
        soma += solucao.valor;
        atualizarMelhor(resultado, solucao, alfa);
    }

    resultado.media = static_cast<double>(soma) / iteracoes;
    return resultado;
}

// Guloso randomizado reativo: mantem uma probabilidade para cada alfa.
// As iteracoes sao divididas em blocos de tamanho "bloco". A cada bloco,
// sorteia-se um alfa de acordo com as probabilidades atuais, constroi-se
// uma solucao e acumulam-se as medias. Ao final do bloco, alfas que
// produziram solucoes melhores recebem probabilidades maiores.
//
// A qualidade de um alfa e 1 / (media + epsilon), de modo que medias menores
// (melhores) geram qualidade maior. Uma parcela de exploracao (10%) e
// mantida em todos os alfas para evitar que algum fique com probabilidade 0.
Resultado reativo(const Grafo& grafo, const std::vector<double>& alfas,
                  int iteracoes, int bloco, std::mt19937& rng) {
    if (alfas.empty()) {
        throw std::invalid_argument("Informe ao menos um valor de alfa.");
    }
    if (iteracoes <= 0) {
        throw std::invalid_argument(
            "O numero de iteracoes deve ser positivo.");
    }
    if (bloco <= 0) {
        throw std::invalid_argument("O tamanho do bloco deve ser positivo.");
    }

    const int quantidadeAlfas = static_cast<int>(alfas.size());
    std::vector<double> probabilidades(
        quantidadeAlfas, 1.0 / quantidadeAlfas);
    std::vector<double> somaTotal(quantidadeAlfas, 0.0);
    std::vector<int> contagemTotal(quantidadeAlfas, 0);

    Resultado resultado;
    long long somaGlobal = 0;
    int feitas = 0;

    while (feitas < iteracoes) {
        const int tamanhoBloco = std::min(bloco, iteracoes - feitas);
        std::vector<double> somaBloco(quantidadeAlfas, 0.0);
        std::vector<int> contagemBloco(quantidadeAlfas, 0);

        for (int t = 0; t < tamanhoBloco; ++t) {
            const int indice = sortearIndice(probabilidades, rng);
            Solucao solucao = construir(grafo, alfas[indice], rng);

            somaBloco[indice] += solucao.valor;
            contagemBloco[indice]++;
            somaTotal[indice] += solucao.valor;
            contagemTotal[indice]++;
            somaGlobal += solucao.valor;

            atualizarMelhor(resultado, solucao, alfas[indice]);
        }
        feitas += tamanhoBloco;

        // Atualizacao das probabilidades ao final do bloco.
        std::vector<double> qualidade(quantidadeAlfas, 0.0);
        double somaQualidade = 0.0;

        for (int i = 0; i < quantidadeAlfas; ++i) {
            double media;
            if (contagemBloco[i] > 0) {
                media = somaBloco[i] / contagemBloco[i];
            } else if (contagemTotal[i] > 0) {
                // Nao foi sorteado neste bloco: usa a media acumulada.
                media = somaTotal[i] / contagemTotal[i];
            } else {
                // Nunca foi sorteado: preserva a probabilidade atual.
                qualidade[i] = probabilidades[i];
                somaQualidade += qualidade[i];
                continue;
            }
            qualidade[i] = 1.0 / (media + 1e-6);
            somaQualidade += qualidade[i];
        }

        const double exploracao = 0.1;
        if (somaQualidade <= 0.0) {
            // Situacao de seguranca: volta ao uniforme.
            std::fill(probabilidades.begin(), probabilidades.end(),
                      1.0 / quantidadeAlfas);
            continue;
        }
        for (int i = 0; i < quantidadeAlfas; ++i) {
            probabilidades[i] =
                (1.0 - exploracao) * (qualidade[i] / somaQualidade) +
                exploracao / quantidadeAlfas;
        }
    }

    resultado.media = static_cast<double>(somaGlobal) / iteracoes;
    return resultado;
}
