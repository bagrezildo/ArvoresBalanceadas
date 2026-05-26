#ifndef PRINTER_HPP
#define PRINTER_HPP

#include <string>
#include <vector>

namespace Printer {
    struct Resultado {
        std::string algoritmo;
        std::string tipo;
        int tamanho_n;
        double tempo_medio_ns;
        double desvio_padrao;
    };

    void ExportarParaCSV(const std::vector<Resultado>& resultados, const std::string& filename);
    void header();
    void helper();
}

#endif