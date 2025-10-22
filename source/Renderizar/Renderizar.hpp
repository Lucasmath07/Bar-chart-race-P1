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

/**
 * @brief Classe responsável por toda a renderização da animação do gráfico.
 * * Armazena os dados necessários para a exibição (gráficos, cores, título) 
 * e contém os métodos para o loop de animação e o desenho de cada barra.
 */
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
    /**
     * @brief Associa uma cor para cada categoria de dados.
     * @param categorias Um vetor com os nomes únicos das categorias.
     * @return Um vetor de pares (categoria, cor).
     */
    std::vector<std::pair<std::string, Color::value_t>> associarColors(std::vector<std::string>& categorias);
    /**
     * @brief Imprime  uma única barra colorida.
     * @param item O obejeto BarItem a ser impresso.
     * @param valor_maximo O maior valor do gráfico atual.
     * @param valor_minimo O menor valor do gráfico atual.
     * @param color O valor da cor a ser usada.
     */
    inline void printColoredBar(const BarItem& item, unsigned long int valor_maximo, Color::value_t color);
    /*
     * @brief Imprime a linha e referencia no eixo X com escala de valores.
     * @param valor_maximo O maior valor do gráfico atual.
     * @param valor_minimo O menor valor do gráfico atual.
     */
    inline void printLinhaReferencia(unsigned long int &valor_maximo, unsigned long int &valor_minimo);
     /**
     * @brief Desenha um único quadro (frame) da animação no console (um único gráfico), cabeçalho, barras e rodapé.
     * @param grafico O objeto BarChart contendo os dados do quadro atual.
     * @param pares O mapa de cores (categoria, cor).
     */
    void desenharGraficoUnico(BarChart& grafico, std::vector<std::pair<std::string, Color::value_t>>& pares);
    /**
     * @brief Inicia o loop principal da animação.
     * Limpa o console e itera por todos os BarCharts,
     * chamando desenharGraficoUnico() para cada um com um delay para controlar a velocidade da animação.
     */
    void exibirGrafico();
    /**
     * @brief Define a escala.
     * @param escala A string contendo a escala.
     */
    void setEscala(const std::string &escala);
    /**
     * @brief Define a fonte.
     * @param escala A string contendo a fonte.
     */
    void setFonte(const std::string &fonte);
    /**
     * @brief Define o título.
     * @param escala A string contendo o título.
     */
    void setTitulo(const std::string &titulo);
    /**
     * @brief Obtém a escala.
     * @return Uma string contendo a escala.
     */
    std::string getEscala() const;
    /**
     * @brief Obtém a fonte.
     * @return Uma string contendo a fonte.
     */
    std::string getFonte() const;
    /**
     * @brief Obtém o título do gráfico.
     * @return Uma string contendo o título.
     */
    std::string getTitulo() const;
    /**
     * @brief Obtém a quantidade de barras por gráfico.
     * @return A quantidade de barras (5 por padrão).
     */ 
    int getQtdBarras() const;
    /**
     * @brief Define a quantidade de barras.
     * @param n Quantidade de barras.
     */
    void setQtdBarras(int &n);
    /**
     * @brief Obtém a quantidade de frames por segundo (velocidade da animação).
     * @return A quantidade de frames (24 por padrão).
     */
    int getQtdFrames() const;
    /**
     * @brief Define a quantidade de frames.
     * @param n Quantidade de frames.
     */
    void setQtdFrames(int &n);
    /**
     * @brief Define o vetor BarChart que será usado na animação.
     * @param graficos O vetor Barchart a ser animado.
     */
    void setGraficos(const std::vector<BarChart> &graficos);
    /**
     * @brief Define o vetor de pares de categorias associadas a cores.
     * @param pares O vetor de pares (categoria, cor).
     */
    void setCategoriaEcor(const std::vector<std::pair<std::string, Color::value_t>>& pares);
};
#endif