#ifndef VERIFICADOR_H
#define VERIFICADOR_H

#include <string>
#include <utility>
#include <vector>
#include "graph.h"

using namespace std;

struct ResultadoVerificacao {
    bool valida = false;
    int numFolhasCalculado = 0;
    bool bateComReportado = true;
    string motivo;
};

ResultadoVerificacao verificarSolucao(
    Graph &grafo,
    const vector<pair<string, string>> &arestasSolucao,
    int folhasReportadas = -1
);

#endif 