#include "./runningoptions.hpp"
#include "../help/help.hpp"


#include <iostream>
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
    std::string possivel_arquivo{}; //guarda os possiveis arquivos. Tem tamanho arc só por garantia.

    for(int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if(arg == "-b" or arg == "-B")
        {
            //fazer leitura do numero maximo de barras(graficos)
            if(i+1 < argc)
            {
                ++i;
                if(!ValidarArgumentoDeTamanho(argv[i]))
                {
                    //reportar erro ou informar uso do default
                    std::cout << "Usando tamanho padrão: 5\n";
                }
                qtd_barras = std::stoi(argv[i]);
                continue;
            } 
            else
            {
                usage("faltou tamanho");
            }
        }
        else if(arg == "-f" or arg == "-F")
        {
            if(i+1 < argc){
                ++i;
                if(!ValidarArgumentoDeTamanho(argv[i]))
                {
                    //reportar erro ou informar uso do default
                    std::cout << "Usando tamanho padrão: 5\n";
                }

                qtd_frames = std::stoi(argv[i]);
                continue;
            } 
            else
            {
                usage("faltou tamanho");
            }
        }
        else
        {
            possivel_arquivo = arg; //guarda um possivel arquivo
            if( validar_arquivos(possivel_arquivo))
            {
                arquivo = possivel_arquivo;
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
