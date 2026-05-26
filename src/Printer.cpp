#include "Printer.hpp"
#include <iostream>
#include <fstream>

namespace Printer {

    void header() {
        std::cout << "=================================================" << std::endl;
        std::cout << " Beta Search Engine - Avaliacao de Arvores" << std::endl;
        std::cout << "=================================================" << std::endl;
    }

    void helper() {
        std::cout << "\nComo rodar o Menu Principal: ./bin/benchmark_arvores" << std::endl;
        std::cout << "Como rodar o Benchmark customizado: ./bin/benchmark_arvores <N1> <N2> ..." << std::endl;
        std::cout << "Modo Visualizador Expresso: ./bin/benchmark_arvores --insert 50 30 70 20 40 60 80" << std::endl;
        std::cout << "  -> Este modo insere os valores dados e gera instantaneamente ficheiros .dot para visualizacao." << std::endl;
        std::cout << "\nComandos uteis via Makefile:" << std::endl;
        std::cout << "  make all   : Compila o projeto e gera o executavel em bin/" << std::endl;
        std::cout << "  make test  : Roda o executavel com uma carga de testes massiva" << std::endl;
        std::cout << "\n";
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
