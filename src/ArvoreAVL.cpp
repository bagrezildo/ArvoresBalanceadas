/**
 * @file ArvoreAVL.cpp
 * @brief Implementação dos métodos da classe ArvoreAVL.
 * 
 * Contém a lógica de balanceamento (rotações), inserção, busca e remoção 
 * específica de uma Árvore AVL, garantindo que o fator de balanceamento 
 * permaneça dentro dos limites permitidos.
 */

#include "ArvoreAVL.hpp"
#include <algorithm>
#include <string>
#include <sstream>

ArvoreAVL::ArvoreAVL() : raiz(nullptr) {}

ArvoreAVL::~ArvoreAVL() {
    limparArvore(raiz);
}

void ArvoreAVL::limparArvore(Nodo* nodo) {
    if (nodo != nullptr) {
        limparArvore(nodo->esquerda);
        limparArvore(nodo->direita);
        delete nodo; // Prevenção de memory leaks
    }
}

int ArvoreAVL::obterAltura(Nodo* n) const {
    if (n == nullptr) return 0;
    return n->altura;
}

int ArvoreAVL::obterFatorBalanceamento(Nodo* n) const {
    if (n == nullptr) return 0;
    return obterAltura(n->esquerda) - obterAltura(n->direita);
}

void ArvoreAVL::atualizarAltura(Nodo* n) {
    if (n != nullptr) {
        n->altura = 1 + std::max(obterAltura(n->esquerda), obterAltura(n->direita));
    }
}

// Rotação à Direita
ArvoreAVL::Nodo* ArvoreAVL::rotacaoDireita(Nodo* y) {
    Nodo* x = y->esquerda;
    Nodo* T2 = x->direita;

    x->direita = y;
    y->esquerda = T2;

    atualizarAltura(y);
    atualizarAltura(x);

    return x;
}

// Rotação à Esquerda
ArvoreAVL::Nodo* ArvoreAVL::rotacaoEsquerda(Nodo* x) {
    Nodo* y = x->direita;
    Nodo* T2 = y->esquerda;

    y->esquerda = x;
    x->direita = T2;

    atualizarAltura(x);
    atualizarAltura(y);

    return y;
}

ArvoreAVL::Nodo* ArvoreAVL::encontrarMinimo(Nodo* n) {
    Nodo* atual = n;
    while (atual->esquerda != nullptr)
        atual = atual->esquerda;
    return atual;
}

void ArvoreAVL::inserir(int id_pagina, float relevancia) {
    raiz = inserirRecursivo(raiz, id_pagina, relevancia);
}

ArvoreAVL::Nodo* ArvoreAVL::inserirRecursivo(Nodo* nodo, int id_pagina, float relevancia) {
    if (nodo == nullptr)
        return new Nodo(id_pagina, relevancia);

    if (id_pagina < nodo->dado.id_pagina)
        nodo->esquerda = inserirRecursivo(nodo->esquerda, id_pagina, relevancia);
    else if (id_pagina > nodo->dado.id_pagina)
        nodo->direita = inserirRecursivo(nodo->direita, id_pagina, relevancia);
    else
        return nodo; // Elementos repetidos ignorados

    atualizarAltura(nodo);

    int balanceamento = obterFatorBalanceamento(nodo);

    // Caso Esquerda-Esquerda
    if (balanceamento > 1 && id_pagina < nodo->esquerda->dado.id_pagina)
        return rotacaoDireita(nodo);

    // Caso Direita-Direita
    if (balanceamento < -1 && id_pagina > nodo->direita->dado.id_pagina)
        return rotacaoEsquerda(nodo);

    // Caso Esquerda-Direita
    if (balanceamento > 1 && id_pagina > nodo->esquerda->dado.id_pagina) {
        nodo->esquerda = rotacaoEsquerda(nodo->esquerda);
        return rotacaoDireita(nodo);
    }

    // Caso Direita-Esquerda
    if (balanceamento < -1 && id_pagina < nodo->direita->dado.id_pagina) {
        nodo->direita = rotacaoDireita(nodo->direita);
        return rotacaoEsquerda(nodo);
    }

    return nodo;
}

void ArvoreAVL::remover(int chave) {
    raiz = removerRecursivo(raiz, chave);
}

