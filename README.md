# Problema da Mochila 0/1: Backtracking vs. Branch-and-Bound

Trabalho da disciplina **Projeto e Análise de Algoritmos**, PUC Minas, 2026/2.

O projeto implementa e compara duas abordagens exatas para o problema da Mochila 0/1, em C++17.

## O problema

Uma transportadora precisa carregar um caminhão baú com capacidade máxima de **W** kg. Há **N** caixas no galpão, e cada caixa *i* tem:

- um **peso** wᵢ (kg)
- um **valor de frete** vᵢ (R$)

Cada caixa é transportada inteira ou fica no galpão. O objetivo é encontrar o vetor binário **x = (x₁, …, x_N)** que:

```
maximiza   Σ vᵢ·xᵢ
sujeito a  Σ wᵢ·xᵢ ≤ W,   xᵢ ∈ {0, 1}
```

## Abordagens

### 1. Backtracking (`Backtracking.cpp`)

Busca em profundidade (DFS) que, para cada caixa, explora dois ramos: **levar** ou **não levar**.

- **Poda de viabilidade:** o ramo "levar" só é explorado se a caixa ainda couber no caminhão.
- Ao chegar ao fim da árvore (todas as caixas decididas), compara o lucro com o melhor encontrado até então.
- Complexidade no pior caso: **O(2ⁿ)**.

### 2. Branch-and-Bound (`BranchAndBound.cpp`)

Busca **best-first** com fila de prioridade, guiada por um limite superior.

- As caixas são ordenadas por **razão valor/peso** decrescente.
- **Limite superior:** calculado pela mochila fracionária (preenche gulosamente e completa com uma fração da próxima caixa).
- **Poda por limite:** ramos cujo limite não supera o melhor lucro atual são descartados.
- **Poda de viabilidade:** ramos que ultrapassam a capacidade são descartados.
- O nó com maior limite é sempre explorado primeiro.

### Comparador (`Comparador.cpp`)

Lê a entrada uma única vez, executa os dois algoritmos sobre a mesma instância e verifica se chegaram ao mesmo faturamento máximo e ao mesmo vetor `x`.

## Estrutura

```
.
├── Backtracking.cpp      # Abordagem 1
├── BranchAndBound.cpp    # Abordagem 2
├── Comparador.cpp        # Roda as duas e compara
└── 2026-2-assignment-1.pdf
```

Cada `.cpp` de algoritmo tem seu próprio `main`, protegido por `#ifndef SEM_MAIN`. Por isso ele pode ser compilado sozinho ou incluído pelo comparador.

## Como compilar e executar

Requisito: compilador com suporte a **C++17** (g++, clang++ ou MSVC).

```bash
# Comparador (recomendado)
g++ -std=c++17 -O2 Comparador.cpp -o comparador

# Cada algoritmo isolado
g++ -std=c++17 -O2 Backtracking.cpp -o backtracking
g++ -std=c++17 -O2 BranchAndBound.cpp -o branchandbound
```

Os arquivos `Backtracking.cpp` e `BranchAndBound.cpp` precisam estar na mesma pasta do `Comparador.cpp`.

Para executar, cole a entrada no terminal ou redirecione um arquivo:

```bash
# Linux / macOS / Git Bash
./comparador < teste.txt

# Windows (PowerShell)
Get-Content teste.txt | .\comparador.exe
```

## Formato da entrada

```
N W
w1 v1
w2 v2
...
wN vN
```

A primeira linha tem o número de caixas e a capacidade. Depois vem uma linha por caixa, com peso e valor. Como a leitura é separada por espaços, tudo pode estar em uma única linha.

## Formato da saída

Para cada algoritmo, o programa imprime:

- faturamento máximo
- peso utilizado / capacidade
- vetor de decisão `x`, na ordem da entrada
- número de nós explorados (apenas no Branch-and-Bound)
- tempo de execução, em ms

## Exemplos de teste

### Teste 1: caso em que o guloso falha

```
3 10 6 30 5 20 5 20
```

Pela razão valor/peso, um guloso pegaria a primeira caixa e obteria 30. O ótimo é levar as outras duas.

```
Faturamento maximo: 40
Peso utilizado: 10 / 10
x = (0, 1, 1)
```

### Teste 2: comparação de desempenho (25 caixas)

```
25 300 30 19 35 51 13 14 44 16 33 47 13 42 23 12 15 37 36 14 25 15 45 37 13 46 17 24 50 50 47 13 46 47 35 13 24 12 45 18 28 36 19 44 17 46 29 45 53 21 16 47
```

```
Faturamento maximo: 529
Peso utilizado: 298 / 300
x = (0, 1, 1, 0, 1, 1, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1)
```

## Resultados

| Teste | N | Backtracking | Branch-and-Bound | Nós (B&B) |
|-------|---|--------------|------------------|-----------|
| 1     | 3  | 0,003 ms  | 0,0165 ms | 5  |
| 2     | 25 | 59,34 ms  | 0,164 ms  | 36 |

Os tempos dependem da máquina. Os dois algoritmos encontraram a mesma solução ótima nos dois testes.

- **Instâncias pequenas:** o Backtracking pode ser mais rápido, porque o Branch-and-Bound tem custo fixo de ordenação, fila de prioridade e cálculo de limites.
- **Instâncias maiores:** o crescimento exponencial do Backtracking domina. O Branch-and-Bound poda a maior parte da árvore e fica centenas de vezes mais rápido.
