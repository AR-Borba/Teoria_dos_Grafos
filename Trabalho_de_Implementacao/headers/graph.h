#ifndef GRAPH_H
#define GRAPH_H
#include <vector>
#include <map>
#include "node.h"
#include "edge.h"
using namespace std;

class Graph {
private:
    vector<Node *> nodes;
    vector<Edge *> edges;
    vector<vector<Node *>> adj; // lista de adjacencia
    map<string, int> nodeIndex; // mapeamento dos indices dos nos

    int indexOf(const string &id) const;

public:
    Graph();
    ~Graph();
    Graph(const Graph &) = delete;
    Graph &operator=(const Graph &) = delete;

    const vector<Node *>& getNodes() const;
    const vector<Edge *>& getEdges() const;

    bool hasNode(const string &id) const;
    bool hasEdge(const string &idA, const string &idB) const;

    bool addNode(Node no);
    bool addEdge(const Node &a, const Node &b);
    bool addEdge(const string &idA, const string &idB);

    bool conected(const Node *a, const Node *b) const;

    int numVertices() const;
    int numArestas() const;

    const vector<Node *>& getVizinhos(const string &id) const;
};
#endif