ArvoreAVL::Nodo* ArvoreAVL::removerRecursivo(Nodo* nodo, int chave) {
    if (nodo == nullptr)
        return nodo;

    if (chave < nodo->dado.id_pagina)
        nodo->esquerda = removerRecursivo(nodo->esquerda, chave);
    else if (chave > nodo->dado.id_pagina)
        nodo->direita = removerRecursivo(nodo->direita, chave);
    else {
        if ((nodo->esquerda == nullptr) || (nodo->direita == nullptr)) {
            Nodo* temp = nodo->esquerda ? nodo->esquerda : nodo->direita;
            if (temp == nullptr) {
                temp = nodo;
                nodo = nullptr;
            } else
                *nodo = *temp; 
            delete temp;
        } else {
            Nodo* temp = encontrarMinimo(nodo->direita);
            nodo->dado.id_pagina = temp->dado.id_pagina;
            nodo->direita = removerRecursivo(nodo->direita, temp->dado.id_pagina);
        }
    }

    if (nodo == nullptr)
        return nodo;

    atualizarAltura(nodo);

    int balanceamento = obterFatorBalanceamento(nodo);

    if (balanceamento > 1 && obterFatorBalanceamento(nodo->esquerda) >= 0)
        return rotacaoDireita(nodo);

    if (balanceamento > 1 && obterFatorBalanceamento(nodo->esquerda) < 0) {
        nodo->esquerda = rotacaoEsquerda(nodo->esquerda);
        return rotacaoDireita(nodo);
    }

    if (balanceamento < -1 && obterFatorBalanceamento(nodo->direita) <= 0)
        return rotacaoEsquerda(nodo);

    if (balanceamento < -1 && obterFatorBalanceamento(nodo->direita) > 0) {
        nodo->direita = rotacaoDireita(nodo->direita);
        return rotacaoEsquerda(nodo);
    }

    return nodo;
}

bool ArvoreAVL::buscar(int chave) const {
    return buscarRecursivo(raiz, chave);
}

bool ArvoreAVL::buscarRecursivo(Nodo* nodo, int chave) const {
    if (nodo == nullptr)
        return false;
    if (nodo->dado.id_pagina == chave)
        return true;
    if (chave < nodo->dado.id_pagina)
        return buscarRecursivo(nodo->esquerda, chave);
    return buscarRecursivo(nodo->direita, chave);
}

std::string ArvoreAVL::buscar_com_caminho(int chave) const {
    std::ostringstream oss;
    Nodo* atual = raiz;
    bool primeiro = true;
    
    while (atual != nullptr) {
        if (!primeiro) oss << " -> ";
        oss << atual->dado.id_pagina;
        primeiro = false;
        
        if (atual->dado.id_pagina == chave) {
            return oss.str();
        } else if (chave < atual->dado.id_pagina) {
            atual = atual->esquerda;
        } else {
            atual = atual->direita;
        }
    }
    
    if (!primeiro) oss << " -> ";
    oss << "Não encontrado";
    return oss.str();
}

void ArvoreAVL::gerarDotRecursivo(Nodo* nodo, std::ofstream& out) const {
    if (nodo != nullptr) {
        out << "    " << nodo->dado.id_pagina << " [label=\"ID: " << nodo->dado.id_pagina 
            << "\\nRel: " << nodo->dado.relevancia << "\"];\n";
        
        if (nodo->esquerda) {
            out << "    " << nodo->dado.id_pagina << " -> " << nodo->esquerda->dado.id_pagina << ";\n";
            gerarDotRecursivo(nodo->esquerda, out);
        }
        if (nodo->direita) {
            out << "    " << nodo->dado.id_pagina << " -> " << nodo->direita->dado.id_pagina << ";\n";
            gerarDotRecursivo(nodo->direita, out);
        }
    }
}

void ArvoreAVL::exportar_para_dot(const std::string& filename) const {
    std::ofstream out(filename);
    if (out.is_open()) {
        out << "digraph ArvoreAVL {\n";
        out << "    node [fontname=\"Arial\", style=filled, fillcolor=lightblue];\n";
        if (raiz == nullptr) {
            out << "    vazia [label=\"Arvore Vazia\", shape=none];\n";
        } else if (raiz->esquerda == nullptr && raiz->direita == nullptr) {
            out << "    " << raiz->dado.id_pagina << " [label=\"ID: " << raiz->dado.id_pagina 
                << "\\nRel: " << raiz->dado.relevancia << "\"];\n";
        } else {
            gerarDotRecursivo(raiz, out);
        }
        out << "}\n";
        out.close();
    }
}
