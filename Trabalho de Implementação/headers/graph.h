#ifndef GRAPH_H
#define GRAPH_H
#include <vector>
#include <map>
#include "node.h"
#include "edge.h"
using namespace std;

class Graph{
private: 
    vector<Node *> nodes;
    vector<Edge *> edges;
    vector<vector<Node *>> adj; //lista de adjacência
    map<string, int> nodeIndex; //mapemaneto dos indices dos nós

    int indexOf(const string &id) const;

public:
    Graph();
    ~Graph();
    Graph(const Graph &) = delete;
    Graph &operator=(const Graph &) = delete; //caso copiemos um grafo e os dois não se aoagarem quando liberarem memória tlgd

    vector<Node *> getNodes();
    vector<Edge *> getEdges();

    bool hasNode(const string &id) const;
    bool hasEdge(const string &idA, const string &idB) const;

    bool addNode(Node no);
    bool addEdge(const Node &a, const Node &b);
    bool addEdge(const string &idA, const string &idB);

    bool conected(Node *a, Node *b);

    int numVertices();
    int numArestas();

    const vector<Node *>& getVizinhos(const string &id) const;
};
#endif
