#ifndef BAR_CHART_HPP
#define BAR_CHART_HPP

#include <vector>
#include <string>
#include "../BarItem/BarItem.hpp"

class BarChart {
private:
    std::vector<BarItem> bars;
    //std::string titulo{};
    std::string data{};
    unsigned short int qtd_total_barras{0};
    
    //std::string fonte{};
    //std::string escala{};

public:
    // Construtor
    BarChart(std::string ano = "");
    
    // Métodos para adicionar dados
    /**
     * @brief Adiciona uma barra a este gráfico.
     * @param item O objeto BarItem a ser adicionado.
     */
    void addDados(BarItem& item);
    /**
     * @brief Ordena os objetos BarItem deste gráfico em ordem decrescente de valor.
     * @param BarChart O próprio objeto BarChart a ser ordenado.
     */
    void ordenarBarItem(BarChart& BarChart);
    /**
     * @brief Obtém a data deste gráfico.
     * @return A string da data.
     */
    std::string getData() const;
    /**
     * @brief Obtém uma referência ao vetor de barras (BarItem).
     * @return Uma referência ao vetor std::vector<BarItem>.
     */
    std::vector<BarItem>& getBars();
    /**
     * @brief Obtém o título do gráfico.
     * @return Uma string contendo o título.
     */
    std::string getTitulo() const;
    /**
     * @brief Obtém a quantidade total de barras.
     * @return Uma string contendo o título.
     */
    unsigned short int getQtdTotalBarras() const;
    /**
     * @brief Obtém a fonte.
     * @return Uma string contendo a fonte.
     */
    std::string getFonte() const;
    /**
     * @brief Obtém a fonte.
     * @return Uma string contendo a fonte.
     */
    std::string getEscala() const;
    /**
     * @brief Define a data deste gráfico.
     * @param data A string da data.
     */
    void setData(const std::string &data);
    //void setEscala(const std::string &escla);
    //void setTitulo(const std::string &titulo);
    //void setFonte(const std::string &fonte);
};

#endif