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
- Como a única poda é por peso, a árvore percorrida depende apenas dos pesos e da capacidade: o algoritmo visita todos os subconjuntos de caixas que cabem no caminhão.
- Complexidade no pior caso: **O(2ⁿ)**.

### 2. Branch-and-Bound (`BranchAndBound.cpp`)

Busca **best-first** com fila de prioridade, guiada por um limite superior.

- As caixas são ordenadas por **razão valor/peso** decrescente.
- **Limite superior:** calculado pela mochila fracionária (preenche gulosamente e completa com uma fração da próxima caixa). O valor é arredondado para baixo, o que continua válido porque o ótimo é inteiro.
- **Poda por limite:** ramos cujo limite não supera o melhor lucro atual são descartados.
- **Poda de viabilidade:** ramos que ultrapassam a capacidade são descartados.
- O nó com maior limite é sempre explorado primeiro.
- Complexidade no pior caso: também **O(2ⁿ)**, mas na prática o limite descarta a maior parte da árvore.

### Leitura da entrada (`Entrada.cpp`)

Função `ler_entrada`, usada pelos três programas. Valida a entrada e informa o erro encontrado: N ou W negativos, peso ou valor ≤ 0, valores não inteiros ou menos caixas do que o N informado.

### Comparador (`Comparador.cpp`)

Lê a entrada uma única vez, executa os dois algoritmos sobre a mesma instância e verifica se chegaram ao mesmo faturamento máximo e ao mesmo vetor `x`. Quando existe mais de uma solução ótima, os vetores podem ser diferentes mesmo com o mesmo faturamento, e o comparador avisa isso.

## Estrutura

```
.
├── Backtracking.cpp      # Abordagem 1
├── BranchAndBound.cpp    # Abordagem 2
├── Comparador.cpp        # Roda as duas e compara
├── Entrada.cpp           # Leitura e validação da entrada
├── teste.txt             # Instância de exemplo (Teste 3)
└── 2026-2-assignment-1.pdf
```

Cada `.cpp` de algoritmo tem seu próprio `main`, protegido por `#ifndef SEM_MAIN`. Por isso ele pode ser compilado sozinho ou incluído pelo comparador.

## Como compilar

Requisito: compilador com suporte a **C++17** (g++, clang++ ou MSVC).

```bash
# Comparador (recomendado)
g++ -std=c++17 -O2 Comparador.cpp -o comparador

# Cada algoritmo isolado
g++ -std=c++17 -O2 Backtracking.cpp -o backtracking
g++ -std=c++17 -O2 BranchAndBound.cpp -o branchandbound
```

Todos os `.cpp` precisam estar na mesma pasta.

## Como executar

Cole a entrada no terminal ou redirecione um arquivo:

```bash
# Linux / macOS / Git Bash / WSL
./comparador < teste.txt
```

```bat
:: Windows (Prompt de Comando)
comparador.exe < teste.txt
```

```powershell
# Windows (PowerShell)
Get-Content teste.txt | .\comparador.exe
```

> **Windows:** se o Explorer estiver ocultando as extensões, um arquivo salvo como `teste.txt` pode ter virado `teste.txt.txt`. Use `dir` para conferir o nome exato.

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
- número de nós explorados
- tempo de execução, em ms

Exemplo (Teste 1):

```
Backtracking
Faturamento maximo: 40
Peso utilizado: 10 / 10
x = (0, 1, 1)
Nos explorados: 11
Tempo: 0.0007 ms

Branch-and-Bound
Faturamento maximo: 40
Peso utilizado: 10 / 10
x = (0, 1, 1)
Nos explorados: 5
Tempo: 0.0028 ms

=== Comparacao ===
Mesmo faturamento maximo: SIM
Mesmo vetor x: SIM
```

**Contagem de nós:** no Backtracking, cada chamada recursiva conta como um nó. No Branch-and-Bound, conta cada nó retirado da fila de prioridade, inclusive os descartados pela poda no momento em que saem da fila.

## Exemplos de teste

### Teste 1: caso em que o guloso falha (3 caixas)

```
3 10 6 30 5 20 5 20
```

Pela razão valor/peso, um guloso pegaria a primeira caixa e obteria 30. O ótimo é levar as outras duas.

```
Faturamento maximo: 40
Peso utilizado: 10 / 10
x = (0, 1, 1)
```

### Teste 2: 25 caixas

```
25 300 30 19 35 51 13 14 44 16 33 47 13 42 23 12 15 37 36 14 25 15 45 37 13 46 17 24 50 50 47 13 46 47 35 13 24 12 45 18 28 36 19 44 17 46 29 45 53 21 16 47
```

```
Faturamento maximo: 529
Peso utilizado: 298 / 300
x = (0, 1, 1, 0, 1, 1, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1)
```

### Teste 3: 32 caixas (conteúdo do `teste.txt`)

```
32 380 13 15 15 33 20 57 52 29 26 48 23 48 12 47 53 20 37 50 35 56 42 33 44 38 42 27 12 11 33 39 30 34 37 43 20 45 21 25 24 11 21 30 21 18 42 42 33 42 53 45 21 38 60 36 57 43 58 33 60 47 32 33 38 20
```

```
Faturamento maximo: 627
Peso utilizado: 379 / 380
x = (1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0)
```

### Teste 4: 34 caixas (o Backtracking leva alguns segundos)

```
34 400 25 29 16 56 35 40 19 15 14 11 35 45 28 58 13 24 43 44 33 27 59 21 16 26 23 11 51 26 27 22 20 29 28 50 56 33 15 48 31 52 34 42 25 21 25 40 27 15 45 29 10 28 46 55 29 58 42 22 36 37 48 28 37 38 20 24 29 26
```

```
Faturamento maximo: 666
Peso utilizado: 400 / 400
x = (1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0)
```

## Resultados

| Teste | N  | Nós (Backtracking) | Tempo (Backtracking) | Nós (B&B) | Tempo (B&B) |
|-------|----|-------------------:|---------------------:|----------:|------------:|
| 1     | 3  | 11                 | 0,0007 ms            | 5         | 0,0028 ms   |
| 2     | 25 | 15.655.866         | 52,5 ms              | 36        | 0,019 ms    |
| 3     | 32 | 810.999.012        | 2.103 ms             | 65        | 0,024 ms    |
| 4     | 34 | 4.936.906.418      | 14.182 ms            | 119       | 0,040 ms    |

Tempos medidos em Linux com g++ 13 e `-O2`, mediana de 7 execuções (3 no Teste 4). Os tempos mudam de máquina para máquina, mas o número de nós é sempre o mesmo. Nos quatro testes, os dois algoritmos encontraram o mesmo faturamento máximo e o mesmo vetor `x`.

- **Instâncias pequenas:** o Backtracking pode ser mais rápido, porque o Branch-and-Bound tem custo fixo de ordenação, fila de prioridade e cálculo de limites.
- **Instâncias maiores:** o crescimento exponencial do Backtracking domina. Do Teste 2 para o Teste 4, nove caixas a mais multiplicaram por cerca de 300 o número de nós. O Branch-and-Bound poda quase toda a árvore e fica milhares de vezes mais rápido já com 25 caixas.
- **Limitação do Branch-and-Bound:** o desempenho depende muito da instância. Quando o valor de cada caixa é quase proporcional ao peso (por exemplo, vᵢ = wᵢ + constante), o limite da mochila fracionária fica pouco informativo e o número de nós cresce bastante, assim como o uso de memória da fila de prioridade.
