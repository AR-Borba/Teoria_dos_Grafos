#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "../headers/data.h"
#include "../headers/graph.h"
#include "../headers/heuristicas.h"
#include "../headers/verificador.h"

using namespace std;

struct ResumoConfiguracao {
    string instancia;
    string algoritmo;
    string parametros;
    int melhor10 = 0;
    double media10 = 0.0;
    double tempoMedioSeg = 0.0;
    int literaturaMax = -1;
    bool todasValidadas = true;
};

double calcularDesvioTemaA(int maxLit, double z) {
    if (maxLit <= 0) return 0.0;
    return ((static_cast<double>(maxLit) - z) / static_cast<double>(maxLit)) * 100.0;
}

void salvarResumoRelatorioCSV(const string &caminhoCSV, const ResumoConfiguracao &res) {
    bool arquivoExiste = false;
    {
        ifstream check(caminhoCSV);
        arquivoExiste = check.good();
    }

    ofstream out(caminhoCSV, ios::app);
    if (!out.is_open()) {
        cerr << "Erro ao abrir CSV de resumo: " << caminhoCSV << "\n";
        return;
    }

    if (!arquivoExiste) {
        out << "instancia,algoritmo,parametros,melhor_10,media_10,tempo_medio_seg,"
            << "literatura_max,desvio_melhor_pct,desvio_media_pct,todas_validadas\n";
    }

    out << res.instancia << ","
        << res.algoritmo << ",\""
        << res.parametros << "\","
        << res.melhor10 << ","
        << fixed << setprecision(4) << res.media10 << ","
        << fixed << setprecision(6) << res.tempoMedioSeg << ",";

    if (res.literaturaMax > 0) {
        double desvioMelhor = calcularDesvioTemaA(res.literaturaMax, static_cast<double>(res.melhor10));
        double desvioMedia = calcularDesvioTemaA(res.literaturaMax, res.media10);
        out << res.literaturaMax << ","
            << fixed << setprecision(2) << desvioMelhor << ","
            << fixed << setprecision(2) << desvioMedia << ",";
    } else {
        out << ",,,";
    }

    out << (res.todasValidadas ? "SIM" : "NAO") << "\n";
}

unsigned int gerarSeedBase() {
    auto ns = chrono::duration_cast<chrono::nanoseconds>(
        chrono::high_resolution_clock::now().time_since_epoch()).count();
    return static_cast<unsigned int>(ns);
}

void exportarArestas(const SolucaoMLST &sol, ostream &saida){
    for (size_t i = 0; i<sol.arestasArvore.size(); i++)
        saida << sol.arestasArvore[i].first << " " << sol.arestasArvore[i].second << "\n";
}

bool salvarSolucao(const string &caminho, const SolucaoMLST &sol){
    ofstream out(caminho);
    if (!out.is_open()) return false;
    exportarArestas(sol, out);
    return true;
}

