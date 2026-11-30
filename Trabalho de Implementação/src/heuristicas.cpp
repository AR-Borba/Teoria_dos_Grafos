#include "../headers/heuristicas.h"
#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <sstream>

using namespace std;

namespace {

struct ArestaCandidata {
    int uIdx;
    int vIdx;
    string uId;
    string vId;
    double score;
};

// Constroi uma arvore geradora (|V| - 1 arestas, sem ciclos) tentando maximizar folhas.
// Se usarRCL == false, escolhe sempre a candidata de maior score (Guloso).
// Se usarRCL == true, monta a RCL com base em alpha e sorteia usando rng.
SolucaoMLST construirArvore(
    Graph &grafo,
    bool usarRCL,
    double alpha,
    mt19937 *rng
) {
    SolucaoMLST sol;
    int n = grafo.numVertices();
    if (n <= 1) {
        sol.numFolhas = (n == 1) ? 1 : 0;
        return sol;
    }

    vector<Node *> nos = grafo.getNodes();
    map<string, int> idxPorId;
    for (int i = 0; i < n; ++i) {
        idxPorId[nos[i]->getId()] = i;
    }

    vector<bool> naArvore(n, false);
    vector<int> grauT(n, 0);

    // Comeca pelo primeiro vertice do grafo
    int inicio = 0;
    naArvore[inicio] = true;

    int arestasAdicionadas = 0;

    while (arestasAdicionadas < n - 1) {
        vector<ArestaCandidata> candidatas;

        // Varre arestas que ligam um vertice ja na arvore a outro ainda fora dela
        for (int i = 0; i < n; ++i) {
            if (!naArvore[i]) continue;

            const string &idI = nos[i]->getId();
            const vector<Node *> &vizinhos = grafo.getVizinhos(idI);

            for (Node *viz : vizinhos) {
                int j = idxPorId[viz->getId()];
                if (!naArvore[j]) {
                    // Pontuacao da aresta (i -> j), onde i esta na arvore e j entra na arvore:
                    // - Se grauT[i] == 1, i vira vertice interno (deixa de ser folha): penaliza forte
                    // - Se grauT[i] == 0 (so ocorre no inicio), i vira folha agora: bonifica
                    // - Penaliza levemente grauT[i] alto para nao concentrar grau sem necessidade
                    double score = 0.0;
                    if (grauT[i] == 1) {
                        score -= 10.0;
                    } else if (grauT[i] == 0) {
                        score += 5.0;
                    }
                    score -= 0.5 * grauT[i];

                    candidatas.push_back({i, j, idI, viz->getId(), score});
                }
            }
        }

        // Caso o grafo seja desconexo e nao haja mais arestas cruzando o corte
        if (candidatas.empty()) {
            break;
        }

        ArestaCandidata escolhida = candidatas[0];

        if (!usarRCL || rng == nullptr) {
            for (const auto &c : candidatas) {
                if (c.score > escolhida.score) {
                    escolhida = c;
                }
            }
        } else {
            double melhorScore = candidatas[0].score;
            double piorScore = candidatas[0].score;
            for (const auto &c : candidatas) {
                if (c.score > melhorScore) melhorScore = c.score;
                if (c.score < piorScore) piorScore = c.score;
            }

            double alphaClamp = max(0.0, min(1.0, alpha));
            // limite proximo do melhorScore quando alpha ~ 0, e mais amplo quando alpha ~ 1
            double limite = melhorScore - alphaClamp * (melhorScore - piorScore);

            vector<ArestaCandidata> rcl;
            for (const auto &c : candidatas) {
                if (c.score >= limite - 1e-9) {
                    rcl.push_back(c);
                }
            }

            if (rcl.empty()) {
                rcl = candidatas;
            }

            uniform_int_distribution<int> dist(0, static_cast<int>(rcl.size()) - 1);
            escolhida = rcl[dist(*rng)];
        }

        naArvore[escolhida.vIdx] = true;
        grauT[escolhida.uIdx]++;
        grauT[escolhida.vIdx]++;
        sol.arestasArvore.push_back({escolhida.uId, escolhida.vId});
        arestasAdicionadas++;
    }

    sol.numFolhas = contarFolhasArvore(n, grauT);
    return sol;
}

string dataHoraAtual() {
    auto agora = chrono::system_clock::now();
    time_t tempoT = chrono::system_clock::to_time_t(agora);
    tm tmLocal{};
#if defined(_WIN32)
    localtime_s(&tmLocal, &tempoT);
#else
    localtime_r(&tempoT, &tmLocal);
#endif
    ostringstream oss;
    oss << put_time(&tmLocal, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

} // namespace

int contarFolhasArvore(int numVertices, const vector<int> &grauArvore) {
    if (numVertices <= 0) return 0;
    if (numVertices == 1) return 1;

    int folhas = 0;
    for (int i = 0; i < numVertices; ++i) {
        if (grauArvore[i] == 1) {
            folhas++;
        }
    }
    return folhas;
}

SolucaoMLST algoritmoGuloso(Graph &grafo) {
    SolucaoMLST sol = construirArvore(grafo, false, 0.0, nullptr);
    sol.mediaSolucoes = static_cast<double>(sol.numFolhas);
    return sol;
}

SolucaoMLST algoritmoGulosoRandomizado(
    Graph &grafo,
    double alpha,
    int numIteracoes,
    unsigned int seed
) {
    SolucaoMLST melhorSol;
    melhorSol.numFolhas = -1;

    if (numIteracoes <= 0) {
        return construirArvore(grafo, false, 0.0, nullptr);
    }

    mt19937 rng(seed);
    double somaFolhas = 0.0;

    for (int it = 0; it < numIteracoes; ++it) {
        SolucaoMLST atual = construirArvore(grafo, true, alpha, &rng);
        somaFolhas += atual.numFolhas;

        if (atual.numFolhas > melhorSol.numFolhas) {
            melhorSol = atual;
        }
    }

    melhorSol.mediaSolucoes = somaFolhas / static_cast<double>(numIteracoes);
    return melhorSol;
}

SolucaoMLST algoritmoGulosoRandomizadoReativo(
    Graph &grafo,
    const vector<double> &alphas,
    int numIteracoes,
    int tamanhoBloco,
    unsigned int seed
) {
    if (alphas.empty()) {
        return algoritmoGuloso(grafo);
    }

    int k = static_cast<int>(alphas.size());
    int bloco = (tamanhoBloco > 0) ? tamanhoBloco : max(1, numIteracoes);

    vector<double> prob(k, 1.0 / static_cast<double>(k));
    vector<double> somaQualidade(k, 0.0);
    vector<int> usos(k, 0);

    mt19937 rng(seed);
    uniform_real_distribution<double> distUniforme(0.0, 1.0);

    SolucaoMLST melhorGeral;
    melhorGeral.numFolhas = -1;
    melhorGeral.melhorAlpha = alphas[0];

    double somaTodasSolucoes = 0.0;
    int iteracoesExecutadas = 0;

    for (int it = 0; it < numIteracoes; ++it) {
        // Sorteia indice de alpha conforme vetor de probabilidades
        double r = distUniforme(rng);
        double acumulada = 0.0;
        int idxAlpha = k - 1;
        for (int i = 0; i < k; ++i) {
            acumulada += prob[i];
            if (r <= acumulada) {
                idxAlpha = i;
                break;
            }
        }

        double alphaEscolhido = alphas[idxAlpha];
        SolucaoMLST atual = construirArvore(grafo, true, alphaEscolhido, &rng);

        usos[idxAlpha]++;
        somaQualidade[idxAlpha] += static_cast<double>(atual.numFolhas);
        somaTodasSolucoes += static_cast<double>(atual.numFolhas);
        iteracoesExecutadas++;

        if (atual.numFolhas > melhorGeral.numFolhas) {
            melhorGeral = atual;
            melhorGeral.melhorAlpha = alphaEscolhido;
        }

        // Atualiza probabilidades ao final de cada bloco
        if ((it + 1) % bloco == 0) {
            vector<double> peso(k, 0.0);
            double somaPesos = 0.0;

            for (int i = 0; i < k; ++i) {
                double mediaAlpha = (usos[i] > 0)
                    ? (somaQualidade[i] / static_cast<double>(usos[i]))
                    : 1.0;
                // Evita peso zero para manter exploracao minima
                peso[i] = max(0.05, mediaAlpha);
                somaPesos += peso[i];
            }

            if (somaPesos > 0.0) {
                for (int i = 0; i < k; ++i) {
                    prob[i] = peso[i] / somaPesos;
                }
            }
        }
    }

    if (iteracoesExecutadas > 0) {
        melhorGeral.mediaSolucoes = somaTodasSolucoes / static_cast<double>(iteracoesExecutadas);
    }

    return melhorGeral;
}

void registrarResultadoCSV(const string &caminhoCSV, const RegistroCSV &reg) {
    bool arquivoExiste = false;
    {
        ifstream check(caminhoCSV);
        arquivoExiste = check.good();
    }

    ofstream out(caminhoCSV, ios::app);
    if (!out.is_open()) {
        cerr << "Erro ao abrir CSV para escrita: " << caminhoCSV << "\n";
        return;
    }

    if (!arquivoExiste) {
        out << "data_hora,instancia,algoritmo,parametros,seed,tempo_seg,melhor_solucao,media_solucoes,melhor_alpha\n";
    }

    out << dataHoraAtual() << ","
        << reg.instancia << ","
        << reg.algoritmo << ",\""
        << reg.parametros << "\","
        << reg.seed << ","
        << fixed << setprecision(6) << reg.tempoSegundos << ","
        << reg.melhorSolucao << ","
        << fixed << setprecision(4) << reg.mediaSolucoes << ",";

    if (reg.melhorAlpha >= 0.0) {
        out << fixed << setprecision(4) << reg.melhorAlpha;
    }
    out << "\n";
}