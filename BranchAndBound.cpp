#include <algorithm>
#include <chrono>
#include <iostream>
#include <queue>
#include <vector>

#include "Entrada.hpp"

using namespace std;

struct Caixa
{
    int peso;
    int valor;
    int indice; // posicao original, para montar o vetor x na ordem da entrada
};

struct No
{
    int nivel;               // ultima caixa ja decidida (indice no vetor ordenado)
    long long lucro;         // valor acumulado
    long long peso;          // peso acumulado
    long long limite;        // limite superior do valor alcancavel a partir deste no
    vector<bool> escolhidas; // decisoes tomadas ate aqui (ordem ordenada)
};

struct PorLimite
{
    bool operator()(const No &a, const No &b) const { return a.limite < b.limite; }
};

// Limite superior: completa gulosamente e preenche o resto com fracao da proxima caixa.
// A divisao inteira arredonda para baixo, o que continua valido porque o otimo e inteiro.
long long calcular_limite(const No &no, const vector<Caixa> &caixas, int capacidade)
{
    if (no.peso > capacidade)
        return 0;
    long long limite = no.lucro;
    long long peso_total = no.peso;
    int j = no.nivel + 1;
    int n = caixas.size();
    while (j < n && peso_total + caixas[j].peso <= capacidade)
    {
        peso_total += caixas[j].peso;
        limite += caixas[j].valor;
        j++;
    }
    // peso_total e long long, entao o produto abaixo e calculado em long long (sem overflow)
    if (j < n)
        limite += (capacidade - peso_total) * caixas[j].valor / caixas[j].peso;
    return limite;
}

// Resolve e imprime no formato de comparacao. Retorna o faturamento maximo
// e preenche x_saida com a solucao (na ordem da entrada).
long long resolver_branch_and_bound(int n, int capacidade,
                                    const vector<int> &pesos, const vector<int> &valores,
                                    vector<int> &x_saida)
{
    vector<Caixa> caixas(n);
    for (int i = 0; i < n; i++)
    {
        caixas[i].peso = pesos[i];
        caixas[i].valor = valores[i];
        caixas[i].indice = i;
    }

    auto inicio = chrono::steady_clock::now();

    // Ordena por razao valor/peso decrescente (multiplicacao cruzada evita divisao).
    // 1LL forca o produto em long long: valor * peso pode passar de 2^31.
    sort(caixas.begin(), caixas.end(), [](const Caixa &a, const Caixa &b)
         { return 1LL * a.valor * b.peso > 1LL * b.valor * a.peso; });

    long long melhor_lucro = 0;
    vector<bool> melhores_escolhidas(n, false);
    int nos_explorados = 0;

    priority_queue<No, vector<No>, PorLimite> fila;
    No raiz{-1, 0, 0, 0, vector<bool>(n, false)};
    raiz.limite = calcular_limite(raiz, caixas, capacidade);
    fila.push(raiz);

    while (!fila.empty())
    {
        No atual = fila.top();
        fila.pop();
        nos_explorados++;

        // Poda: o melhor pode ter melhorado depois que este no entrou na fila.
        if (atual.limite <= melhor_lucro)
            continue;
        if (atual.nivel == n - 1)
            continue;

        int proxima = atual.nivel + 1;

        // Filho 1: leva a caixa 'proxima'
        No com = atual;
        com.nivel = proxima;
        com.peso += caixas[proxima].peso;
        com.lucro += caixas[proxima].valor;
        com.escolhidas[proxima] = true;
        if (com.peso <= capacidade)
        { // poda de viabilidade
            if (com.lucro > melhor_lucro)
            {
                melhor_lucro = com.lucro;
                melhores_escolhidas = com.escolhidas;
            }
            com.limite = calcular_limite(com, caixas, capacidade);
            if (com.limite > melhor_lucro)
                fila.push(com);
        }

        // Filho 2: deixa a caixa 'proxima' no galpao
        No sem = atual;
        sem.nivel = proxima;
        sem.limite = calcular_limite(sem, caixas, capacidade);
        if (sem.limite > melhor_lucro)
            fila.push(sem);
    }

    auto fim = chrono::steady_clock::now();
    double tempo_ms = chrono::duration<double, milli>(fim - inicio).count();

    // Monta x na ordem original da entrada
    vector<int> x(n, 0);
    long long peso_usado = 0;
    for (int i = 0; i < n; i++)
        if (melhores_escolhidas[i])
        {
            x[caixas[i].indice] = 1;
            peso_usado += caixas[i].peso;
        }

    cout << "Branch-and-Bound\n";
    cout << "Faturamento maximo: " << melhor_lucro << "\n";
    cout << "Peso utilizado: " << peso_usado << " / " << capacidade << "\n";
    cout << "x = (";
    for (int i = 0; i < n; i++)
        cout << x[i] << (i + 1 < n ? ", " : "");
    cout << ")\n";
    cout << "Nos explorados: " << nos_explorados << "\n";
    cout << "Tempo: " << tempo_ms << " ms\n";

    x_saida = x;
    return melhor_lucro;
}

// Main proprio: so e compilado quando este arquivo roda sozinho
#ifndef SEM_MAIN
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

    vector<int> x;
    resolver_branch_and_bound(n, capacidade, pesos, valores, x);
    return 0;
}
#endif
