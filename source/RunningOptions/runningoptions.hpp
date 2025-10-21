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
   
    //std::string escala{}; //escala do grafico
    
    std::vector<int> configurarArquivo;
    std::vector<std::pair<std::string, Color::value_t>> categoriaEcor; //Aqui vou guarda as categorias, e fazer a associação a uma cor

  public:
    
  
  
   
    void ResumoDasInformacoes();
    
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

    void setQtdBarras(int n);
    void setQtdFrames(int n);
    void setArquivo(const std::string& path);

};

#endif