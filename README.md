# Teoria dos Grafos

Instruções para compilar e executar o projeto.

## Requisitos

- Compilador `g++` com suporte a C++14
  - **Windows:** MinGW
  - **Linux:** `g++` (pacote `build-essential`)

Todos os comandos abaixo devem ser executados a partir da raiz do projeto.

---

## Windows

### Compilar

Crie a pasta de saída, se ela não existir, e compile:

```powershell
if (-not (Test-Path output)) { mkdir output }

g++ -std=c++14 -O2 -o output\main.exe "Trabalho de Implementação\src\main.cpp" "Trabalho de Implementação\src\graph.cpp" "Trabalho de Implementação\src\heuristicas.cpp" "Trabalho de Implementação\src\verificador.cpp"  
```

### Executar

```powershell
.\output\main.exe dados_antigos.csv
```

---

## Linux

### Compilar

```bash
mkdir -p output

g++ -std=c++14 -O2 -o output/main \
    "Trabalho de Implementação/src/main.cpp" \
    "Trabalho de Implementação/src/graph.cpp" \
    "Trabalho de Implementação/src/heuristicas.cpp" \
    "Trabalho de Implementação/src/verificador.cpp"
```

### Executar

```bash
./output/main dados_antigos.csv
```

---

## Arquivo de entrada

O caminho da instância é passado como argumento. Se for omitido, o programa procura `dados.csv` no diretório atual.

Formato do arquivo:

```
6 4

nome_no_1
nome_no_2
...
nome_no_6

nome_no_1    nome_no_2
nome_no_1    nome_no_4
...
```

- Primeira linha: quantidade de nós e quantidade de arestas.
- Em seguida: os identificadores dos nós, um por linha.
- Depois: as arestas, como pares de identificadores.

Linhas em branco são ignoradas e o separador entre os nós de uma aresta pode ser espaço ou tabulação.
