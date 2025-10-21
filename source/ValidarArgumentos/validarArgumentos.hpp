#ifndef VALIDARARGUMENTOS_HPP
#define VALIDARARGUMENTOS_HPP
#include <string>
#include <vector>
#include <filesystem>
#include "../help/help.hpp"

class validarArgumentos{
    private:
    int qtd_barras{5};
    int qtd_frames{24};
    std::string arquivo;

    bool ValidarArgumentoDeTamanho(const std::string &Argumento);
    bool validarArquivos(std::string &possivel_arquivo);
    

    public:
    void validar(int argc, char *argv[]);

    int getQtdBarras() const;
    int getQtdFrames() const;
    std::string getArquivo() const;
    
};
#endif