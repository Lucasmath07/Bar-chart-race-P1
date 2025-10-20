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

#include <cstdio>
#include <cstdlib> // EXIT_SUCCESS
#include <iostream>
#include <string>
#include <algorithm>

//includes de class
#include "RunningOptions/runningoptions.hpp"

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

int main(int argc, char *argv[]){
  //AnimationController animation; //classe
  //Teste da validação dos argumentos:
  std::vector<int> formatacao_arquivo{0,1,3,4}; //o primeiro indice sempre é para o ano
                                                //o segundo indice sempre é para o nome
                                                //o terceiro indice sempre é para o valor
                                                //o quarto indice sempre é para a categoria
  RunningOptions runner;
  runner.setConfigurarArquivos(formatacao_arquivo);
  runner.validar_argumentos(argc, argv);
  runner.Atribuircabecalho(runner.getArquiv0()); //Titulo, fonte, escala
  //runner.setConfigurarArquivos(formatacao_arquivo);
  runner.LerArquivo(runner.getArquiv0());
  runner.ResumoDasInformacoes();
  std::cin.get();
  std::vector<std::string> categorias;
  std::vector<BarChart> Graficos = runner.getGraficos(); 
  for(auto& a : Graficos){
    for(auto& i : a.getBars())
    categorias.push_back(i.getCategoria());
  }
  std::sort(categorias.begin(), categorias.end());
  categorias.erase(std::unique(categorias.begin(),categorias.end()), categorias.end());
  runner.setCategoriaEcor(runner.associate_colors(categorias));
  //passar os pares para o categoriaEcor
  runner.ExibirGrafico();
  

  
  
  
  //o que falta:
  //copiar a indeia de redenrização do exemplo
  //adpatar a função printColoredBar pa receber um BarItem
  return EXIT_SUCCESS;
}
