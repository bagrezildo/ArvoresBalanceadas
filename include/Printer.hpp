#ifndef PRINTER_HPP
#define PRINTER_HPP

/**
 * @file Printer.hpp
 * @brief Declaração de estruturas e funções utilitárias para impressão e exportação de dados.
 */

#include <string>
#include <vector>

/**
 * @namespace Printer
 * @brief Agrupa as funções responsáveis por formatar saídas no console e exportar resultados.
 */
namespace Printer {
    /**
     * @struct Resultado
     * @brief Armazena os dados estatísticos do desempenho de uma operação.
     */
    struct Resultado {
        std::string algoritmo;    ///< Nome da árvore utilizada (AVL ou Rubro-Negra).
        std::string tipo;         ///< Tipo de operação (Inserção, Remoção ou Busca).
        int tamanho_n;            ///< Quantidade de elementos na árvore durante o teste.
        double tempo_medio_ns;    ///< Tempo médio gasto, em nanosegundos.
        double desvio_padrao;     ///< Desvio padrão do tempo coletado.
    };

    /**
     * @brief Exporta um conjunto de resultados para um arquivo CSV.
     * @param resultados Vetor com os dados a serem exportados.
     * @param filename Caminho/Nome do arquivo CSV de destino.
     */
    void ExportarParaCSV(const std::vector<Resultado>& resultados, const std::string& filename);
    
    /**
     * @brief Exibe o cabeçalho estilizado do programa no terminal.
     */
    void header();
    
    /**
     * @brief Exibe o menu de ajuda com as instruções de uso.
     */
    void helper();
}

#endif