int main(int argc, char *argv[]) {
    // Uso:
    // ./programa <caminho_instancia> [Max_Literatura] [seed_base]
    string caminho = "dados.csv";
    int literaturaMax = -1;
    unsigned int seedBase = 0;
    bool seedInformada = false;
    bool imprimirSolucao = true;
    string arquivoSolucao = "solucao.txt";

    vector<string> posicionais;
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        if (arg == "--imprimir-solucao") {
            imprimirSolucao = true;
        } else if (arg == "--saida-solucao") {
            if (i + 1 < argc) {
                arquivoSolucao = argv[++i];
            } else {
                cerr << "Faltou o nome do arquivo apos --saida-solucao\n";
                return 1;
            }
        } else if (arg == "-h" || arg == "--help") {
            cout << "Uso: " << argv[0]
                 << " <instancia> [Max_Literatura] [seed_base]"
                 << " [--imprimir-solucao] [--saida-solucao <arquivo>]\n";
            return 0;
        } else {
            posicionais.push_back(arg);
        }
    }

    try {
        if (posicionais.size() > 0) caminho = posicionais[0];
        if (posicionais.size() > 1) literaturaMax = stoi(posicionais[1]);
        if (posicionais.size() > 2) {
            seedBase = static_cast<unsigned int>(stoul(posicionais[2]));
            seedInformada = true;
        }
    } catch (const exception &) {
        cerr << "Max_Literatura e seed_base devem ser numeros\n";
        return 1;
    }

    if(!seedInformada) seedBase=gerarSeedBase();

    Graph g;
    carregar(caminho, g);

    if (g.numVertices() == 0) {
        cerr << "Grafo vazio ou erro ao carregar instancia: " << caminho << "\n";
        return 1;
    }

    cout << "Instancia: " << caminho
         << " | V=" << g.numVertices()
         << " | E=" << g.numArestas()
         << " | SeedBase=" << seedBase;
    if (literaturaMax > 0) {
        cout << " | Literatura(Max)=" << literaturaMax;
    }
    cout << "\n\n";

    const int NUM_EXECUCOES = 10;
    const vector<double> ALPHAS_TESTE = {0.1, 0.3, 0.5};
    const int ITER_RANDOMIZADO = 30;
    const int ITER_REATIVO = 300;
    const int BLOCO_REATIVO = 30;

    mt19937 geradorSeeds(seedBase);
    uniform_int_distribution<unsigned int> distSeed(1, 4000000000U);
    SolucaoMLST melhorGlobal;
    melhorGlobal.numFolhas=-1;
    string origemMelhor="nenhuma";

    // ---------------------------------------------------------
    // 1. GULOSO (10 execucoes para manter padrao de tempo e tabela)
    // ---------------------------------------------------------
    {
        ResumoConfiguracao resumo;
        resumo.instancia = caminho;
        resumo.algoritmo = "Guloso";
        resumo.parametros = "deterministico";
        resumo.literaturaMax = literaturaMax;
        resumo.melhor10 = -1;

        double somaMelhores = 0.0;
        double somaTempos = 0.0;

        for (int exec = 1; exec <= NUM_EXECUCOES; ++exec) {
            unsigned int seed = distSeed(geradorSeeds);

            auto t0 = chrono::steady_clock::now();
            SolucaoMLST sol = algoritmoGuloso(g);
            auto t1 = chrono::steady_clock::now();
            double tempoSeg = chrono::duration<double>(t1 - t0).count();

            ResultadoVerificacao verif = verificarSolucao(g, sol.arestasArvore, sol.numFolhas);
            if (!verif.valida || !verif.bateComReportado) {
                resumo.todasValidadas = false;
                cerr << "[ALERTA] Guloso exec " << exec << " falhou no verificador: " << verif.motivo << "\n";
            }

            if (sol.numFolhas > melhorGlobal.numFolhas) {
                melhorGlobal=sol;
                origemMelhor="Guloso (exec " + to_string(exec) + ")";
            }
            if (sol.numFolhas > resumo.melhor10) resumo.melhor10 = sol.numFolhas;
            somaMelhores += sol.numFolhas;
            somaTempos += tempoSeg;

            registrarResultadoCSV("resultados_execucoes.csv", {
                caminho, "Guloso", "exec=" + to_string(exec), to_string(seed),
                tempoSeg, sol.numFolhas, sol.mediaSolucoes, -1.0
            });
        }

        resumo.media10 = somaMelhores / NUM_EXECUCOES;
        resumo.tempoMedioSeg = somaTempos / NUM_EXECUCOES;
        salvarResumoRelatorioCSV("resumo_relatorio.csv", resumo);

        cout << "[Guloso] Melhor(10)=" << resumo.melhor10
             << " | Media(10)=" << fixed << setprecision(2) << resumo.media10
             << " | TempoMedio=" << setprecision(6) << resumo.tempoMedioSeg << "s"
             << " | Validado=" << (resumo.todasValidadas ? "SIM" : "NAO") << "\n";
    }

    // ---------------------------------------------------------
    // 2. GULOSO RANDOMIZADO (para cada alpha, 10 execucoes)
    // ---------------------------------------------------------
    for (double alpha : ALPHAS_TESTE) {
        ResumoConfiguracao resumo;
        resumo.instancia = caminho;
        resumo.algoritmo = "GulosoRandomizado";
        resumo.parametros = "alpha=" + to_string(alpha).substr(0, 4) + ";iter=" + to_string(ITER_RANDOMIZADO);
        resumo.literaturaMax = literaturaMax;
        resumo.melhor10 = -1;

        double somaMelhores = 0.0;
        double somaTempos = 0.0;

        for (int exec = 1; exec <= NUM_EXECUCOES; ++exec) {
            unsigned int seed = distSeed(geradorSeeds);

            auto t0 = chrono::steady_clock::now();
            SolucaoMLST sol = algoritmoGulosoRandomizado(g, alpha, ITER_RANDOMIZADO, seed);
            auto t1 = chrono::steady_clock::now();
            double tempoSeg = chrono::duration<double>(t1 - t0).count();

            ResultadoVerificacao verif = verificarSolucao(g, sol.arestasArvore, sol.numFolhas);
            if (!verif.valida || !verif.bateComReportado) {
                resumo.todasValidadas = false;
                cerr << "[ALERTA] Randomizado (alpha=" << alpha << ") exec " << exec
                     << " falhou no verificador: " << verif.motivo << "\n";
            }

            if (sol.numFolhas > melhorGlobal.numFolhas) {
                melhorGlobal=sol;
                origemMelhor="Randomizado alpha=" + to_string(alpha).substr(0,4) + " (exec " + to_string(exec) +")";
            }
            if (sol.numFolhas > resumo.melhor10) resumo.melhor10 = sol.numFolhas;
            somaMelhores += sol.numFolhas;
            somaTempos += tempoSeg;

            registrarResultadoCSV("resultados_execucoes.csv", {
                caminho, "GulosoRandomizado",
                resumo.parametros + ";exec=" + to_string(exec),
                to_string(seed), tempoSeg, sol.numFolhas, sol.mediaSolucoes, -1.0
            });
        }

        resumo.media10 = somaMelhores / NUM_EXECUCOES;
        resumo.tempoMedioSeg = somaTempos / NUM_EXECUCOES;
        salvarResumoRelatorioCSV("resumo_relatorio.csv", resumo);

        cout << "[Randomizado alpha=" << setprecision(1) << alpha << "] "
             << "Melhor(10)=" << resumo.melhor10
             << " | Media(10)=" << fixed << setprecision(2) << resumo.media10
             << " | TempoMedio=" << setprecision(6) << resumo.tempoMedioSeg << "s"
             << " | Validado=" << (resumo.todasValidadas ? "SIM" : "NAO") << "\n";
    }

    // ---------------------------------------------------------
    // 3. GULOSO RANDOMIZADO REATIVO (10 execucoes)
    // ---------------------------------------------------------
    {
        ResumoConfiguracao resumo;
        resumo.instancia = caminho;
        resumo.algoritmo = "GulosoRandomizadoReativo";
        resumo.parametros = "alphas=0.1,0.3,0.5;iter=" + to_string(ITER_REATIVO) + ";bloco=" + to_string(BLOCO_REATIVO);
        resumo.literaturaMax = literaturaMax;
        resumo.melhor10 = -1;

        double somaMelhores = 0.0;
        double somaTempos = 0.0;

        for (int exec = 1; exec <= NUM_EXECUCOES; ++exec) {
            unsigned int seed = distSeed(geradorSeeds);

            auto t0 = chrono::steady_clock::now();
            SolucaoMLST sol = algoritmoGulosoRandomizadoReativo(
                g, ALPHAS_TESTE, ITER_REATIVO, BLOCO_REATIVO, seed
            );
            auto t1 = chrono::steady_clock::now();
            double tempoSeg = chrono::duration<double>(t1 - t0).count();

            ResultadoVerificacao verif = verificarSolucao(g, sol.arestasArvore, sol.numFolhas);
            if (!verif.valida || !verif.bateComReportado) {
                resumo.todasValidadas = false;
                cerr << "[ALERTA] Reativo exec " << exec << " falhou no verificador: " << verif.motivo << "\n";
            }

            if (sol.numFolhas > melhorGlobal.numFolhas) {
                melhorGlobal = sol;
                origemMelhor = "Reativo (exec " + to_string(exec) + ")";
            }
            if (sol.numFolhas > resumo.melhor10) resumo.melhor10 = sol.numFolhas;
            somaMelhores += sol.numFolhas;
            somaTempos += tempoSeg;

            registrarResultadoCSV("resultados_execucoes.csv", {
                caminho, "GulosoRandomizadoReativo",
                resumo.parametros + ";exec=" + to_string(exec),
                to_string(seed), tempoSeg, sol.numFolhas, sol.mediaSolucoes, sol.melhorAlpha
            });
        }

        resumo.media10 = somaMelhores / NUM_EXECUCOES;
        resumo.tempoMedioSeg = somaTempos / NUM_EXECUCOES;
        salvarResumoRelatorioCSV("resumo_relatorio.csv", resumo);

        cout << "[Reativo] Melhor(10)=" << resumo.melhor10
             << " | Media(10)=" << fixed << setprecision(2) << resumo.media10
             << " | TempoMedio=" << setprecision(6) << resumo.tempoMedioSeg << "s"
             << " | Validado=" << (resumo.todasValidadas ? "SIM" : "NAO") << "\n";
    }

    cout << "\nMelhor solucao encontrada: " << melhorGlobal.numFolhas
         << " folhas | origem: " << origemMelhor << "\n";

    if (imprimirSolucao) {
        cout << "\nArestas da arvore (formato csacademy):\n";
        exportarArestas(melhorGlobal, cout);
    }

    if (salvarSolucao(arquivoSolucao, melhorGlobal))
        cout << "Arvore exportada para: " << arquivoSolucao << "\n";
    else
        cerr << "Erro ao exportar a arvore para: " << arquivoSolucao << "\n";

    cout << "\nConcluido! Arquivos gerados: resultados_execucoes.csv, "
         << "resumo_relatorio.csv e " << arquivoSolucao << "\n";
    return 0;
}