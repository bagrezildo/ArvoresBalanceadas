#ifndef MODOS_EXECUCAO_HPP
#define MODOS_EXECUCAO_HPP

#include <vector>
#include <string>

namespace ModosExecucao {
    // Abre o menu principal unificado para o usuário escolher entre interativo ou benchmark padrão
    void menuPrincipal();

    // Executa a interface de terminal interativa para testes manuais de AVL ou Rubro-Negra
    void modoInterativo();

    // Executa o benchmark rigoroso de estresse estatístico com base em um vetor de tamanhos N
    void modoBenchmark(const std::vector<int>& tamanhos);

    // Executa a inserção rápida de argumentos diretos da CLI e exporta os arquivos DOT imediatamente
    void modoVisualizadorExpresso(const std::vector<int>& valores);
}

#endif
