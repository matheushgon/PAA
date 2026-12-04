#include <bits/stdc++.h>

using namespace std;

struct Item
{
    int weight;
    int value;
};

struct Node
{
    int level, profit, bound, weight;
};

bool is_bigger(Item a, Item b)
{
    double r1 = (double)a.value / a.weight;
    double r2 = (double)b.value / b.weight;
    return r1 > r2;
}

int bound(Node node, int n, int max_weight, Item items_array[])
{
    if (node.weight >= max_weight)
        return 0;

    int profit_bound = node.profit;

    int j = node.level + 1;
    int total_weight = node.weight;

    while ((j < n) && (total_weight + items_array[j].weight <= max_weight))
    {
        total_weight += items_array[j].weight;
        profit_bound += items_array[j].value;
        j++;
    }

    if (j < n)
        profit_bound += (max_weight - total_weight) * items_array[j].value / items_array[j].weight;

    return profit_bound;
}

int knapsack(int max_weight, Item items_array[], int n)
{
    sort(items_array, items_array + n, is_bigger);

    queue<Node> nodes_list;
    Node u, v;

    u.level = -1;
    u.profit = u.weight = 0;
    nodes_list.push(u);

    int maxProfit = 0;
    while (!nodes_list.empty())
    {
        u = nodes_list.front();
        nodes_list.pop();

        if (u.level == -1)
            v.level = 0;

        if (u.level == n - 1)
            continue;

        v.level = u.level + 1;

        v.weight = u.weight + items_array[v.level].weight;
        v.profit = u.profit + items_array[v.level].value;

        if (v.weight <= max_weight && v.profit > maxProfit)
            maxProfit = v.profit;

        v.bound = bound(v, n, max_weight, items_array);

        if (v.bound > maxProfit)
            nodes_list.push(v);

        v.weight = u.weight;
        v.profit = u.profit;
        v.bound = bound(v, n, max_weight, items_array);
        if (v.bound > maxProfit)
            nodes_list.push(v);
    }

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

    printf("Branch & Bound: %d \n", knapsack(max_weight, items_array, n));

    return 0;
}
