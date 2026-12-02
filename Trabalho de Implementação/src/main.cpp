#include <iostream>
#include <fstream>
#include <string>

#include "../headers/graph.h"
#include "../headers/data.h"

using namespace std;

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
    
    return 0;
}