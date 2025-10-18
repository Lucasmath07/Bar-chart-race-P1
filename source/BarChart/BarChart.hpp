#ifndef BAR_CHART_HPP
#define BAR_CHART_HPP

#include <vector>
#include <string>
#include "../BarItem/BarItem.hpp"

class BarChart {
private:
    std::vector<BarItem> bars;
    std::string titulo{};
    unsigned short int qtd_total_barras{0};
    std::string data{};

public:
    // Construtor
    BarChart(std::string ano = "");
    
    // Métodos para adicionar dados
    void addDados(BarItem& item);
    
    std::string getData() const;
    const std::vector<BarItem>& getBars() const;
    std::string getTitulo() const;
    unsigned short int getQtdTotalBarras() const;
};

#endif