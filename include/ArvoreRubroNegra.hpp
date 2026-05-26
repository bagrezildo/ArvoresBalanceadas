#ifndef ARVORE_RUBRO_NEGRA_HPP
#define ARVORE_RUBRO_NEGRA_HPP

/**
 * @file ArvoreRubroNegra.hpp
 * @brief Implementação da estrutura de dados Árvore Rubro-Negra.
 * 
 * Este arquivo define a classe ArvoreRubroNegra, uma árvore de busca binária
 * autobalanceada onde cada nó possui uma cor (vermelho ou preto) e propriedades
 * que garantem que o caminho mais longo da raiz a uma folha não seja mais que o dobro 
 * do comprimento do caminho mais curto.
 */

#include "ArvoreBalanceada.hpp"
#include <fstream>
#include <string>

/**
 * @enum Cor
 * @brief Cores possíveis para os nós da árvore Rubro-Negra.
 */
enum class Cor { VERMELHA, PRETA };

/**
 * @class ArvoreRubroNegra
 * @brief Classe que implementa uma Árvore Rubro-Negra, herdando de ArvoreBalanceada.
 */
class ArvoreRubroNegra : public ArvoreBalanceada {
private:
    /**
     * @brief Estrutura interna que representa um nó da árvore Rubro-Negra.
     */
    struct Nodo {
        DadoPagina dado; ///< Estrutura com ID e relevância.
        Cor cor;         ///< Cor do nó (VERMELHA ou PRETA).
        Nodo* esquerda;  ///< Ponteiro para o filho à esquerda.
        Nodo* direita;   ///< Ponteiro para o filho à direita.
        Nodo* pai;       ///< Ponteiro para o nó pai.

        /**
         * @brief Construtor do Nodo.
         * @param id ID da página a ser armazenada.
         * @param rel Pontuação de relevância.
         */
        Nodo(int id, float rel) : dado{id, rel}, cor(Cor::VERMELHA), esquerda(nullptr), direita(nullptr), pai(nullptr) {}
    };

    Nodo* raiz;
    Nodo* TNULL; // Nodo sentinela (folhas nulas)

    // Funções auxiliares

    /**
     * @brief Realiza uma rotação à esquerda no nó especificado.
     * @param x Nó pivô da rotação.
     */
    void rotacaoEsquerda(Nodo* x);

    /**
     * @brief Realiza uma rotação à direita no nó especificado.
     * @param x Nó pivô da rotação.
     */
    void rotacaoDireita(Nodo* x);

    /**
     * @brief Restaura as propriedades da árvore Rubro-Negra após uma inserção.
     * @param k Nó recém-inserido.
     */
    void corrigirInsercao(Nodo* k);

    /**
     * @brief Restaura as propriedades da árvore Rubro-Negra após uma remoção.
     * @param x Nó filho de onde ocorreu o desbalanceamento.
     */
    void corrigirRemocao(Nodo* x);

    /**
     * @brief Transplanta uma subárvore pela outra, auxiliando na remoção.
     * @param u Subárvore original a ser substituída.
     * @param v Subárvore substituta.
     */
    void transplantar(Nodo* u, Nodo* v);

    /**
     * @brief Encontra o nó com o menor valor (mais à esquerda) em uma subárvore.
     * @param nodo Raiz da subárvore.
     * @return Nó com o valor mínimo.
     */
    Nodo* encontrarMinimo(Nodo* nodo);

    /**
     * @brief Gera o conteúdo no formato Graphviz para a subárvore.
     * @param nodo Raiz da subárvore atual.
     * @param out Stream de saída para o arquivo .dot.
     */
    void gerarDotRecursivo(Nodo* nodo, std::ofstream& out) const;

    /**
     * @brief Remove todos os nós da árvore (usado no destrutor).
     * @param nodo Raiz da subárvore a ser deletada.
     */
    void limparArvore(Nodo* nodo);

public:
    /**
     * @brief Construtor padrão. Inicializa a árvore vazia com o sentinela TNULL.
     */
    ArvoreRubroNegra();

    /**
     * @brief Destrutor. Libera todos os nós da árvore e o sentinela.
     */
    ~ArvoreRubroNegra() override;

    void inserir(int id_pagina, float relevancia) override;
    void remover(int chave) override;
    bool buscar(int chave) const override;
    std::string buscar_com_caminho(int chave) const override;
    void exportar_para_dot(const std::string& filename) const override;
};

#endif
