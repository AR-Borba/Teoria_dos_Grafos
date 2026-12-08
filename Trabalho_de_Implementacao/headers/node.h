#ifndef NODE_H
#define NODE_H
#include <string>
using namespace std;

//implementação simples de uma classe nó que pode ter qualquer identificação
class Node
{
private:
    string id;
    
public:
    Node(){this->id = "";};
    Node(string id){this->id = id;};
    ~Node(){};

    string getId() const {return this->id;}; //apenas getter pois não faz sentido mudar um vértice 
    bool operator==(const Node& outro) const { return this->id == outro.id; }; //comparação de igualdade entre nós
};

#endif