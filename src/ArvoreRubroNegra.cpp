/**
 * @file ArvoreRubroNegra.cpp
 * @brief Implementação dos métodos da classe ArvoreRubroNegra.
 * 
 * Contém a lógica das rotações e do repintado (recoloring) dos nós 
 * para garantir as propriedades estruturais da Árvore Rubro-Negra após 
 * cada operação de inserção ou remoção.
 */

#include "ArvoreRubroNegra.hpp"
#include <string>
#include <sstream>

ArvoreRubroNegra::ArvoreRubroNegra() {
    TNULL = new Nodo(0, 0.0f);
    TNULL->cor = Cor::PRETA;
    TNULL->esquerda = nullptr;
    TNULL->direita = nullptr;
    raiz = TNULL;
}

ArvoreRubroNegra::~ArvoreRubroNegra() {
    limparArvore(raiz);
    delete TNULL; // Garantia contra memory leaks do sentinela
}

void ArvoreRubroNegra::limparArvore(Nodo* nodo) {
    if (nodo != TNULL) {
        limparArvore(nodo->esquerda);
        limparArvore(nodo->direita);
        delete nodo; // Limpeza recursiva e segura
    }
}

// Rotação à Esquerda
void ArvoreRubroNegra::rotacaoEsquerda(Nodo* x) {
    Nodo* y = x->direita;
    x->direita = y->esquerda;
    if (y->esquerda != TNULL) {
        y->esquerda->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == nullptr) {
        this->raiz = y;
    } else if (x == x->pai->esquerda) {
        x->pai->esquerda = y;
    } else {
        x->pai->direita = y;
    }
    y->esquerda = x;
    x->pai = y;
}

// Rotação à Direita
void ArvoreRubroNegra::rotacaoDireita(Nodo* x) {
    Nodo* y = x->esquerda;
    x->esquerda = y->direita;
    if (y->direita != TNULL) {
        y->direita->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == nullptr) {
        this->raiz = y;
    } else if (x == x->pai->direita) {
        x->pai->direita = y;
    } else {
        x->pai->esquerda = y;
    }
    y->direita = x;
    x->pai = y;
}

void ArvoreRubroNegra::inserir(int id_pagina, float relevancia) {
    Nodo* nodo = new Nodo(id_pagina, relevancia);
    nodo->pai = nullptr;
    nodo->esquerda = TNULL;
    nodo->direita = TNULL;
    nodo->cor = Cor::VERMELHA;

    Nodo* y = nullptr;
    Nodo* x = this->raiz;

    while (x != TNULL) {
        y = x;
        if (nodo->dado.id_pagina < x->dado.id_pagina) {
            x = x->esquerda;
        } else if (nodo->dado.id_pagina > x->dado.id_pagina) {
            x = x->direita;
        } else {
            // Ignora chaves duplicadas
            delete nodo;
            return;
        }
    }

    nodo->pai = y;
    if (y == nullptr) {
        raiz = nodo;
    } else if (nodo->dado.id_pagina < y->dado.id_pagina) {
        y->esquerda = nodo;
    } else {
        y->direita = nodo;
    }

    if (nodo->pai == nullptr) {
        nodo->cor = Cor::PRETA;
        return;
    }

    if (nodo->pai->pai == nullptr) {
        return;
    }

    corrigirInsercao(nodo);
}

void ArvoreRubroNegra::corrigirInsercao(Nodo* k) {
    Nodo* u;
    while (k->pai->cor == Cor::VERMELHA) {
        if (k->pai == k->pai->pai->direita) {
            u = k->pai->pai->esquerda;
            if (u->cor == Cor::VERMELHA) {
                u->cor = Cor::PRETA;
                k->pai->cor = Cor::PRETA;
                k->pai->pai->cor = Cor::VERMELHA;
                k = k->pai->pai;
            } else {
                if (k == k->pai->esquerda) {
                    k = k->pai;
                    rotacaoDireita(k);
                }
                k->pai->cor = Cor::PRETA;
                k->pai->pai->cor = Cor::VERMELHA;
                rotacaoEsquerda(k->pai->pai);
            }
        } else {
            u = k->pai->pai->direita;
            if (u->cor == Cor::VERMELHA) {
                u->cor = Cor::PRETA;
                k->pai->cor = Cor::PRETA;
                k->pai->pai->cor = Cor::VERMELHA;
                k = k->pai->pai;
            } else {
                if (k == k->pai->direita) {
                    k = k->pai;
                    rotacaoEsquerda(k);
                }
                k->pai->cor = Cor::PRETA;
                k->pai->pai->cor = Cor::VERMELHA;
                rotacaoDireita(k->pai->pai);
            }
        }
        if (k == raiz) break;
    }
    raiz->cor = Cor::PRETA;
}

ArvoreRubroNegra::Nodo* ArvoreRubroNegra::encontrarMinimo(Nodo* nodo) {
    while (nodo->esquerda != TNULL) {
        nodo = nodo->esquerda;
    }
    return nodo;
}

void ArvoreRubroNegra::transplantar(Nodo* u, Nodo* v) {
    if (u->pai == nullptr) {
        raiz = v;
    } else if (u == u->pai->esquerda) {
        u->pai->esquerda = v;
    } else {
        u->pai->direita = v;
    }
    v->pai = u->pai;
}

