#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>
#include <fstream>

using namespace std;

inline vector<string> lerArquivo(const string &caminho)
{
    ifstream arquivo(caminho);
    if (!arquivo.is_open())
        throw runtime_error("Nao foi possivel abrir o arquivo: " + caminho);

    vector<string> linhas;
    string linha;
    while (getline(arquivo, linha))
        linhas.push_back(linha);

    arquivo.close();
    return linhas;
}

#endif