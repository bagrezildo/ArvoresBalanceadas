/**
 * @file Printer.cpp
 * @brief Implementação das funções auxiliares de interface e exportação de CSV.
 * 
 * Centraliza as impressões formatadas para o terminal e a manipulação 
 * de arquivos para os resultados do benchmark.
 */

#include "Printer.hpp"
#include <iostream>
#include <fstream>

namespace Printer {

    void header() {
        std::cout << "=================================================\n";
        std::cout << " Beta Search Engine - Avaliacao de Arvores\n";
        std::cout << "=================================================" << std::endl;
    }

    void helper() {
        std::cout << "\nComo rodar o Menu Principal: ./bin/benchmark_arvores\n";
        std::cout << "Como rodar o Benchmark customizado: ./bin/benchmark_arvores <N1> <N2> ...\n";
        std::cout << "Modo Visualizador Expresso: ./bin/benchmark_arvores --insert 50 30 70 20 40 60 80\n";
        std::cout << "  -> Este modo insere os valores dados e gera instantaneamente ficheiros .dot para visualizacao.\n";
        std::cout << "\nComandos uteis via Makefile:\n";
        std::cout << "  make all   : Compila o projeto e gera o executavel em bin/\n";
        std::cout << "  make test  : Roda o executavel com uma carga de testes massiva" << std::endl;
    }

    void ExportarParaCSV(const std::vector<Resultado>& resultados, const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Erro ao abrir arquivo CSV para escrita." << std::endl;
            return;
        }
        
        // Cabeçalho atualizado com desvio_padrao
        file << "nome_algoritmo,tipo_operacao,N,tempo_medio_ns,desvio_padrao\n";
        
        for (const auto& res : resultados) {
            file << res.algoritmo << ","
                 << res.tipo << ","
                 << res.tamanho_n << ","
                 << res.tempo_medio_ns << ","
                 << res.desvio_padrao << "\n";
        }
        file.close();
    }

}
