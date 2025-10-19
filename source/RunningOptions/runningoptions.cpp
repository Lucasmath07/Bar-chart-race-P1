#include "runningoptions.hpp"
#include "../help/help.hpp"

#include <filesystem>
#include <string>
namespace fs = std::filesystem;

bool RunningOptions::ValidarArgumentoDeTamanho(const std::string &Argumento)
{
  for(size_t i = 0; Argumento.length() > i; i++)
  {
    if(!std::isdigit(Argumento[i]))
    {
        usage("Argumento passado não corresponde ao esperado: " + Argumento + " , Por favor verifique o argumento.");
      //return false;
    }
  }
  return true;
}

void RunningOptions::validar_argumentos(int argc, char *argv[]){

    for(int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if(arg[0] == '-')
        {
            if(arg[1] == 'b' or arg[1] == 'B')
            {
                if(i + 1 < argc)
                {
                    i++;
                    if(ValidarArgumentoDeTamanho(argv[i]))
                    {
                        this->qtd_barras = std::stoi(argv[i]);
                        continue;
                    }
                    usage("Argumento de numeração errado após o: " + arg);
                }
                else
                {
                    usage("faltou argumento para seta a quantidade de barras");
                }
            }
            else if(arg[1] == 'f' or arg[1] == 'F')
            {
                if(i + 1 < argc)
                {
                    i++;
                    if(ValidarArgumentoDeTamanho(argv[i]))
                    {
                        this->qtd_frames = std::stoi(argv[i]);
                        continue;
                    }
                    usage("Argumento de numeração errado após o: " + arg);
                }
            }
            else 
            {
                usage("Argumento desconhecido: " + arg);
            }
        }
        else
        {
            if(validar_arquivos(arg))
            {
                this->arquivo = arg;
            }
        } 
    }
}

//Nem preciso dessa função
bool RunningOptions::validar_arquivos(std::string& possivel_arquivo){
    std::string arquivo_valido;

    fs::path verificar{possivel_arquivo}; //objeto path para usar funçoes da biblioteca filesystem
    
    if(fs::is_regular_file(verificar))
    {
        return true;
    }
    else {
        usage("Não foi possivel ler nenhum arquivo");
    }
    return false;
};

void RunningOptions::setEscala(const std::string &escala){
    this->escala = escala;
}

void RunningOptions::setFonte(const std::string &fonte){
    this->fonte = fonte;
}

void RunningOptions::setTitulo(const std::string &titulo){
    this->titulo = titulo;
}

std::string RunningOptions::getEscala() const{
    return escala;
}

std::string RunningOptions::getFonte() const{
    return fonte;
}

std::string RunningOptions::getTitulo() const{
    return titulo;
}