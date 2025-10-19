#ifndef BAR_CHART_HPP
#define BAR_CHART_HPP

#include <vector>
#include <string>
#include "../BarItem/BarItem.hpp"

class BarChart {
private:
    std::vector<BarItem> bars;
    //std::string titulo{};
    unsigned short int qtd_total_barras{0};
    std::string data{};
    //std::string fonte{};
    //std::string escala{};

public:
    // Construtor
    BarChart(std::string ano = "");
    
    // Métodos para adicionar dados
    void addDados(BarItem& item);
    void ordenarBarItem(BarChart& BarChart);


    std::string getData() const;
    std::vector<BarItem>& getBars();
    std::string getTitulo() const;
    unsigned short int getQtdTotalBarras() const;
    std::string getFonte() const;
    std::string getEscala() const;

    void setData(const std::string &data);
    //void setEscala(const std::string &escla);
    //void setTitulo(const std::string &titulo);
    //void setFonte(const std::string &fonte);
};

#endif