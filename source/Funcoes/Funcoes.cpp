
#include "funcoes.hpp"
#include "../ValidarArgumentos/validarArgumentos.hpp"
#include "../LeitorDeDados/leitorDeDados.hpp"
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

void ResumoDasInformacoes(validarArgumentos& validador, leitorDeDados& leitor, std::vector<std::string> &categorias){
    std::cout << "Lendo o arquivo: " << validador.getArquivo()  << "\n";
    std::cout << "Processando informações do arquivo..." << "\n";
    std::cout << "Nós temos " << leitor.getGraficos().size() << " graficos, cada um com " << validador.getQtdBarras() << " barras" << "\n";
    std::cout << "Velocidade da animação: " << validador.getQtdFrames() << "\n";
    std::cout << "Titulo da análise: " << leitor.getTitulo() << "\n";
    std::cout << "Fonte: " << leitor.getFonte() << "\n";
    std::cout << "Nomes das categorias: ";
    for(size_t i = 0; categorias.size() > i; i++)
    {
        std::cout << categorias[i];
        if(i + 1 == categorias.size())
        {
            std::cout << " .";
            break;
        }
        std::cout << " ,";
    }
    std::cout <<"\n";
    std::cout << "Clique no enter para iniciar...";
    std::cin.get();
}