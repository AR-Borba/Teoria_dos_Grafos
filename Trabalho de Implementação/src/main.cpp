#include <iostream>
#include <fstream>
#include <string>
#include <chrono>

#include "../headers/graph.h"
#include "../headers/data.h"
#include "../headers/heuristicas.h"

using namespace std;

unsigned int gerarRndSeed(){
    auto ms = chrono::duration_cast<chrono::milliseconds>(
        chrono::system_clock::now().time_since_epoch()).count();
    return static_cast<unsigned int>(ms);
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
    SolucaoMLST rand = algoritmoGulosoRandomizado(g, 0.3, 100, seed);

    vector<double> alphas = {0.1, 0.2, 0.3, 0.4, 0.5};
    SolucaoMLST reativo = algoritmoGulosoRandomizadoReativo(g, alphas, 100, 10, seed);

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