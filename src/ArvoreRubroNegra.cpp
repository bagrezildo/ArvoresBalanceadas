#include "ArvoreRubroNegra.hpp"
#include <string>
#include <sstream>

ArvoreRubroNegra::ArvoreRubroNegra() {
    TNULL = new Nodo(0);
    TNULL->cor = PRETA;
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

void ArvoreRubroNegra::inserir(int chave) {
    Nodo* nodo = new Nodo(chave);
    nodo->pai = nullptr;
    nodo->esquerda = TNULL;
    nodo->direita = TNULL;
    nodo->cor = VERMELHA;

    Nodo* y = nullptr;
    Nodo* x = this->raiz;

    while (x != TNULL) {
        y = x;
        if (nodo->chave < x->chave) {
            x = x->esquerda;
        } else if (nodo->chave > x->chave) {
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
    } else if (nodo->chave < y->chave) {
        y->esquerda = nodo;
    } else {
        y->direita = nodo;
    }

    if (nodo->pai == nullptr) {
        nodo->cor = PRETA;
        return;
    }

    if (nodo->pai->pai == nullptr) {
        return;
    }

    corrigirInsercao(nodo);
}

void ArvoreRubroNegra::corrigirInsercao(Nodo* k) {
    Nodo* u;
    while (k->pai->cor == VERMELHA) {
        if (k->pai == k->pai->pai->direita) {
            u = k->pai->pai->esquerda;
            if (u->cor == VERMELHA) {
                u->cor = PRETA;
                k->pai->cor = PRETA;
                k->pai->pai->cor = VERMELHA;
                k = k->pai->pai;
            } else {
                if (k == k->pai->esquerda) {
                    k = k->pai;
                    rotacaoDireita(k);
                }
                k->pai->cor = PRETA;
                k->pai->pai->cor = VERMELHA;
                rotacaoEsquerda(k->pai->pai);
            }
        } else {
            u = k->pai->pai->direita;
            if (u->cor == VERMELHA) {
                u->cor = PRETA;
                k->pai->cor = PRETA;
                k->pai->pai->cor = VERMELHA;
                k = k->pai->pai;
            } else {
                if (k == k->pai->direita) {
                    k = k->pai;
                    rotacaoEsquerda(k);
                }
                k->pai->cor = PRETA;
                k->pai->pai->cor = VERMELHA;
                rotacaoDireita(k->pai->pai);
            }
        }
        if (k == raiz) break;
    }
    raiz->cor = PRETA;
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
        if (node->chave == chave) {
            z = node;
            break;
        }
        if (chave <= node->chave) {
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

    if (corOriginalY == PRETA) {
        corrigirRemocao(x);
    }
}

void ArvoreRubroNegra::corrigirRemocao(Nodo* x) {
    Nodo* w;
    while (x != raiz && x->cor == PRETA) {
        if (x == x->pai->esquerda) {
            w = x->pai->direita;
            if (w->cor == VERMELHA) {
                w->cor = PRETA;
                x->pai->cor = VERMELHA;
                rotacaoEsquerda(x->pai);
                w = x->pai->direita;
            }
            if (w->esquerda->cor == PRETA && w->direita->cor == PRETA) {
                w->cor = VERMELHA;
                x = x->pai;
            } else {
                if (w->direita->cor == PRETA) {
                    w->esquerda->cor = PRETA;
                    w->cor = VERMELHA;
                    rotacaoDireita(w);
                    w = x->pai->direita;
                }
                w->cor = x->pai->cor;
                x->pai->cor = PRETA;
                w->direita->cor = PRETA;
                rotacaoEsquerda(x->pai);
                x = raiz;
            }
        } else {
            w = x->pai->esquerda;
            if (w->cor == VERMELHA) {
                w->cor = PRETA;
                x->pai->cor = VERMELHA;
                rotacaoDireita(x->pai);
                w = x->pai->esquerda;
            }
            if (w->direita->cor == PRETA && w->esquerda->cor == PRETA) {
                w->cor = VERMELHA;
                x = x->pai;
            } else {
                if (w->esquerda->cor == PRETA) {
                    w->direita->cor = PRETA;
                    w->cor = VERMELHA;
                    rotacaoEsquerda(w);
                    w = x->pai->esquerda;
                }
                w->cor = x->pai->cor;
                x->pai->cor = PRETA;
                w->esquerda->cor = PRETA;
                rotacaoDireita(x->pai);
                x = raiz;
            }
        }
    }
    x->cor = PRETA;
}

bool ArvoreRubroNegra::buscar(int chave) const {
    Nodo* node = raiz;
    while (node != TNULL) {
        if (node->chave == chave) {
            return true;
        } else if (chave < node->chave) {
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
        oss << atual->chave;
        primeiro = false;
        
        if (atual->chave == chave) {
            return oss.str();
        } else if (chave < atual->chave) {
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
        out << "    " << nodo->chave << " [style=filled, fontcolor=white, ";
        if (nodo->cor == VERMELHA) {
            out << "fillcolor=red];\n";
        } else {
            out << "fillcolor=black];\n";
        }

        if (nodo->esquerda != TNULL) {
            out << "    " << nodo->chave << " -> " << nodo->esquerda->chave << ";\n";
            gerarDotRecursivo(nodo->esquerda, out);
        }
        if (nodo->direita != TNULL) {
            out << "    " << nodo->chave << " -> " << nodo->direita->chave << ";\n";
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
            out << "    " << raiz->chave << " [style=filled, fillcolor=black, fontcolor=white];\n";
        } else {
            gerarDotRecursivo(raiz, out);
        }
        out << "}\n";
        out.close();
    }
}
