/**
 * @file ModosExecucao.cpp
 * @brief Implementação dos modos de execução do programa (Interativo, Benchmark, Expresso).
 * 
 * Define a lógica de interação com o usuário, a orquestração dos testes estatísticos 
 * e a integração com a exportação de dados visuais e relatórios.
 */

#include "ModosExecucao.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <memory>
#include <cstdlib>
#include <limits>
#include <cmath>
#include <functional>

#include "ArvoreAVL.hpp"
#include "ArvoreRubroNegra.hpp"
#include "Printer.hpp"

using namespace std;
using namespace std::chrono;

namespace ModosExecucao {

    // Limpa a entrada para evitar crashes se o utilizador inserir letras
    static void limparEntrada() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    static void executarBateriaTestes(const string& nome_arvore, function<shared_ptr<ArvoreBalanceada>()> construtor, const vector<int>& dados, const vector<float>& relevancias, const vector<int>& busca, const vector<int>& remocao, int N, int num_repeticoes, vector<Printer::Resultado>& resultados_out) {
        vector<long long> tempos_ins, tempos_bus, tempos_rem;

        for (int rep = 0; rep < num_repeticoes; ++rep) {
            auto arvore = construtor();

            // Inserção
            auto start = high_resolution_clock::now();
            for (size_t i = 0; i < dados.size(); ++i) arvore->inserir(dados[i], relevancias[i]);
            auto end = high_resolution_clock::now();
            tempos_ins.push_back(duration_cast<nanoseconds>(end - start).count());

            // Busca
            start = high_resolution_clock::now();
            for (int val : busca) arvore->buscar(val);
            end = high_resolution_clock::now();
            tempos_bus.push_back(duration_cast<nanoseconds>(end - start).count());

            // Remoção
            start = high_resolution_clock::now();
            for (int val : remocao) arvore->remover(val);
            end = high_resolution_clock::now();
            tempos_rem.push_back(duration_cast<nanoseconds>(end - start).count());
        }

        // Calcular Média
        double soma_ins = 0, soma_bus = 0, soma_rem = 0;
        for (int rep = 0; rep < num_repeticoes; ++rep) {
            soma_ins += tempos_ins[rep];
            soma_bus += tempos_bus[rep];
            soma_rem += tempos_rem[rep];
        }

        double media_ins = soma_ins / num_repeticoes;
        double media_bus = soma_bus / num_repeticoes;
        double media_rem = soma_rem / num_repeticoes;

        // Calcular Variância (Populacional)
        double variancia_ins = 0, variancia_bus = 0, variancia_rem = 0;
        for (int rep = 0; rep < num_repeticoes; ++rep) {
            variancia_ins += (tempos_ins[rep] - media_ins) * (tempos_ins[rep] - media_ins);
            variancia_bus += (tempos_bus[rep] - media_bus) * (tempos_bus[rep] - media_bus);
            variancia_rem += (tempos_rem[rep] - media_rem) * (tempos_rem[rep] - media_rem);
        }

        // Desvio Padrão
        double dp_ins = sqrt(variancia_ins / num_repeticoes);
        double dp_bus = sqrt(variancia_bus / num_repeticoes);
        double dp_rem = sqrt(variancia_rem / num_repeticoes);

        resultados_out.push_back({nome_arvore, "Insercao", N, media_ins, dp_ins});
        resultados_out.push_back({nome_arvore, "Busca", N, media_bus, dp_bus});
        resultados_out.push_back({nome_arvore, "Remocao", N, media_rem, dp_rem});
    }

