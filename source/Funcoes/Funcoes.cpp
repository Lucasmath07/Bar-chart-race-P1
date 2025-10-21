
#include "funcoes.hpp"
#include "../ValidarArgumentos/validarArgumentos.hpp"
#include "../LeitorDeDados/leitorDeDados.hpp"

void ResumoDasInformacoes(validarArgumentos& validador, leitorDeDados& leitor){
    std::cout << "Lendo o arquivo: " << validador.getArquivo()  << "\n";
    std::cout << "Processando informações do arquivo" << "\n";
    std::cout << "Nós temos" << leitor.getGraficos().size() << " graficos, cada um com " << validador.getQtdBarras() << " barras" << "\n";
    std::cout << "Velocidade da animação " << validador.getQtdFrames() << "\n";
    std::cout << "Titulo da análise: " << leitor.getTitulo() << "\n";
    std::cout << "Fonte: " << leitor.getFonte() << "\n";
    std::cout << "Nomes das categorias: " << "\n";
    std::cout << "Clique no enter para iniciar..." << "\n";
}