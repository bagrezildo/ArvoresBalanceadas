#ifndef ARVORE_RUBRO_NEGRA_HPP
#define ARVORE_RUBRO_NEGRA_HPP

#include "ArvoreBalanceada.hpp"
#include <fstream>
#include <string>

enum Cor { VERMELHA, PRETA };

class ArvoreRubroNegra : public ArvoreBalanceada {
private:
    struct Nodo {
        int chave;
        Cor cor;
        Nodo* esquerda;
        Nodo* direita;
        Nodo* pai;
        Nodo(int c) : chave(c), cor(VERMELHA), esquerda(nullptr), direita(nullptr), pai(nullptr) {}
    };

    Nodo* raiz;
    Nodo* TNULL; // Nodo sentinela (folhas nulas)

    // Funções auxiliares
    void rotacaoEsquerda(Nodo* x);
    void rotacaoDireita(Nodo* x);
    void corrigirInsercao(Nodo* k);
    void corrigirRemocao(Nodo* x);
    void transplantar(Nodo* u, Nodo* v);
    Nodo* encontrarMinimo(Nodo* nodo);

    void gerarDotRecursivo(Nodo* nodo, std::ofstream& out) const;
    void limparArvore(Nodo* nodo);

public:
    ArvoreRubroNegra();
    ~ArvoreRubroNegra() override;

    void inserir(int chave) override;
    void remover(int chave) override;
    bool buscar(int chave) const override;
    std::string buscar_com_caminho(int chave) const override;
    void exportar_para_dot(const std::string& filename) const override;
};

#endif