    void modoInterativo() {
        Printer::header();
        int escolhaArvore = 0;

        while (true) {
            cout << "\nSelecione a Arvore para inicializar:\n";
            cout << "[1] Arvore AVL\n";
            cout << "[2] Arvore Rubro-Negra\n";
            cout << "[0] Voltar ao Menu Principal\n";
            cout << "Opcao: ";
            
            if (!(cin >> escolhaArvore)) {
                cout << "Entrada invalida! Por favor, insira um numero.\n";
                limparEntrada();
                continue;
            }

            if (escolhaArvore == 0) break;

            shared_ptr<ArvoreBalanceada> arvore;
            string nomeArvore;

            if (escolhaArvore == 1) {
                arvore = make_shared<ArvoreAVL>();
                nomeArvore = "AVL";
            } else if (escolhaArvore == 2) {
                arvore = make_shared<ArvoreRubroNegra>();
                nomeArvore = "Rubro-Negra";
            } else {
                cout << "Opcao invalida. Tente novamente.\n";
                continue;
            }

            int escolhaOperacao = 0;
            while (true) {
                cout << "\n=== Menu: Arvore " << nomeArvore << " ===\n";
                cout << "[1] Inserir Valor\n";
                cout << "[2] Remover Valor\n";
                cout << "[3] Buscar Valor (Com Caminho)\n";
                cout << "[4] Exportar para Graphviz (.dot)\n";
                cout << "[5] Trocar de Arvore\n";
                cout << "[0] Sair do Programa\n";
                cout << "Opcao: ";
                
                if (!(cin >> escolhaOperacao)) {
                    cout << "Entrada invalida! Por favor, insira um numero.\n";
                    limparEntrada();
                    continue;
                }

                if (escolhaOperacao == 0) {
                    return; // Retorno suave para garantir desempilhamento do stack
                } else if (escolhaOperacao == 5) {
                    break; // Volta à escolha de árvore
                }

                int valor;
                switch (escolhaOperacao) {
                    case 1:
                        cout << "ID a inserir (int): ";
                        if (cin >> valor) {
                            cout << "Relevancia (float): ";
                            float rel;
                            if (cin >> rel) {
                                arvore->inserir(valor, rel);
                                cout << "-> ID " << valor << " (Rel: " << rel << ") inserido com sucesso.\n";
                            } else {
                                cout << "Entrada invalida!\n";
                                limparEntrada();
                            }
                        } else {
                            cout << "Entrada invalida!\n";
                            limparEntrada();
                        }
                        break;
                    case 2:
                        cout << "ID a remover: ";
                        if (cin >> valor) {
                            arvore->remover(valor);
                            cout << "-> Valor " << valor << " removido (se existisse).\n";
                        } else {
                            cout << "Entrada invalida!\n";
                            limparEntrada();
                        }
                        break;
                    case 3:
                        cout << "Valor a buscar: ";
                        if (cin >> valor) {
                            string caminho = arvore->buscar_com_caminho(valor);
                            cout << "-> Caminho percorrido: " << caminho << "\n";
                        } else {
                            cout << "Entrada invalida!\n";
                            limparEntrada();
                        }
                        break;
                    case 4: {
                        string filename;
                        cout << "Nome do ficheiro (ex: arvore.dot): ";
                        cin >> filename;
                        arvore->exportar_para_dot(filename);
                        cout << "-> DOT exportado para '" << filename << "'.\n";
                        break;
                    }
                    default:
                        cout << "Operacao invalida. Tente novamente.\n";
                        break;
                }
            }
        }
    }

    void modoBenchmark(const vector<int>& tamanhos) {
        vector<Printer::Resultado> resultados;
        int num_repeticoes = 5;

        for (int N : tamanhos) {
            if (N <= 0) continue;

            cout << "Executando Benchmark Rigoroso para N = " << N << " (Repeticoes: " << num_repeticoes << ")...\n";

            vector<int> dados(N);
            vector<float> relevancias(N);
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<int> dist(1, N * 10);
            uniform_real_distribution<float> dist_rel(0.0f, 100.0f);
            
            for (int i = 0; i < N; ++i) {
                dados[i] = dist(gen);
                relevancias[i] = dist_rel(gen);
            }

            vector<int> busca(dados.begin(), dados.begin() + N / 2);
            vector<int> remocao(dados.begin(), dados.begin() + N / 4);

            executarBateriaTestes("AVL", [](){ return make_shared<ArvoreAVL>(); }, dados, relevancias, busca, remocao, N, num_repeticoes, resultados);
            executarBateriaTestes("Rubro-Negra", [](){ return make_shared<ArvoreRubroNegra>(); }, dados, relevancias, busca, remocao, N, num_repeticoes, resultados);
        }

        Printer::ExportarParaCSV(resultados, "resultados/resultados_arvores.csv");
        cout << "\nMetricas do Benchmark (Medias de " << num_repeticoes << " repeticoes) exportadas com sucesso para 'resultados/resultados_arvores.csv'." << endl;
    }

    void modoVisualizadorExpresso(const vector<int>& valores) {
        auto avl = make_shared<ArvoreAVL>();
        auto rb = make_shared<ArvoreRubroNegra>();

        int passo = 1;
        for (int val : valores) {
            avl->inserir(val, 1.5f);
            rb->inserir(val, 1.5f);

            // Gerar frame a cada passo
            avl->exportar_para_dot("resultados/frame_avl_" + to_string(passo) + ".dot");
            rb->exportar_para_dot("resultados/frame_rb_" + to_string(passo) + ".dot");
            passo++;
        }

        avl->exportar_para_dot("resultados/avl_express_final.dot");
        rb->exportar_para_dot("resultados/rb_express_final.dot");

        cout << "=== Modo Visualizador Expresso Executado ===\n";
        cout << "Valores inseridos: ";
        for (int val : valores) {
            cout << val << " ";
        }
        cout << "\nFicheiros DOT gerados com sucesso na pasta 'resultados/'." << endl;
    }

    void menuPrincipal() {
        int escolha = 0;
        while (true) {
            Printer::header();
            cout << "\n=== MENU PRINCIPAL ===\n";
            cout << "[1] Modo Interativo (Testar Estruturas)\n";
            cout << "[2] Modo Benchmark (Bateria de Testes Padrao)\n";
            cout << "[0] Sair\n";
            cout << "Opcao: ";

            if (!(cin >> escolha)) {
                cout << "Entrada invalida! Por favor, insira um numero.\n";
                limparEntrada();
                continue;
            }

            if (escolha == 0) {
                break;
            } else if (escolha == 1) {
                modoInterativo();
            } else if (escolha == 2) {
                vector<int> bateria_padrao = {10000, 50000, 100000, 250000, 500000};
                modoBenchmark(bateria_padrao);
            } else {
                cout << "Opcao invalida. Tente novamente.\n";
            }
        }
    }
}
