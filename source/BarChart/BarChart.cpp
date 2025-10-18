#include "BarChart.hpp"
#include <string>

// Construtor
BarChart::BarChart(std::string ano) 
    : data{ano}, qtd_total_barras(0), titulo("") {}

void BarChart::addDados(BarItem& item) {
    bars.push_back(item);
}

std::string BarChart::getData() const {
    return data;
}

const std::vector<BarItem>& BarChart::getBars() const {
    return bars;
}

std::string BarChart::getTitulo() const {
    return titulo;
}

unsigned short int BarChart::getQtdTotalBarras() const {
    return qtd_total_barras;
}