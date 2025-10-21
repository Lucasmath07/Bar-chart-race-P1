#ifndef RENDERIZAR_HPP
#define RENDERIZAR_HPP

#include "../BarChart/BarChart.hpp"
#include "../BarItem/BarItem.hpp"
#include "../libs/text_color.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <chrono>
#include <string>
#include "../ValidarArgumentos/validarArgumentos.hpp"
#include "../LeitorDeDados/leitorDeDados.hpp"
#include <thread>
//#include "../RunningOptions/runningoptions.hpp"

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"


class Renderizar{
    private:
        std::vector<BarChart> graficos;
        std::vector<std::pair<std::string, Color::value_t>> categoriaEcor;
        std::string fonte;
        std::string escala;
        std::string titulo;
        int qtd_barras{};
        int qtd_frames{};
        
    public: 
    std::vector<std::pair<std::string, Color::value_t>> associarColors(std::vector<std::string>& categorias);
    inline void printColoredBar(const BarItem& item, unsigned long int valor_maximo, Color::value_t color);
    inline void printLinhaReferencia(unsigned long int &valor_maximo, unsigned long int &valor_minimo);
    void desenharGraficoUnico(BarChart& grafico, std::vector<std::pair<std::string, Color::value_t>>& pares);
    void exibirGrafico();

    void setEscala(const std::string &escala);

    void setFonte(const std::string &fonte);

    void setTitulo(const std::string &titulo);

    std::string getEscala() const;

    std::string getFonte() const;

    std::string getTitulo() const;
    int get_qtd_barras() const;
    void set_qtd_barras(int &n);
    int get_qtd_frames() const;
    void set_qtd_frames(int &n);

    void setGraficos(const std::vector<BarChart> &graficos);
    void setCategoriaEcor(const std::vector<std::pair<std::string, Color::value_t>>& pares);
};
#endif