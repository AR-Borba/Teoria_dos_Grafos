#include "../headers/heuristicas.h"
#include <algorithm>
#include <chrono>
#include <cmath>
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
    double score;
};

struct GrafoIndexado {
    int n = 0;
    vector<string> idPorIdx;
    vector<vector<int>> adj;
    vector<int> grauOriginal;
};

GrafoIndexado indexarGrafo(const Graph &grafo) {
    GrafoIndexado idx;
    const vector<Node *> &nos = grafo.getNodes();
    idx.n = static_cast<int>(nos.size());
    idx.idPorIdx.resize(idx.n);
    idx.adj.assign(idx.n, vector<int>());
    idx.grauOriginal.assign(idx.n, 0);

    map<string, int> mapaId;
    for (int i = 0; i < idx.n; ++i) {
        string id = nos[i]->getId();
        idx.idPorIdx[i] = id;
        mapaId[id] = i;
    }

    for (int i = 0; i < idx.n; ++i) {
        const vector<Node *> &vizinhos = grafo.getVizinhos(idx.idPorIdx[i]);
        for (Node *viz : vizinhos) {
            if (viz == nullptr) continue;
            auto it = mapaId.find(viz->getId());
            if (it != mapaId.end()) {
                int j = it->second;
                if (i != j) {
                    idx.adj[i].push_back(j);
                }
            }
        }
        idx.grauOriginal[i] = static_cast<int>(idx.adj[i].size());
    }

    return idx;
}

int escolherVerticeInicial(
    const GrafoIndexado &g,
    bool usarRCL,
    double alpha,
    mt19937 *rng
) {
    if (g.n <= 1) return 0;

    int maxGrau = 0;
    for (int i = 0; i < g.n; ++i) {
        if (g.grauOriginal[i] > maxGrau) {
            maxGrau = g.grauOriginal[i];
        }
    }

    if (!usarRCL || rng == nullptr) {
        int melhor = 0;
        for (int i = 1; i < g.n; ++i) {
            if (g.grauOriginal[i] > g.grauOriginal[melhor]) {
                melhor = i;
            }
        }
        return melhor;
    }

    double alphaClamp = max(0.0, min(1.0, alpha));
    double limiteGrau = static_cast<double>(maxGrau) * (1.0 - alphaClamp);

    vector<int> candidatos;
    for (int i = 0; i < g.n; ++i) {
        if (static_cast<double>(g.grauOriginal[i]) >= limiteGrau - 1e-9) {
            candidatos.push_back(i);
        }
    }

    if (candidatos.empty()) {
        candidatos.push_back(0);
    }

    uniform_int_distribution<int> dist(0, static_cast<int>(candidatos.size()) - 1);
    return candidatos[dist(*rng)];
}

// Constroi uma arvore geradora (|V| - 1 arestas, sem ciclos) tentando maximizar folhas.
SolucaoMLST construirArvore(
    const GrafoIndexado &g,
    bool usarRCL,
    double alpha,
    mt19937 *rng
) {
    SolucaoMLST sol;
    int n = g.n;
    if (n <= 1) {
        sol.numFolhas = 0;
        return sol;
    }

    vector<bool> naArvore(n, false);
    vector<int> grauT(n, 0);
    vector<int> grauResidual(n, 0);
    for (int i = 0; i < n; ++i) {
        grauResidual[i] = g.grauOriginal[i];
    }

    int inicio = escolherVerticeInicial(g, usarRCL, alpha, rng);
    naArvore[inicio] = true;
    for (int viz : g.adj[inicio]) {
        grauResidual[viz]--;
    }

    int arestasAdicionadas = 0;

    while (arestasAdicionadas < n - 1) {
        vector<ArestaCandidata> candidatas;

        for (int u = 0; u < n; ++u) {
            if (!naArvore[u]) continue;

            for (int v : g.adj[u]) {
                if (naArvore[v]) continue;

                // Prioriza expandir vertices ja internos (grauT[u] >= 2) sem perder folhas;
                // caso contrario, avalia o ganho/custo via grau residual de v e u.
                double score = 0.0;
                if (grauT[u] >= 2) {
                    score = 100.0 + static_cast<double>(grauResidual[v]) + 0.1 * grauT[u];
                } else if (grauT[u] == 1) {
                    score = 10.0 + static_cast<double>(grauResidual[v]) - 0.2 * grauResidual[u];
                } else {
                    score = 50.0 + static_cast<double>(grauResidual[v]);
                }

                candidatas.push_back({u, v, score});
            }
        }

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

        int u = escolhida.uIdx;
        int v = escolhida.vIdx;

        naArvore[v] = true;
        grauT[u]++;
        grauT[v]++;
        for (int viz : g.adj[v]) {
            grauResidual[viz]--;
        }

        sol.arestasArvore.push_back({g.idPorIdx[u], g.idPorIdx[v]});
        arestasAdicionadas++;
    }

    sol.numFolhas = contarFolhasArvore(n, grauT);
    return sol;
}

