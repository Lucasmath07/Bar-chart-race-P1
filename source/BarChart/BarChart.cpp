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

std::string BarChart::getEscala() const{
    return escala;
}

std::string BarChart::getFonte() const{
    return fonte;
}

void BarChart::setData(const std::string &data){
    this->data = data;
}

void BarChart::setEscala(const std::string &escala)
{
    this->escala = escala;
}

void BarChart::setFonte(const std::string &fonte)
{
    this->fonte = fonte;
}

void BarChart::setTitulo(const std::string &titulo)
{
    this->titulo = titulo;
}