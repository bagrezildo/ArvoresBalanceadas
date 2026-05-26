#ifndef ARVORE_BALANCEADA_HPP
#define ARVORE_BALANCEADA_HPP

#include <string>

// Interface pura para permitir polimorfismo nos testes de benchmark
class ArvoreBalanceada {
public:
    virtual ~ArvoreBalanceada() = default;
    
    // Operações base
    virtual void inserir(int chave) = 0;
    virtual void remover(int chave) = 0;
    virtual bool buscar(int chave) const = 0;
    
    // Método para recuperar o caminho percorrido até ao nó (Complexidade O(log n))
    virtual std::string buscar_com_caminho(int chave) const = 0;
    
    // Método para exportar a árvore para o formato Graphviz (.dot)
    virtual void exportar_para_dot(const std::string& filename) const = 0;
};

#endif
