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
#include <algorithm>
#include <vector>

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

// void TresPrimeiraLinhas(std::string &titulo, std::string &escala, std::string &fonte, const std::string caminho)
// {
//     std::ifstream arv(caminho);
//     if(not arv.is_open())
//     {
//         usage("Problema para abrir o arquivo");
//     }
//     unsigned short int i = 0;
//     std::string linha;
//     while(std::getline(arv, linha) and 3 > i)
//     {
//         switch (i) {
//             case 0 : titulo = linha;
//             case 1 : escala = linha;
//             case 2 : fonte = linha; 
//         }
//         i++;
//     }
//     arv.close();
// }

std::vector<BarChart> LerAparti(const std::string caminho)
{

    int ComeceALeituraApartir = 3;
    std::ifstream arquivo(caminho);
    if(not arquivo.is_open())
    {
        usage("Mensagem de erro, não conseguiu abrir o arquivo");
    }
    std::string linha{};
    std::string titulo{}, escala{}, fonte{};
    while(std::getline(arquivo, linha) and ComeceALeituraApartir > 0)
    {
        switch (ComeceALeituraApartir) {
            case 3 : titulo = linha;
            case 2 : escala = linha;
            case 1 : fonte = linha; 
        }
        ComeceALeituraApartir--;
    }

    std::vector<BarChart> GraficoGeral;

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
            GraficoAtual.setEscala(escala);
            GraficoAtual.setFonte(fonte);
            GraficoAtual.setTitulo(titulo);
            GraficoGeral.push_back(GraficoAtual);
        }
    }

    return GraficoGeral;
}

int main(int argc, char *argv[]){
  //AnimationController animation; //classe
  //Teste da validação dos argumentos:
  RunningOptions runner;
  runner.validar_argumentos(argc, argv);
  std::cout << runner.get_qtd_barras() << " " << runner.get_qtd_frames() << "\n";


  std::string titulo{};
  std::string fonte{};
  std::string escala{};
  //TresPrimeiraLinhas(titulo, escala, fonte, "testador.txt");

  std::vector<BarChart> Grafico = LerAparti("testador.txt");
  auto first = Grafico.begin();

  while(first != Grafico.end())
  {
    std::cout << first->getData() << "\n";
    std::sort(first->getBars().begin(), first->getBars().end(), [] (BarItem a, BarItem b) {return a.getValor() > b.getValor();}  );
    auto dados = first->getBars();
    for(BarItem i : dados){
        std::cout << i.getValor() << "\n";
    }
    std::cout << "\n";
    ++first;
  }
  //o que falta:
  //copiar a indeia de redenrização do exemplo
  //adpatar a função printColoredBar pa receber um BarItem
  return EXIT_SUCCESS;
}
