#include "runningoptions.hpp"
#include "../help/help.hpp"

#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <ostream>
#include <string>
#include <thread>
#include <vector>
#include <sstream>
#include <iomanip>
namespace fs = std::filesystem;




std::string RunningOptions::getArquiv0() const{
    return arquivo;
}
std::vector<int> RunningOptions::getConfigurarArquivos(){
    return configurarArquivo;
}
void RunningOptions::setQtdBarras(int n){
    this->qtd_barras = n;
}
void RunningOptions::setQtdFrames(int n){
    this->qtd_frames = n;
}
void RunningOptions::setArquivo(const std::string& path){
    this->arquivo = path;
}


void RunningOptions::setCategoriaEcor(const std::vector<std::pair<std::string, Color::value_t>>& pares){
    categoriaEcor = pares;
}
void RunningOptions::setConfigurarArquivos(const std::vector<int> &set){
    configurarArquivo = set;
}



void RunningOptions::ResumoDasInformacoes()
{
    std::cout << "Lendo o arquivo: " << arquivo  << "\n";
    std::cout << "Processando informações do arquivo" << "\n";
    std::cout << "Nós temos" << getGraficos().size() << " graficos, cada um com " << get_qtd_barras() << " barras" << "\n";
    std::cout << "Velocidade da animação " << get_qtd_frames() << "\n";
    std::cout << "Titulo da análise: " << getTitulo() << "\n";
    std::cout << "Fonte: " << getFonte() << "\n";
    std::cout << "Nomes das categorias: " << "\n";
    std::cout << "Clique no enter para iniciar..." << "\n";
}
