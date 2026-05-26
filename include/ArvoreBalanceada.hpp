#ifndef ARVORE_BALANCEADA_HPP
#define ARVORE_BALANCEADA_HPP

/**
 * @file ArvoreBalanceada.hpp
 * @brief Interface base para árvores balanceadas.
 * 
 * Este arquivo contém a definição da classe abstrata ArvoreBalanceada, 
 * que padroniza as operações básicas (inserção, remoção, busca e exportação) 
 * para diferentes implementações de árvores balanceadas.
 */

#include <string>

/**
 * @struct DadoPagina
 * @brief Armazena os dados de negócio de uma página indexada.
 */
struct DadoPagina {
    int id_pagina;
    float relevancia;
};

/**
 * @class ArvoreBalanceada
 * @brief Interface pura para permitir polimorfismo nos testes de benchmark e modos de execução.
 */
class ArvoreBalanceada {
public:
    virtual ~ArvoreBalanceada() = default;
    
    /**
     * @brief Insere uma nova página na árvore.
     * @param id_pagina ID único da página (chave de busca).
     * @param relevancia Pontuação de relevância.
     */
    virtual void inserir(int id_pagina, float relevancia) = 0;

    /**
     * @brief Remove uma chave da árvore, se ela existir.
     * @param chave Valor inteiro a ser removido.
     */
    virtual void remover(int chave) = 0;

    /**
     * @brief Busca uma chave na árvore.
     * @param chave Valor inteiro a ser buscado.
     * @return true se a chave foi encontrada, false caso contrário.
     */
    virtual bool buscar(int chave) const = 0;
    
    /**
     * @brief Busca uma chave e retorna o caminho percorrido (Complexidade O(log n)).
     * @param chave Valor inteiro a ser buscado.
     * @return std::string contendo a representação em texto do caminho percorrido.
     */
    virtual std::string buscar_com_caminho(int chave) const = 0;
    
    /**
     * @brief Exporta a estrutura atual da árvore para um arquivo no formato Graphviz (.dot).
     * @param filename Nome do arquivo de saída.
     */
    virtual void exportar_para_dot(const std::string& filename) const = 0;
};

#endif
