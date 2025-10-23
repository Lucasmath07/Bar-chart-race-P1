#include "configuracao.hpp"
#include "../help/help.hpp"
#include <string>
#include <sstream>
#include <fstream>

    void Configuracao::carregar(const std::string& caminho){
        std::ifstream arquivo(caminho);

        if(!arquivo.is_open()){
            std::cout << "Aviso: não foi possivel abrir arquivo .ini. Usando valores padrão.\n";
            return;
        }
        std::string linha;
        while(std::getline(arquivo, linha)){

            if (linha.empty() || linha[0] == '#' || linha[0] == '['){ //pula linha sem serventia 
                continue;
            }
            std::istringstream iss(linha);
            std::string chave;
            std::string valor;

            if(std::getline(iss,chave, '=') && std::getline(iss, valor)){//copia a chave "nome" e depois copia o restante "o valor" da chave.
                if(chave == "barras"){
                    barras = std::stoi(valor); 
                }
                else if(chave == "frames"){
                    frames = std::stoi(valor);
                }
                else if(chave == "coluna_data"){
                    colunas[0] = std::stoi( valor);
                }
                else if( chave == "coluna_nome"){
                    colunas[1] = std::stoi(valor);
                }
                else if( chave == "coluna_valor"){
                    colunas[2] = std::stoi(valor); 
                }
                else if( chave == "coluna_categoria"){
                    colunas[3] = std::stoi(valor);
                }

            }
        }

    }