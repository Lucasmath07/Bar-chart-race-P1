#ifndef LEITORDEDADOS_HPP
#define LEITORDEDADOS_HPP

#include <string>
#include <vector>
#include "../BarChart/BarChart.hpp"
#include "../help/help.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include "../ValidarArgumentos/validarArgumentos.hpp"

class leitorDeDados{
private:
    std::string titulo;
    std::string fonte;
    std::string escala;
    std::vector<BarChart> graficos;
    std::vector<int> configurarArquivo;
public:
    void Atribuircabecalho(const std::string& caminho);
    void LerArquivo(const std::string& caminho);
    void setConfigurarArquivos(const std::vector<int> &set);
    void setGraficos(const std::vector<BarChart> &graficos);
    std::vector<int> getConfigurarArquivos();
    std::string getTitulo() const;
    std::string getFonte() const;
    std::string getEscala() const;
    std::vector<BarChart> getGraficos() const;
    
};
#endif