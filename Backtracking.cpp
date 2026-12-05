#include <bits/stdc++.h>

using namespace std;

struct Item
{
    int weight;
    int value;
};

void backtracking(int level, int profit, int weight,
                  int max_weight, Item items_array[],
                  int n, int &maxProfit,
                  vector<int> &current_solution,
                  vector<int> &best_solution)
{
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

    // Incluir o item e pode o q ja sabe
    if (weight + items_array[level].weight <= max_weight)
    {
        current_solution[level] = 1;

        backtracking(level + 1,
                     profit + items_array[level].value,
                     weight + items_array[level].weight,
                     max_weight, items_array, n,
                     maxProfit, current_solution, best_solution);
    }

    // Nao incluir o item
    current_solution[level] = 0;

    backtracking(level + 1, profit, weight,
                 max_weight, items_array, n,
                 maxProfit, current_solution, best_solution);
}

int knapsack_backtracking(int max_weight, Item items_array[],
                          int n, vector<int> &best_solution)
{
    int maxProfit = 0;

    vector<int> current_solution(n, 0); // Inicia solucao vazia
    best_solution.assign(n, 0);

    backtracking(0, 0, 0, max_weight, items_array, n,
                 maxProfit, current_solution, best_solution);

    return maxProfit;
}

int main()
{
    int max_weight = 10;

    Item items_array[] = {
        {3, 40},
        {5, 50},
        {7, 90},
        {4, 95},
        {1, 30}};

    int n = sizeof(items_array) / sizeof(items_array[0]);

    vector<int> best_solution;

    printf("Backtracking: %d\n",
           knapsack_backtracking(max_weight, items_array,
                                 n, best_solution));

    printf("Best solution: ");

    for (int i = 0; i < n; i++)
    {
        printf("%d ", best_solution[i]);
    }

    printf("\n");

    return 0;
}
