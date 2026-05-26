/**
 * @file main.cpp
 * @brief Ponto de entrada (Entry point) da aplicação de testes de Árvores Balanceadas.
 * 
 * Realiza o parseamento (análise) dos argumentos de linha de comando para 
 * direcionar o usuário ao modo de execução correto.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <stdexcept>
#include "ModosExecucao.hpp"
#include "Printer.hpp"

using namespace std;

int main(int argc, char* argv[]) {
    // 1. Sem argumentos adicionais -> Abre o Menu Principal unificado
    if (argc == 1) {
        ModosExecucao::menuPrincipal();
        return 0;
    }

    string primeiroArg = argv[1];

    // 2. Tratamento de flags de ajuda (DX)
    if (primeiroArg == "-h" || primeiroArg == "--h" || primeiroArg == "--help" || primeiroArg == "-help") {
        Printer::helper();
        return 0;
    }

    // 3. Modo Visualizador Expresso (--insert ou -insert)
    if (primeiroArg == "-i" || primeiroArg == "--i" || primeiroArg == "--insert" || primeiroArg == "-insert") {
        vector<int> valores;
        for (int i = 2; i < argc; ++i) {
            try {
                valores.push_back(stoi(argv[i]));
            } catch (const invalid_argument& e) {
                cerr << "Aviso: Ignorando argumento invalido: " << argv[i] << endl;
                continue;
            } catch (const out_of_range& e) {
                cerr << "Aviso: Ignorando argumento invalido: " << argv[i] << endl;
                continue;
            }
        }
        if (!valores.empty()) {
            ModosExecucao::modoVisualizadorExpresso(valores);
        } else {
            cout << "Erro: Forneça valores numéricos após a flag de inserção.\n";
        }
        return 0;
    }

    // 4. Modo Benchmark Customizado (Argumentos numéricos puros na linha de comando)
    vector<int> tamanhos;
    for (int i = 1; i < argc; ++i) {
        try {
            int N = stoi(argv[i]);
            if (N > 0) {
                tamanhos.push_back(N);
            }
        } catch (const invalid_argument& e) {
            cerr << "Aviso: Ignorando argumento invalido: " << argv[i] << endl;
            continue;
        } catch (const out_of_range& e) {
            cerr << "Aviso: Ignorando argumento invalido: " << argv[i] << endl;
            continue;
        }
    }

    if (!tamanhos.empty()) {
        ModosExecucao::modoBenchmark(tamanhos);
    } else {
        cout << "Erro: Argumento não reconhecido ou tamanho inválido. Use -h para ver as opções.\n";
    }

    return 0;
}