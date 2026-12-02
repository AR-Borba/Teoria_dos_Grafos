#ifndef DATA_H
#define DATA_H

#include <string>
#include <fstream>
#include <iostream>
#include "../headers/graph.h"

using namespace std;

void carregar(const string &caminho, Graph &g){
    ifstream arquivo(caminho);
    if(!arquivo.is_open()){
        cout << "Erro ao abrir o arquivo: "<< caminho << endl;
        return;
    }

    int qtdNos, qtdArestas;
    if(!(arquivo >> qtdNos >> qtdArestas)){ //leitura dos dois inteiros que devem estar no cabecalho do arquivo
        cout << "Cabecalho invalido" << endl;
        return;
    }
    for(int i=0; i<qtdNos;i++){
        string id;
        if(!(arquivo >> id)){
            cout << "Falta nos no arquivo" << endl;
            return;
        }
        if(!g.addNode(Node(id)))
        cout << "no invalido ou repetido: " << id<<endl;
    }

    for(int i=0; i<qtdArestas;i++){
        string a, b;
        if(!(arquivo >> a >> b)){
            cout << "Faltam arestas no arquivo" << endl;
            return;
        }
        if(!g.addEdge(a,b))
            cout<< "Aresta invalida: " << a << b << endl;
    }
}

#endif