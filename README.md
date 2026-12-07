# Teoria dos Grafos

Implementação em C++ de heurísticas construtivas para o **Problema da Árvore Geradora com Máximo de Folhas (MLST — Tema A)**, acompanhada de verificador independente de soluções e automação de experimentos.

## Requisitos

- Compilador `g++` com suporte a C++17
  - **Windows:** MinGW
  - **Linux:** `g++` (pacote `build-essential`)

Todos os comandos abaixo devem ser executados a partir da raiz do projeto.

---

## Windows

### Compilar

Crie a pasta de saída, se ela não existir, e compile:

```powershell
if (-not (Test-Path output)) { mkdir output }

g++ -std=c++17 -O2 -o output\main.exe "Trabalho de Implementação\src\main.cpp" "Trabalho de Implementação\src\graph.cpp" "Trabalho de Implementação\src\heuristicas.cpp" "Trabalho de Implementação\src\verificador.cpp"
```

### Executar

```powershell
.\output\main.exe "testes_manuais\instancia_1.txt" 3
```

---

## Linux

### Compilar

```bash
mkdir -p output

g++ -std=c++17 -O2 -o output/main \
    "Trabalho de Implementação/src/main.cpp" \
    "Trabalho de Implementação/src/graph.cpp" \
    "Trabalho de Implementação/src/heuristicas.cpp" \
    "Trabalho de Implementação/src/verificador.cpp"
```

### Executar

```bash
./output/main "testes_manuais/instancia_1.txt" 3
```

Consulte também o arquivo `INSTRUCOES.txt` na raiz do repositório para detalhes completos dos parâmetros de cada algoritmo (Guloso, Randomizado, Reativo e modo de experimentos) e dos arquivos de saída gerados.

---

## Arquivo de entrada

O caminho da instância é passado como primeiro argumento (opcionalmente seguido pelo valor `Max` de referência da literatura para cálculo do desvio percentual). Se for omitido, o programa procura `dados.csv` no diretório atual.

Formato com lista explícita de vértices:

```text
4 5

A
B
C
D

A    B
B    C
C    D
D    A
A    C
```

- Primeira linha: quantidade de nós e quantidade de arestas.
- Em seguida: os identificadores dos nós, um por linha (também é aceito o formato padrão da literatura apenas com `n m` seguido diretamente dos pares de arestas).
- Depois: as arestas, como pares de identificadores.

Linhas em branco são ignoradas e o separador entre os nós de uma aresta pode ser espaço ou tabulação.