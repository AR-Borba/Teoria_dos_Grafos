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

    vector<string> linhas;
    string linha;
    while (getline(arquivo, linha)) {
        bool soEspacos = true;
        for (char c : linha) {
            if (c != ' ' && c != '\t' && c != '\r') {
                soEspacos = false;
                break;
            }
        }
        if (!soEspacos) {
            linhas.push_back(linha);
        }
    }

    if (linhas.empty()) {
        cout << "Arquivo vazio" << endl;
        return false;
    }

    // -------------------------------------------------------------------------
    // CASO 1: Formato oficial do benchmark Hosseinmardi & Farvaresh
    // V: 30
    // E: 87
    // Edge_Id Vi Vj
    // e1      1  2
    // -------------------------------------------------------------------------
    if (linhas[0].rfind("V:", 0) == 0) {
        if (linhas.size() < 3) {
            cout << "Cabecalho invalido no formato V:/E:" << endl;
            return false;
        }

        int qtdNos = 0, qtdArestas = 0;
        try {
            qtdNos = stoi(linhas[0].substr(2));
            qtdArestas = stoi(linhas[1].substr(2));
        } catch (...) {
            cout << "Erro ao ler V: ou E:" << endl;
            return false;
        }

        if (qtdNos <= 0 || qtdArestas < 0) {
            cout << "Cabecalho invalido" << endl;
            return false;
        }

        size_t pos = 2;
        if (pos < linhas.size() && linhas[pos].find("Edge_Id") != string::npos) {
            pos++; // pula a linha "Edge_Id Vi Vj"
        }

        vector<pair<string, string>> paresLidos;
        paresLidos.reserve(qtdArestas);
        bool usaUmBase = true;
        bool algumZero = false;

        for (int i = 0; i < qtdArestas; i++) {
            if (pos >= linhas.size()) {
                cout << "Faltam arestas no arquivo" << endl;
                return false;
            }
            istringstream iss(linhas[pos++]);
            string edgeId, a, b;
            if (!(iss >> edgeId >> a >> b)) {
                cout << "Linha de aresta invalida: " << linhas[pos - 1] << endl;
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

    // -------------------------------------------------------------------------
    // CASO 2: Formatos originais (<qtdNos> <qtdArestas> na primeira linha)
    // -------------------------------------------------------------------------
    int qtdNos = 0, qtdArestas = 0;
    {
        istringstream cab(linhas[0]);
        if (!(cab >> qtdNos >> qtdArestas) || qtdNos <= 0 || qtdArestas < 0) {
            cout << "Cabecalho invalido" << endl;
            return false;
        }
    }

    vector<string> linhasRestantes(linhas.begin() + 1, linhas.end());
    if (linhasRestantes.empty()) {
        cout << "Arquivo sem dados de nos ou arestas" << endl;
        return false;
    }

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