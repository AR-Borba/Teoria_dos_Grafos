#include "../headers/verificador.h"
#include <map>
#include <queue>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// Evita conflito de nomes caso outro arquivo tenha funcao com o mesmo nome
namespace {

pair<string, string> normalizarAresta(const string &u, const string &v)
 {
    if (u <= v) {
        return {u, v};
    }
    return {v, u};
}

} 

ResultadoVerificacao verificarSolucao(
    Graph &grafo,
    const vector<pair<string, string>> &arestasSolucao,
    int folhasReportadas
) {
    ResultadoVerificacao res;
    int n = grafo.numVertices();

    if (n <= 0) 
    {
        res.valida = arestasSolucao.empty();
        res.numFolhasCalculado = 0;
        res.motivo = res.valida ? "Grafo vazio sem arestas." : "Grafo vazio nao pode ter arestas.";
        if (folhasReportadas >= 0) {
            res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
        }
        return res;
    }

    if (n == 1) 
    {
        res.valida = arestasSolucao.empty();
        res.numFolhasCalculado = res.valida ? 1 : 0;
        res.motivo = res.valida ? "Solucao valida (grafo com 1 vertice)." : "Grafo com 1 vertice nao pode ter arestas.";
        if (folhasReportadas >= 0) {
            res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
        }
        return res;
    }

    // Arvore geradora com |V| vertices tem exatamente |V| - 1 arestas
    if (static_cast<int>(arestasSolucao.size()) != n - 1) 
    {
        res.valida = false;
        res.numFolhasCalculado = 0;
        res.motivo = "Numero de arestas invalido para uma arvore geradora. Esperado: " +
                     to_string(n - 1) + ", obtido: " + to_string(arestasSolucao.size()) + ".";
        if (folhasReportadas >= 0) {
            res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
        }
        return res;
    }

    vector<Node *> nos = grafo.getNodes();
    map<string, int> idxPorId;
    for (int i = 0; i < n; ++i) {
        idxPorId[nos[i]->getId()] = i;
    }

    // Estrutura auxiliar propria do verificador
    vector<vector<int>> adjSolucao(n);
    vector<int> grauSolucao(n, 0);
    set<pair<string, string>> arestasVistas;

    for (const auto &aresta : arestasSolucao) 
    {
        const string &u = aresta.first;
        const string &v = aresta.second;

        if (!grafo.hasNode(u) || !grafo.hasNode(v)) {
            res.valida = false;
            res.numFolhasCalculado = 0;
            res.motivo = "Aresta (" + u + ", " + v + ") contem vertice inexistente no grafo.";
            if (folhasReportadas >= 0) {
                res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
            }
            return res;
        }

        if (u == v) {
            res.valida = false;
            res.numFolhasCalculado = 0;
            res.motivo = "Laco encontrado na aresta (" + u + ", " + v + ").";
            if (folhasReportadas >= 0) {
                res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
            }
            return res;
        }

        if (!grafo.hasEdge(u, v)) {
            res.valida = false;
            res.numFolhasCalculado = 0;
            res.motivo = "Aresta (" + u + ", " + v + ") nao existe no grafo original.";
            if (folhasReportadas >= 0) {
                res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
            }
            return res;
        }

        pair<string, string> chave = normalizarAresta(u, v);
        if (arestasVistas.count(chave) > 0) {
            res.valida = false;
            res.numFolhasCalculado = 0;
            res.motivo = "Aresta duplicada encontrada: (" + u + ", " + v + ").";
            if (folhasReportadas >= 0) {
                res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
            }
            return res;
        }
        arestasVistas.insert(chave);

        int idxU = idxPorId[u];
        int idxV = idxPorId[v];

        adjSolucao[idxU].push_back(idxV);
        adjSolucao[idxV].push_back(idxU);
        grauSolucao[idxU]++;
        grauSolucao[idxV]++;
    }

    // Verificar conectividade sobre todos os |V| vertices via BFS
    vector<bool> visitado(n, false);
    queue<int> fila;
    visitado[0] = true;
    fila.push(0);
    int alcancados = 1;

    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();

        for (int viz : adjSolucao[atual]) {
            if (!visitado[viz]) {
                visitado[viz] = true;
                alcancados++;
                fila.push(viz);
            }
        }
    }

    if (alcancados != n) 
    {
        res.valida = false;
        res.numFolhasCalculado = 0;
        res.motivo = "Solucao desconexa. Apenas " + to_string(alcancados) +
                     " de " + to_string(n) + " vertices alcancados.";
        if (folhasReportadas >= 0) {
            res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
        }
        return res;
    }

    int folhas = 0;
    for (int i = 0; i < n; ++i) {
        if (grauSolucao[i] == 1) {
            folhas++;
        }
    }

    res.valida = true;
    res.numFolhasCalculado = folhas;
    res.motivo = "Solucao valida. Numero de folhas calculado: " + to_string(folhas) + ".";

    if (folhasReportadas >= 0) 
    {
        res.bateComReportado = (folhasReportadas == res.numFolhasCalculado);
        if (!res.bateComReportado) {
            res.motivo += " Divergencia com o numero de folhas reportado: " + to_string(folhasReportadas) + ".";
        }
    }

    return res;
}