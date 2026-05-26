#ifndef MODOS_EXECUCAO_HPP
#define MODOS_EXECUCAO_HPP

/**
 * @file ModosExecucao.hpp
 * @brief Declaração das funções para os diferentes modos de execução do programa.
 */

#include <vector>
#include <string>

/**
 * @namespace ModosExecucao
 * @brief Agrupa as funções que gerenciam os modos de operação do sistema.
 */
namespace ModosExecucao {
    /**
     * @brief Abre o menu principal unificado.
     * 
     * Permite ao usuário escolher interativamente entre o modo de testes manuais,
     * o benchmark rigoroso ou sair do programa.
     */
    void menuPrincipal();

    /**
     * @brief Executa a interface de terminal interativa.
     * 
     * Permite ao usuário escolher o tipo de árvore (AVL ou Rubro-Negra) e realizar
     * operações de inserção, remoção e busca passo a passo.
     */
    void modoInterativo();

    /**
     * @brief Executa o benchmark de desempenho das árvores.
     * 
     * @param tamanhos Vetor contendo as quantidades de elementos (N) para os testes.
     * Mede e exibe o tempo médio gasto em operações (inserção, busca e remoção).
     */
    void modoBenchmark(const std::vector<int>& tamanhos);

    /**
     * @brief Executa o modo expresso via argumentos de linha de comando.
     * 
     * @param valores Valores que serão inseridos rapidamente nas árvores AVL e Rubro-Negra.
     * Útil para gerar os arquivos .dot automaticamente após inserções iniciais.
     */
    void modoVisualizadorExpresso(const std::vector<int>& valores);
}

#endif