string dataHoraAtual() {
    auto agora = chrono::system_clock::now();
    time_t tempoT = chrono::system_clock::to_time_t(agora);
    tm *tmLocal = localtime(&tempoT);
    ostringstream oss;
    oss << put_time(tmLocal, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

} // namespace

int contarFolhasArvore(int numVertices, const vector<int> &grauArvore) {
    if (numVertices <= 1) return 0;

    int folhas = 0;
    for (int i = 0; i < numVertices; ++i) {
        if (i < static_cast<int>(grauArvore.size()) && grauArvore[i] == 1) {
            folhas++;
        }
    }
    return folhas;
}

SolucaoMLST algoritmoGuloso(Graph &grafo) {
    GrafoIndexado g = indexarGrafo(grafo);
    SolucaoMLST sol = construirArvore(g, false, 0.0, nullptr);
    sol.mediaSolucoes = static_cast<double>(sol.numFolhas);
    return sol;
}

SolucaoMLST algoritmoGulosoRandomizado(
    Graph &grafo,
    double alpha,
    int numIteracoes,
    unsigned int seed
) {
    GrafoIndexado g = indexarGrafo(grafo);

    if (numIteracoes <= 0) {
        SolucaoMLST sol = construirArvore(g, false, 0.0, nullptr);
        sol.mediaSolucoes = static_cast<double>(sol.numFolhas);
        return sol;
    }

    SolucaoMLST melhorSol;
    melhorSol.numFolhas = -1;

    mt19937 rng(seed);
    double somaFolhas = 0.0;

    for (int it = 0; it < numIteracoes; ++it) {
        SolucaoMLST atual = construirArvore(g, true, alpha, &rng);
        somaFolhas += static_cast<double>(atual.numFolhas);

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

    GrafoIndexado g = indexarGrafo(grafo);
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
    const double delta = 5.0;

    for (int it = 0; it < numIteracoes; ++it) {
        int idxAlpha = 0;
        // Garante ao menos uma execucao de cada alpha antes de priorizar
        if (it < k) {
            idxAlpha = it;
        } else {
            double r = distUniforme(rng);
            double acumulada = 0.0;
            idxAlpha = k - 1;
            for (int i = 0; i < k; ++i) {
                acumulada += prob[i];
                if (r <= acumulada) {
                    idxAlpha = i;
                    break;
                }
            }
        }

        double alphaEscolhido = alphas[idxAlpha];
        SolucaoMLST atual = construirArvore(g, true, alphaEscolhido, &rng);

        usos[idxAlpha]++;
        somaQualidade[idxAlpha] += static_cast<double>(atual.numFolhas);
        somaTodasSolucoes += static_cast<double>(atual.numFolhas);
        iteracoesExecutadas++;

        if (atual.numFolhas > melhorGeral.numFolhas) {
            melhorGeral = atual;
            melhorGeral.melhorAlpha = alphaEscolhido;
        }

        // Atualiza probabilidades ao final de cada bloco (apos testar todos os alphas)
        if ((it + 1) % bloco == 0 && it + 1 >= k) {
            double melhorGlobal = max(1.0, static_cast<double>(melhorGeral.numFolhas));
            vector<double> peso(k, 0.0);
            double somaPesos = 0.0;

            for (int i = 0; i < k; ++i) {
                if (usos[i] > 0) {
                    double mediaAlpha = somaQualidade[i] / static_cast<double>(usos[i]);
                    double razao = max(0.01, mediaAlpha / melhorGlobal);
                    peso[i] = pow(razao, delta);
                } else {
                    peso[i] = 1.0;
                }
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