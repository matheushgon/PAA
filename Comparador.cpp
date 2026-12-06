#define SEM_MAIN // desliga o main
#include "Backtracking.cpp"
#include "BranchAndBound.cpp"
#include "Entrada.cpp"

int main()
{
    int n, capacidade;
    vector<int> pesos, valores;
    string erro;
    if (!ler_entrada(cin, n, capacidade, pesos, valores, erro))
    {
        cerr << "Entrada invalida: " << erro << "\n";
        return 1;
    }

    vector<int> x_bt, x_bb;

    long long lucro_bt = resolver_backtracking(n, capacidade, pesos, valores, x_bt);
    cout << "\n";
    long long lucro_bb = resolver_branch_and_bound(n, capacidade, pesos, valores, x_bb);

    cout << "\n=== Comparacao ===\n";
    cout << "Mesmo faturamento maximo: " << (lucro_bt == lucro_bb ? "SIM" : "NAO") << "\n";
    cout << "Mesmo vetor x: " << (x_bt == x_bb ? "SIM" : "NAO (pode haver mais de uma solucao otima)") << "\n";
    return 0;
}
