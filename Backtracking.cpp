#include <chrono>
#include <iostream>
#include <vector>

#include "Entrada.cpp"

using namespace std;

struct Item
{
    int weight;
    int value;
};

void backtracking(int level, long long profit, long long weight,
                  int max_weight, Item items_array[],
                  int n, long long &maxProfit,
                  vector<int> &current_solution,
                  vector<int> &best_solution,
                  long long &nos_explorados)
{
    nos_explorados++; // cada chamada e um no visitado da arvore

    // Caso base
    if (level == n)
    {
        if (profit > maxProfit)
        {
            maxProfit = profit;
            best_solution = current_solution;
        }

        return;
    }

    // Incluir o item (poda de viabilidade: so entra se couber)
    if (weight + items_array[level].weight <= max_weight)
    {
        current_solution[level] = 1;

        backtracking(level + 1,
                     profit + items_array[level].value,
                     weight + items_array[level].weight,
                     max_weight, items_array, n,
                     maxProfit, current_solution, best_solution,
                     nos_explorados);
    }

    // Nao incluir o item
    current_solution[level] = 0;

    backtracking(level + 1, profit, weight,
                 max_weight, items_array, n,
                 maxProfit, current_solution, best_solution,
                 nos_explorados);
}

long long knapsack_backtracking(int max_weight, Item items_array[],
                                int n, vector<int> &best_solution,
                                long long &nos_explorados)
{
    long long maxProfit = 0;
    nos_explorados = 0;

    vector<int> current_solution(n, 0); // Inicia solucao vazia
    best_solution.assign(n, 0);

    backtracking(0, 0, 0, max_weight, items_array, n,
                 maxProfit, current_solution, best_solution,
                 nos_explorados);

    return maxProfit;
}

// Resolve e imprime no formato de comparacao. Retorna o faturamento maximo
// e preenche x com a solucao (na ordem da entrada).
long long resolver_backtracking(int n, int max_weight,
                                const vector<int> &pesos, const vector<int> &valores,
                                vector<int> &x)
{
    vector<Item> items(n);
    for (int i = 0; i < n; i++)
    {
        items[i].weight = pesos[i];
        items[i].value = valores[i];
    }

    vector<int> best_solution;
    long long nos_explorados = 0;

    auto inicio = chrono::steady_clock::now();

    long long melhor_lucro = knapsack_backtracking(max_weight, items.data(),
                                                   n, best_solution, nos_explorados);

    auto fim = chrono::steady_clock::now();
    double tempo_ms = chrono::duration<double, milli>(fim - inicio).count();

    long long peso_usado = 0;
    for (int i = 0; i < n; i++)
        if (best_solution[i])
            peso_usado += items[i].weight;

    cout << "Backtracking\n";
    cout << "Faturamento maximo: " << melhor_lucro << "\n";
    cout << "Peso utilizado: " << peso_usado << " / " << max_weight << "\n";
    cout << "x = (";
    for (int i = 0; i < n; i++)
        cout << best_solution[i] << (i + 1 < n ? ", " : "");
    cout << ")\n";
    cout << "Nos explorados: " << nos_explorados << "\n";
    cout << "Tempo: " << tempo_ms << " ms\n";

    x = best_solution;
    return melhor_lucro;
}

// Main proprio: so e compilado quando este arquivo roda sozinho
#ifndef SEM_MAIN
int main()
{
    int n, max_weight;
    vector<int> pesos, valores;
    string erro;
    if (!ler_entrada(cin, n, max_weight, pesos, valores, erro))
    {
        cerr << "Entrada invalida: " << erro << "\n";
        return 1;
    }

    vector<int> x;
    resolver_backtracking(n, max_weight, pesos, valores, x);
    return 0;
}
#endif
