#ifndef EDGE_H
#define EDGE_H
#include "node.h"
using namespace std;

//implementação da classe de arestas
class Edge
{
private: //como serão não ponderados e não direcionados podemos criar uma aresta para ambos
    Node first;
    Node second;

public:
    Edge(Node first, Node second){this->first=first; this->second = second;};
    ~Edge(){};

    const Node& getFirst() const {return first;};
    const Node& getSecond() const {return second;};

    bool connects(const Node& a, const Node& b) const {return (first==a && second==b) || (first ==b && second ==a);};
};

#endif