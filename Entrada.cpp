#pragma once

#include <iostream>
#include <string>
#include <vector>

inline bool ler_entrada(std::istream &in, int &n, int &capacidade,
                        std::vector<int> &pesos, std::vector<int> &valores,
                        std::string &erro)
{
    if (!(in >> n >> capacidade))
    {
        erro = "a primeira linha deve conter dois inteiros: N W";
        return false;
    }
    if (n < 0)
    {
        erro = "N deve ser >= 0 (lido: " + std::to_string(n) + ")";
        return false;
    }
    if (capacidade < 0)
    {
        erro = "W deve ser >= 0 (lido: " + std::to_string(capacidade) + ")";
        return false;
    }

    pesos.clear();
    valores.clear();
    for (int i = 0; i < n; i++)
    {
        int w, v;
        if (!(in >> w >> v))
        {
            if (in.eof())
                erro = "esperava " + std::to_string(n) + " caixas, mas a entrada terminou na caixa " + std::to_string(i + 1);
            else
                erro = "caixa " + std::to_string(i + 1) + ": peso e valor devem ser inteiros";
            return false;
        }
        if (w <= 0 || v <= 0)
        {
            erro = "caixa " + std::to_string(i + 1) + ": peso e valor devem ser > 0 (lido: " + std::to_string(w) + " " + std::to_string(v) + ")";
            return false;
        }
        pesos.push_back(w);
        valores.push_back(v);
    }
    return true;
}
