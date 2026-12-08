#ifndef DATA_H
#define DATA_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include "../headers/graph.h"

using namespace std;

inline bool carregar(const string &caminho, Graph &g) {
    ifstream arquivo(caminho);
    if (!arquivo.is_open()) {
        cout << "Erro ao abrir o arquivo: " << caminho << endl;
        return false;
    }

    int qtdNos = 0, qtdArestas = 0;
    if (!(arquivo >> qtdNos >> qtdArestas) || qtdNos <= 0 || qtdArestas < 0) {
        cout << "Cabecalho invalido" << endl;
        return false;
    }

    string linha;
    getline(arquivo, linha); // consome o resto da linha do cabecalho

    vector<string> linhasRestantes;
    while (getline(arquivo, linha)) {
        // ignora linhas vazias ou espacos puros
        bool soEspacos = true;
        for (char c : linha) {
            if (c != ' ' && c != '\t' && c != '\r') {
                soEspacos = false;
                break;
            }
        }
        if (!soEspacos) {
            linhasRestantes.push_back(linha);
        }
    }

    if (linhasRestantes.empty()) {
        cout << "Arquivo sem dados de nos ou arestas" << endl;
        return false;
    }

    // Verifica se ha lista explicita de 'qtdNos' nos antes das arestas
    // Formato atual: qtdNos linhas com 1 token (id) seguidas de qtdArestas linhas com 2 tokens (a b)
    bool temListaNosExplicita = false;
    if (static_cast<int>(linhasRestantes.size()) >= qtdNos + qtdArestas) {
        temListaNosExplicita = true;
        for (int i = 0; i < qtdNos; i++) {
            istringstream iss(linhasRestantes[i]);
            string tok1, tok2;
            if (!(iss >> tok1) || (iss >> tok2)) {
                temListaNosExplicita = false;
                break;
            }
        }
    }

    size_t pos = 0;

    if (temListaNosExplicita) {
        for (int i = 0; i < qtdNos; i++) {
            istringstream iss(linhasRestantes[pos++]);
            string id;
            if (!(iss >> id) || !g.addNode(Node(id))) {
                cout << "No invalido ou repetido: " << id << endl;
                return false;
            }
        }
    } else {
        // Formato sem lista explicita de nos: cria vertices 0..qtdNos-1 (ou 1..qtdNos se detectar 1-based)
        vector<pair<string, string>> paresLidos;
        paresLidos.reserve(qtdArestas);
        bool usaUmBase = true;
        bool algumZero = false;

        for (int i = 0; i < qtdArestas; i++) {
            if (pos >= linhasRestantes.size()) {
                cout << "Faltam arestas no arquivo" << endl;
                return false;
            }
            istringstream iss(linhasRestantes[pos++]);
            string a, b;
            if (!(iss >> a >> b)) {
                cout << "Faltam arestas no arquivo" << endl;
                return false;
            }
            paresLidos.push_back({a, b});
            if (a == "0" || b == "0") algumZero = true;
            try {
                int ia = stoi(a);
                int ib = stoi(b);
                if (ia < 1 || ia > qtdNos || ib < 1 || ib > qtdNos) {
                    usaUmBase = false;
                }
            } catch (...) {
                usaUmBase = false;
            }
        }

        int inicioIdx = (!algumZero && usaUmBase) ? 1 : 0;
        for (int i = 0; i < qtdNos; i++) {
            string id = to_string(inicioIdx + i);
            if (!g.addNode(Node(id))) {
                cout << "No invalido ou repetido: " << id << endl;
                return false;
            }
        }

        for (const auto &par : paresLidos) {
            if (!g.addEdge(par.first, par.second)) {
                cout << "Aresta invalida: " << par.first << " " << par.second << endl;
                return false;
            }
        }

        return true;
    }

    for (int i = 0; i < qtdArestas; i++) {
        if (pos >= linhasRestantes.size()) {
            cout << "Faltam arestas no arquivo" << endl;
            return false;
        }
        istringstream iss(linhasRestantes[pos++]);
        string a, b;
        if (!(iss >> a >> b)) {
            cout << "Faltam arestas no arquivo" << endl;
            return false;
        }
        if (!g.addEdge(a, b)) {
            cout << "Aresta invalida: " << a << " " << b << endl;
            return false;
        }
    }

    return true;
}

#endif