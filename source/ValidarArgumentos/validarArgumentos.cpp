#include "validarArgumentos.hpp"


namespace fs = std::filesystem;


bool validarArgumentos::ValidarArgumentoDeTamanho(const std::string &Argumento) //valida o argumento de tamanho passado depois do -f e -b.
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

void validarArgumentos::validar(int argc, char *argv[]){ //valida os argumentos da entrada.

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
                        this->qtdBarras = std::stoi(argv[i]);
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
                        this->qtdFrames = std::stoi(argv[i]);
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
            if(validarArquivos(arg))
            {
                this->arquivo = arg;
            }
        } 
    }
}
bool validarArgumentos::validarArquivos(std::string& possivel_arquivo){
    std::string arquivo_valido;

    fs::path verificar{possivel_arquivo}; //objeto path para usar funçoes da biblioteca filesystem
    
    if(fs::is_regular_file(verificar)) //verifica se é um arquivo
    {
        return true;
    }
    else {
        usage("Não foi possivel ler nenhum arquivo");
    }
    return false;
};

int validarArgumentos::getQtdBarras() const{
     return qtdBarras;
}
int validarArgumentos::getQtdFrames() const{
    return qtdFrames;
}
std::string validarArgumentos::getArquivo() const{
    return arquivo; 
}
void validarArgumentos::setQtdBarras(int &n){
    qtdBarras = n;
}
void validarArgumentos::setQtdFrames(int &n){
    qtdFrames = n;
}