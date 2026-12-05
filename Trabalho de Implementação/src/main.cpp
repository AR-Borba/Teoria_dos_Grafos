#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <utility>
#include <chrono>

#include "../headers/graph.h"
#include "../headers/data.h"
#include "../headers/heuristicas.h"
#include "../headers/verificador.h"

using namespace std;

unsigned int gerarRndSeed(){
    auto ms = chrono::duration_cast<chrono::milliseconds>(
        chrono::system_clock::now().time_since_epoch()).count();
    return static_cast<unsigned int>(ms);
}

void imprimirVerificacao(const string &rotulo, const ResultadoVerificacao &res) {
    cout << "[" << rotulo << "] "
         << "valida=" << (res.valida ? "true" : "false")
         << " | folhasCalc=" << res.numFolhasCalculado
         << " | bateComReportado=" << (res.bateComReportado ? "true" : "false")
         << " | motivo: " << res.motivo << endl;
}

int main(int argc, char *argv[])
{
    string caminho = (argc>1)? argv[1] : "dados.csv";

    Graph g;
    carregar(caminho, g);

    cout << "Vertices: " << g.numVertices() << endl;
    cout << "Arestas: " << g.numArestas() << endl;

    for(Node *no : g.getNodes()){
        cout << no->getId() << "->";
        for(Node *v : g.getVizinhos(no->getId()))
            cout << v->getId() << " ";
        cout << endl;
    }

    unsigned int seed = gerarRndSeed();
    cout << "Seed: " << seed << endl;

    SolucaoMLST guloso = algoritmoGuloso(g);
    ResultadoVerificacao verifGuloso = verificarSolucao(g, guloso.arestasArvore, guloso.numFolhas);
    cout << "Guloso -> folhas: " << guloso.numFolhas << endl;
    imprimirVerificacao("Guloso", verifGuloso);

    SolucaoMLST rand = algoritmoGulosoRandomizado(g, 0.3, 100, seed);
    ResultadoVerificacao verifRand = verificarSolucao(g, rand.arestasArvore, rand.numFolhas);
    cout << "Guloso Randomizado -> melhor: " << rand.numFolhas << ", media: " << rand.mediaSolucoes << endl;
    imprimirVerificacao("Guloso Randomizado", verifRand);

    vector<double> alphas = {0.1, 0.2, 0.3, 0.4, 0.5};
    SolucaoMLST reativo = algoritmoGulosoRandomizadoReativo(g, alphas, 100, 10, seed);
    ResultadoVerificacao verifReativo = verificarSolucao(g, reativo.arestasArvore, reativo.numFolhas);
    cout << "Guloso Reativo -> melhor: " << reativo.numFolhas << ", media: " << reativo.mediaSolucoes << endl;
    imprimirVerificacao("Guloso Reativo", verifReativo);

    // Testes manuais rapidos de casos invalidos / divergencia (especialmente util em instancia_2)
    if (g.numVertices() >= 2) {
        vector<pair<string, string>> solInvalidaPoucasArestas = {guloso.arestasArvore.front()};
        imprimirVerificacao("Teste Invalido (poucas arestas)", verificarSolucao(g, solInvalidaPoucasArestas, guloso.numFolhas));

        imprimirVerificacao("Teste Divergencia (folhas reportadas = 99)", verificarSolucao(g, guloso.arestasArvore, 99));

        vector<pair<string, string>> solArestaInexistente = guloso.arestasArvore;
        solArestaInexistente.back() = {"NO_INEXISTENTE_1", "NO_INEXISTENTE_2"};
        imprimirVerificacao("Teste Invalido (aresta inexistente)", verificarSolucao(g, solArestaInexistente, guloso.numFolhas));
    }

    RegistroCSV reg;
    reg.instancia = caminho;
    reg.algoritmo = "Guloso_randomizado";
    reg.parametros = "alpha=0.3, iter=100";
    reg.seed = to_string(seed);
    reg.melhorSolucao = rand.numFolhas;
    reg.mediaSolucoes = rand.mediaSolucoes;
    registrarResultadoCSV("resultados.csv", reg);
    
    return 0;
}