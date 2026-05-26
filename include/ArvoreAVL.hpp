#ifndef ARVORE_AVL_HPP
#define ARVORE_AVL_HPP

/**
 * @file ArvoreAVL.hpp
 * @brief Implementação da estrutura de dados Árvore AVL.
 * 
 * Este arquivo define a classe ArvoreAVL, que é uma árvore de busca binária
 * autobalanceada onde a diferença de altura entre as subárvores de qualquer
 * nó é no máximo 1.
 */

#include "ArvoreBalanceada.hpp"
#include <fstream>
#include <string>

/**
 * @class ArvoreAVL
 * @brief Classe que implementa uma Árvore AVL, herdando de ArvoreBalanceada.
 */
class ArvoreAVL : public ArvoreBalanceada {
private:
    /**
     * @brief Estrutura interna que representa um nó da árvore AVL.
     */
    struct Nodo {
        DadoPagina dado; ///< Estrutura com ID e relevância.
        int altura;      ///< Altura do nó na árvore.
        Nodo* esquerda;  ///< Ponteiro para o filho à esquerda.
        Nodo* direita;   ///< Ponteiro para o filho à direita.
        
        /**
         * @brief Construtor do Nodo.
         * @param id_pagina ID da página.
         * @param relevancia Pontuação de relevância.
         */
        Nodo(int id, float rel) : dado{id, rel}, altura(1), esquerda(nullptr), direita(nullptr) {}
    };

    Nodo* raiz;

    // Funções auxiliares

    /**
     * @brief Obtém a altura de um nó.
     * @param n Nó cuja altura será retornada.
     * @return A altura do nó, ou 0 se o nó for nulo.
     */
    int obterAltura(Nodo* n) const;

    /**
     * @brief Calcula o fator de balanceamento de um nó.
     * @param n Nó a ser avaliado.
     * @return O fator de balanceamento (altura da esquerda - altura da direita).
     */
    int obterFatorBalanceamento(Nodo* n) const;

    /**
     * @brief Atualiza a altura de um nó com base nas alturas de seus filhos.
     * @param n Nó a ter a altura atualizada.
     */
    void atualizarAltura(Nodo* n);
    
    /**
     * @brief Realiza uma rotação à direita no nó especificado.
     * @param y Nó desbalanceado.
     * @return Nova raiz da subárvore após a rotação.
     */
    Nodo* rotacaoDireita(Nodo* y);

    /**
     * @brief Realiza uma rotação à esquerda no nó especificado.
     * @param x Nó desbalanceado.
     * @return Nova raiz da subárvore após a rotação.
     */
    Nodo* rotacaoEsquerda(Nodo* x);

    /**
     * @brief Encontra o nó com o menor valor (mais à esquerda) em uma subárvore.
     * @param n Raiz da subárvore.
     * @return Nó com o valor mínimo.
     */
    Nodo* encontrarMinimo(Nodo* n);

    /**
     * @brief Insere recursivamente uma página e balanceia a árvore.
     * @param nodo Raiz atual da subárvore.
     * @param id_pagina ID da página a ser inserido.
     * @param relevancia Relevância da página a ser inserida.
     * @return Nova raiz da subárvore após inserção e balanceamento.
     */
    Nodo* inserirRecursivo(Nodo* nodo, int id_pagina, float relevancia);

    /**
     * @brief Remove recursivamente uma chave e balanceia a árvore.
     * @param nodo Raiz atual da subárvore.
     * @param chave Valor a ser removido.
     * @return Nova raiz da subárvore após remoção e balanceamento.
     */
    Nodo* removerRecursivo(Nodo* nodo, int chave);

    /**
     * @brief Busca recursivamente por uma chave na subárvore.
     * @param nodo Raiz da subárvore.
     * @param chave Valor buscado.
     * @return true se a chave foi encontrada, false caso contrário.
     */
    bool buscarRecursivo(Nodo* nodo, int chave) const;

    /**
     * @brief Gera o conteúdo no formato Graphviz para a subárvore.
     * @param nodo Raiz da subárvore atual.
     * @param out Stream de saída para o arquivo .dot.
     */
    void gerarDotRecursivo(Nodo* nodo, std::ofstream& out) const;

    /**
     * @brief Remove todos os nós da árvore, liberando a memória (usado no destrutor).
     * @param nodo Raiz da subárvore a ser deletada.
     */
    void limparArvore(Nodo* nodo);

public:
    /**
     * @brief Construtor padrão. Inicializa a árvore vazia.
     */
    ArvoreAVL();

    /**
     * @brief Destrutor. Libera todos os nós da árvore.
     */
    ~ArvoreAVL() override;

    void inserir(int id_pagina, float relevancia) override;
    void remover(int chave) override;
    bool buscar(int chave) const override;
    std::string buscar_com_caminho(int chave) const override;
    void exportar_para_dot(const std::string& filename) const override;
};

#endif
