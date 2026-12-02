#ifndef HEURISTICAS_H
#define HEURISTICAS_H

#include <string>
#include <vector>
#include <utility>
#include "graph.h"

using namespace std;

struct SolucaoMLST{
    vector<pair<string, string>> arestasArvore;
    int numFolhas = 0;
    double mediaSolucoes = 0.0;
    double melhorAlpha = -1.0;
};

struct RegistroCSV{
    string instancia;
    string algoritmo;
    string parametros;
    string seed;
    double tempoSegundos = 0.0;
    int melhorSolucao = 0;
    double mediaSolucoes = 0.0;
    double melhorAlpha = -1.0;
};

SolucaoMLST algoritmoGuloso(Graph &grafo);

SolucaoMLST algoritmoGulosoRandomizado(
    Graph &grafo,
    double alpha,
    int numIteracoes,
    unsigned int seed
);

SolucaoMLST algoritmoGulosoRandomizadoReativo(
    Graph &grafo,
    const vector<double> &alphas,
    int numIteracoes,
    int tamanhoBloco,
    unsigned int seed
);

int contarFolhasArvore(int numVertices, const vector<int> &grauArvore);

void registrarResultadoCSV(const string &caminhoCSV, const RegistroCSV &reg);

#endif // HEURISTICAS_H