void ArvoreRubroNegra::remover(int chave) {
    Nodo* z = TNULL;
    Nodo* node = raiz;

    while (node != TNULL) {
        if (node->dado.id_pagina == chave) {
            z = node;
            break;
        }
        if (chave <= node->dado.id_pagina) {
            node = node->esquerda;
        } else {
            node = node->direita;
        }
    }

    if (z == TNULL) return;

    Nodo* x;
    Nodo* y = z;
    Cor corOriginalY = y->cor;
    
    if (z->esquerda == TNULL) {
        x = z->direita;
        transplantar(z, z->direita);
    } else if (z->direita == TNULL) {
        x = z->esquerda;
        transplantar(z, z->esquerda);
    } else {
        y = encontrarMinimo(z->direita);
        corOriginalY = y->cor;
        x = y->direita;
        if (y->pai == z) {
            x->pai = y;
        } else {
            transplantar(y, y->direita);
            y->direita = z->direita;
            y->direita->pai = y;
        }
        transplantar(z, y);
        y->esquerda = z->esquerda;
        y->esquerda->pai = y;
        y->cor = z->cor;
    }
    delete z;

    if (corOriginalY == Cor::PRETA) {
        corrigirRemocao(x);
    }
}

void ArvoreRubroNegra::corrigirRemocao(Nodo* x) {
    Nodo* w;
    while (x != raiz && x->cor == Cor::PRETA) {
        if (x == x->pai->esquerda) {
            w = x->pai->direita;
            if (w->cor == Cor::VERMELHA) {
                w->cor = Cor::PRETA;
                x->pai->cor = Cor::VERMELHA;
                rotacaoEsquerda(x->pai);
                w = x->pai->direita;
            }
            if (w->esquerda->cor == Cor::PRETA && w->direita->cor == Cor::PRETA) {
                w->cor = Cor::VERMELHA;
                x = x->pai;
            } else {
                if (w->direita->cor == Cor::PRETA) {
                    w->esquerda->cor = Cor::PRETA;
                    w->cor = Cor::VERMELHA;
                    rotacaoDireita(w);
                    w = x->pai->direita;
                }
                w->cor = x->pai->cor;
                x->pai->cor = Cor::PRETA;
                w->direita->cor = Cor::PRETA;
                rotacaoEsquerda(x->pai);
                x = raiz;
            }
        } else {
            w = x->pai->esquerda;
            if (w->cor == Cor::VERMELHA) {
                w->cor = Cor::PRETA;
                x->pai->cor = Cor::VERMELHA;
                rotacaoDireita(x->pai);
                w = x->pai->esquerda;
            }
            if (w->direita->cor == Cor::PRETA && w->esquerda->cor == Cor::PRETA) {
                w->cor = Cor::VERMELHA;
                x = x->pai;
            } else {
                if (w->esquerda->cor == Cor::PRETA) {
                    w->direita->cor = Cor::PRETA;
                    w->cor = Cor::VERMELHA;
                    rotacaoEsquerda(w);
                    w = x->pai->esquerda;
                }
                w->cor = x->pai->cor;
                x->pai->cor = Cor::PRETA;
                w->esquerda->cor = Cor::PRETA;
                rotacaoDireita(x->pai);
                x = raiz;
            }
        }
    }
    x->cor = Cor::PRETA;
}

bool ArvoreRubroNegra::buscar(int chave) const {
    Nodo* node = raiz;
    while (node != TNULL) {
        if (node->dado.id_pagina == chave) {
            return true;
        } else if (chave < node->dado.id_pagina) {
            node = node->esquerda;
        } else {
            node = node->direita;
        }
    }
    return false;
}

std::string ArvoreRubroNegra::buscar_com_caminho(int chave) const {
    std::ostringstream oss;
    Nodo* atual = raiz;
    bool primeiro = true;
    
    while (atual != TNULL) {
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

void ArvoreRubroNegra::gerarDotRecursivo(Nodo* nodo, std::ofstream& out) const {
    if (nodo != TNULL) {
        out << "    " << nodo->dado.id_pagina << " [label=\"ID: " << nodo->dado.id_pagina 
            << "\\nRel: " << nodo->dado.relevancia << "\", style=filled, fontcolor=white, ";
        if (nodo->cor == Cor::VERMELHA) {
            out << "fillcolor=red];\n";
        } else {
            out << "fillcolor=black];\n";
        }

        if (nodo->esquerda != TNULL) {
            out << "    " << nodo->dado.id_pagina << " -> " << nodo->esquerda->dado.id_pagina << ";\n";
            gerarDotRecursivo(nodo->esquerda, out);
        }
        if (nodo->direita != TNULL) {
            out << "    " << nodo->dado.id_pagina << " -> " << nodo->direita->dado.id_pagina << ";\n";
            gerarDotRecursivo(nodo->direita, out);
        }
    }
}

void ArvoreRubroNegra::exportar_para_dot(const std::string& filename) const {
    std::ofstream out(filename);
    if (out.is_open()) {
        out << "digraph ArvoreRubroNegra {\n";
        out << "    node [fontname=\"Arial\"];\n";
        if (raiz == TNULL) {
            out << "    vazia [label=\"Arvore Vazia\", shape=none];\n";
        } else if (raiz->esquerda == TNULL && raiz->direita == TNULL) {
            out << "    " << raiz->dado.id_pagina << " [label=\"ID: " << raiz->dado.id_pagina 
                << "\\nRel: " << raiz->dado.relevancia << "\", style=filled, fillcolor=black, fontcolor=white];\n";
        } else {
            gerarDotRecursivo(raiz, out);
        }
        out << "}\n";
        out.close();
    }
}
