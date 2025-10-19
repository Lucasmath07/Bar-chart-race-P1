/** @file main.cpp
 *
 * @description
 * This program implements a bar char race animation.
 *
 * ===========================================================================
 * @license
 *
 * This file is part of BAR_CHART_RACE project.
 *
 * BAR_CHART_RACE is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * BAR_CHART_RACE is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with BARCHART RACE.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Copyright (C) 2021-2024 Selan R. dos Santos.
 * ===========================================================================
 *
 * @author	Selan R dos Santos, <selan.santos@ufrn.br>
 * @date	2021
 *
 * @remark On 2021-09-19 changed ...
 */

#include <cstddef>
#include <cstdio>
#include <cstdlib> // EXIT_SUCCESS
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <thread>
#include <random>
#include <iomanip>


//includes de class
#include "RunningOptions/runningoptions.hpp"
#include "./BarChart/BarChart.hpp"
#include "./BarItem/BarItem.hpp"
#include "help/help.hpp"

class AnimationManager{
public:
  void initialize(){}

  void process(){}

  void update(){}

  void render(){}
private:
};

class AnimationController{};

//using Pointer = BarItem* ;

void TresPrimeiraLinhas(RunningOptions &runner ,const std::string caminho)
{
    std::ifstream arv(caminho);
    if(not arv.is_open())
    {
        usage("Problema para abrir o arquivo");
    }
    unsigned short int i = 0;
    std::string linha;
    while(std::getline(arv, linha) and 3 > i)
    {
        switch (i) {
            case 0 : runner.setTitulo(linha);
            case 1 : runner.setEscala(linha);
            case 2 : runner.setFonte(linha);
        }
        i++;
    }
    arv.close();
}

std::vector<BarChart> LerAparti(const std::string caminho)
{

    int ComeceALeituraApartir = 3;
    std::ifstream arquivo(caminho);
    if(not arquivo.is_open())
    {
        usage("Mensagem de erro, não conseguiu abrir o arquivo");
    }

    std::string linha{};
    //std::string titulo{}, escala{}, fonte{};
    while(std::getline(arquivo, linha) and ComeceALeituraApartir > 0)
    {
        ComeceALeituraApartir--;
    }

    std::vector<BarChart> GraficoGeral; //Lugar onde vou guarda o conjunto de graficos, que por sua vez há um conjunto de barra

    size_t qtd_registro_por_linha{0};
    while(getline(arquivo, linha))
    {   
        if(linha.empty())
        {
            continue;
        }
        if(linha.find(",") == linha.npos)
        {
            qtd_registro_por_linha = stoi(linha);
        }

        std::string DataRegistro{""};
        if(qtd_registro_por_linha != 0)
        {
            BarChart GraficoAtual;
            while(getline(arquivo, linha) and qtd_registro_por_linha > 0)
            {
                qtd_registro_por_linha--;
                std::stringstream ss(linha);
                std::string ano_string{}; //Ano do registro
                std::string label{}; //etique do registro
                std::string pula{}; //Só pra pular
                std::string valor{}; //Valor do registro
                std::string categoria{}; //Categoria do registro
        
                std::getline(ss, ano_string, ','); 
                DataRegistro = ano_string; //
                std::getline(ss, label, ',');
                std::getline(ss, pula, ',');
                std::getline(ss, valor, ',');

                long int valor_int = std::stoi(valor);
                std::getline(ss, categoria);
                BarItem RegistroDaLinha(label,valor_int,categoria);
                GraficoAtual.addDados(RegistroDaLinha);
            }
            GraficoAtual.setData(DataRegistro);
            // GraficoAtual.setEscala(escala);
            // GraficoAtual.setFonte(fonte);
            // GraficoAtual.setTitulo(titulo);
            GraficoGeral.push_back(GraficoAtual);
        }
    }

    return GraficoGeral;
}





















// Códigos de escape ANSI para cores
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"

void printColoredBar(const BarItem& item,const std::string& color, int valor_maximo, int maxWidth = 50) {
    int barWidth = (item.getValor() * maxWidth) / valor_maximo; //do jeito que está ele evita estouro do grafico e vai modelando a partir do maior valor
    barWidth = std::min(barWidth, maxWidth);  //evita estouro na largura
    const int largura_nome = 18;
    std::cout << std::left <<  std::setw(largura_nome) <<item.getNome() <<"|";
    //std::cout << color;
    
    for (int i = 0; i < barWidth; i++) {
        std::cout << "█";
    }
    std::cout << RESET << " " << item.getValor() << std::endl;
}







int main(int argc, char *argv[]){
  //AnimationController animation; //classe
  //Teste da validação dos argumentos:
  RunningOptions runner;
  runner.validar_argumentos(argc, argv);
  std::cout << runner.get_qtd_barras() << " " << runner.get_qtd_frames() << "\n";

  TresPrimeiraLinhas(runner, "testador.txt");
  std::vector<BarChart> Grafico = LerAparti("testador.txt");

  auto first = Grafico.begin();

  while(first != Grafico.end())
  {
    std::system("clear"); //para limpar o terminal
    
    first->ordenarBarItem(*first);
    auto dados = first->getBars();
    std::vector<std::string> colors  = {GREEN, BLUE, YELLOW, RED, CYAN, MAGENTA};
    std::cout << runner.getTitulo() << "\n";
    std::cout << runner.getFonte() << "\n";
    std::cout << "\n"<< "Ano: "<<first->getData() << "\n\n";
    int colors_index = 0;
    int valor_maximo = 0;
    for(BarItem& b : dados){
        if(b.getValor() > valor_maximo){
            valor_maximo = b.getValor(); //pega o valor maximo da barra pra usar no print (evitar estouro)
        }
    }
    for(BarItem& i : dados){
        //std::cout << i.getValor() << "\n";
        printColoredBar(i, colors[ colors_index % colors.size()],valor_maximo);
        std::cout << "\n"; //ver formatação melhor para organizar a distancia vertical
        colors_index++;
        
    }
    //std::cout << "\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(120));
    ++first;
    
    
  }
  
  //o que falta:
  //copiar a indeia de redenrização do exemplo
  //adpatar a função printColoredBar pa receber um BarItem
  return EXIT_SUCCESS;
}
