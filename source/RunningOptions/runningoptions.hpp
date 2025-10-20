#ifndef RUNNING_OPTIONS_HPP
#define RUNNING_OPTIONS_HPP

#include "../BarChart/BarChart.hpp"
#include "../libs/text_color.h"
#include <string>
#include <utility>
#include <vector>


class RunningOptions{ //antes analisar se tudo isso não deveria estar no metodo initialize..

  private: //Por padrão a class é privada, mas para deixa mais legivel a tag foi inserida
    unsigned short int qtd_barras{5};
    unsigned short int qtd_frames{24};
    std::string arquivo{};
    std::string titulo{}; //Titulo do grafico
    std::string fonte{}; //fonte do grafico
    std::string escala{}; //escala do grafico
    std::vector<BarChart> graficos; //Conjunto de grafico para exibi na tela
    std::vector<int> configurarArquivo;
    std::vector<std::pair<std::string, Color::value_t>> categoriaEcor; //Aqui vou guarda as categorias, e fazer a associação a uma cor

  public:
    bool ValidarArgumentoDeTamanho(const std::string &Argumento);
    void validar_argumentos(int argc, char *argv[]);
    bool validar_arquivos(std::string& possivel_arquivo);
    void Atribuircabecalho(const std::string caminho);
    void LerArquivo(const std::string caminho);
    void ExibirGrafico();
    void desenharGraficoUnico(BarChart& grafico, std::vector<std::pair<std::string, Color::value_t>>& pares);
    void ResumoDasInformacoes();
    inline void printColoredBar(const BarItem& item,unsigned long int valor_maximo, const Color::value_t color);
    inline void printLinhaReferencia(unsigned long int &valor_maximo, unsigned long int &valor_minimo);
    inline unsigned short int get_qtd_barras(){
      return qtd_barras;
    }
    inline unsigned short int get_qtd_frames(){
      return qtd_frames;
    }
    std::string getArquiv0() const;
    std::string getTitulo() const;
    std::string getFonte() const;
    std::string getEscala() const;
    


    void setTitulo(const std::string &titulo);
    void setFonte(const std::string &fonte);
    void setEscala(const std::string &escala);
    void setGraficos(const std::vector<BarChart> &graficos);
    void setCategoriaEcor(const std::vector<std::pair<std::string, Color::value_t>>& pares);
    void setConfigurarArquivos(const std::vector<int> &set);
    std::vector<int> getConfigurarArquivos();
    std::vector<BarChart> getGraficos() const;
    std::vector<std::pair<std::string, Color::value_t>> associate_colors(std::vector<std::string>& categorias);

};

#endif