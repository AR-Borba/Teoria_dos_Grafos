# Teoria dos Grafos

Implementação em C++ de heurísticas construtivas para o **Problema da Árvore Geradora com Máximo de Folhas (MLST — Tema A)**, acompanhada de verificador independente de soluções e automação de experimentos.

## Requisitos

- Compilador `g++` com suporte a C++17
  - **Windows:** MinGW
  - **Linux:** `g++` e `make` (pacote `build-essential`)

Todos os comandos abaixo devem ser executados a partir da raiz do projeto.

---

## Linux (recomendado — via Makefile)

### Compilar

```bash
make
```

Alvos disponíveis no `Makefile`:
- `make` — compila de forma incremental (gera objetos em `build/` e o executável `./mlst`).
- `make debug` — compila com símbolos de depuração e sanitizers (`AddressSanitizer` e `UBSan`).
- `make clean` — remove `build/` e `./mlst`.
- `make rebuild` — limpa e recompila do zero.

Alternativa compilando diretamente com `g++`:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -ITrabalho_de_Implementacao/headers \
    Trabalho_de_Implementacao/src/main.cpp \
    Trabalho_de_Implementacao/src/graph.cpp \
    Trabalho_de_Implementacao/src/heuristicas.cpp \
    Trabalho_de_Implementacao/src/verificador.cpp \
    -o mlst
```

### Executar

```bash
./mlst testes_manuais/instancia_1.txt 3
```

---

## Windows

### Compilar

Crie a pasta de saída, se ela não existir, e compile:

```powershell
if (-not (Test-Path output)) { mkdir output }

g++ -std=c++17 -O2 -Wall -Wextra -ITrabalho_de_Implementacao\headers -o output\main.exe Trabalho_de_Implementacao\src\main.cpp Trabalho_de_Implementacao\src\graph.cpp Trabalho_de_Implementacao\src\heuristicas.cpp Trabalho_de_Implementacao\src\verificador.cpp
```

### Executar

```powershell
.\output\main.exe testes_manuais\instancia_1.txt 3
```

---

Consulte também o arquivo `INSTRUCOES.txt` na raiz do repositório para detalhes completos da execução em Linux, parâmetros e arquivos de saída gerados.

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