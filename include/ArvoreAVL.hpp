#ifndef ARVORE_AVL_HPP
#define ARVORE_AVL_HPP

#include "ArvoreBalanceada.hpp"
#include <fstream>
#include <string>

class ArvoreAVL : public ArvoreBalanceada {
private:
    struct Nodo {
        int chave;
        int altura;
        Nodo* esquerda;
        Nodo* direita;
        Nodo(int c) : chave(c), altura(1), esquerda(nullptr), direita(nullptr) {}
    };

    Nodo* raiz;

    // Funções auxiliares
    int obterAltura(Nodo* n) const;
    int obterFatorBalanceamento(Nodo* n) const;
    void atualizarAltura(Nodo* n);
    
    Nodo* rotacaoDireita(Nodo* y);
    Nodo* rotacaoEsquerda(Nodo* x);
    Nodo* encontrarMinimo(Nodo* n);

    Nodo* inserirRecursivo(Nodo* nodo, int chave);
    Nodo* removerRecursivo(Nodo* nodo, int chave);
    bool buscarRecursivo(Nodo* nodo, int chave) const;

    void gerarDotRecursivo(Nodo* nodo, std::ofstream& out) const;
    void limparArvore(Nodo* nodo);

public:
    ArvoreAVL();
    ~ArvoreAVL() override;

    void inserir(int chave) override;
    void remover(int chave) override;
    bool buscar(int chave) const override;
    std::string buscar_com_caminho(int chave) const override;
    void exportar_para_dot(const std::string& filename) const override;
};

#endif
