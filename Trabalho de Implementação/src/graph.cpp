#include "../headers/graph.h"

static const vector<Node *> vazio;

Graph::Graph() {}

Graph::~Graph()
{
    for (Node *node : nodes)
        delete node;

    for (Edge *edge : edges)
        delete edge;
}

int Graph::indexOf(const string &id) const
{
    map<string, int>::const_iterator it = nodeIndex.find(id);
    return (it == nodeIndex.end()) ? -1 : it->second;
}

vector<Node *> Graph::getNodes() { return nodes; }
vector<Edge *> Graph::getEdges() { return edges; }

bool Graph::hasNode(const string &id) const
{
    return indexOf(id) != -1;
}

bool Graph::hasEdge(const string &idA, const string &idB) const
{
    int a = indexOf(idA);
    int b = indexOf(idB);

    if (a == -1 || b == -1)
        return false;

    for (Node *v : adj[a])
        if (v->getId() == idB)
            return true;

    return false;
}

bool Graph::addNode(Node no)
{
    string id = no.getId();

    if (id == "" || hasNode(id))
        return false;

    nodes.push_back(new Node(no));
    adj.push_back(vector<Node *>());
    nodeIndex[id] = (int)nodes.size() - 1;

    return true;
}

bool Graph::addEdge(const string &idA, const string &idB)
{
    int a = indexOf(idA);
    int b = indexOf(idB);

    if (a == -1 || b == -1)   // nó inexistente
        return false;

    if (a == b)               // laço
        return false;

    if (hasEdge(idA, idB))    // aresta repetida
        return false;

    edges.push_back(new Edge(*nodes[a], *nodes[b]));
    adj[a].push_back(nodes[b]);
    adj[b].push_back(nodes[a]);

    return true;
}

bool Graph::addEdge(const Node &a, const Node &b)
{
    return addEdge(a.getId(), b.getId());
}

bool Graph::conected(Node *a, Node *b)
{
    return hasEdge(a->getId(), b->getId());
}

int Graph::numVertices() { return (int)nodes.size(); }
int Graph::numArestas()  { return (int)edges.size(); }

const vector<Node *>& Graph::getVizinhos(const string &id) const
{
    int i = indexOf(id);

    if (i == -1)
        return vazio;

    return adj[i];
}
