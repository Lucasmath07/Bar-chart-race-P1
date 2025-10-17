#ifndef RUNNING_OPTIONS_HPP
#define RUNNING_OPTIONS_HPP



#include <string>
#include <vector>

class RunningOptions{ //antes analisar se tudo isso não deveria estar no metodo initialize..

  private: //Por padrão a class é privada, mas para deixa mais legivel a tag foi inserida
    unsigned short int qtd_barras{5};
    unsigned short int qtd_frames{24};
    std::string arquivo{};

  public:
    bool ValidarArgumentoDeTamanho(const std::string &Argumento);
    void validar_argumentos(int argc, char *argv[]);
    bool validar_arquivos(std::string& possivel_arquivo);

    inline unsigned short int get_qtd_barras(){
      return qtd_barras;
    }
    inline unsigned short int get_qtd_frames(){
      return qtd_frames;
    }
};

#endif