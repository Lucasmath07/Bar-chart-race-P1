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
#include "ValidarArgumentos/validarArgumentos.hpp"
#include "Renderizar/Renderizar.hpp"
#include "LeitorDeDados/leitorDeDados.hpp"
#include "Funcoes/funcoes.hpp"
#include "help/help.hpp"
#include "BarItem/BarItem.hpp"
#include "BarChart/BarChart.hpp"
#include "Configuracao/configuracao.hpp"


//includes de class
//#include "RunningOptions/runningoptions.hpp"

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
  validarArgumentos validador;
  validador.validar(argc, argv);
  
  Configuracao config;
  config.carregar("../config.ini");


  
  leitorDeDados leitor;
  
  leitor.setConfigurarArquivos(config.getColunas());

  leitor.Atribuircabecalho(validador.getArquivo());
  leitor.LerArquivo(validador.getArquivo());

  Renderizar renderizador;

  int barras = config.getBarras(); //passa primeiro o default
  int frames = config.getFrames();

  //após a leitura da linha de comando, faz a comparação caso o usuário tenha usado -b e -f
  if(validador.getQtdBarras() > 0){
    barras = validador.getQtdBarras();
  }
  if(validador.getQtdFrames() > 0){
    barras = validador.getQtdFrames();
  }
  renderizador.setQtdBarras(barras);
  renderizador.setQtdFrames(frames);

  renderizador.setTitulo(leitor.getTitulo());
  renderizador.setFonte(leitor.getFonte());
  renderizador.setEscala(leitor.getEscala());
  renderizador.setGraficos(leitor.getGraficos());


  
  //std::cin.get();

  std::vector<std::string> categorias;
  std::vector<BarChart> Graficos = leitor.getGraficos(); 
  for(auto& a : Graficos){
    for(auto& i : a.getBars())
    categorias.push_back(i.getCategoria());
  }
  std::sort(categorias.begin(), categorias.end());
  categorias.erase(std::unique(categorias.begin(),categorias.end()), categorias.end());

  auto paresDeCores = renderizador.associarColors(categorias);
  renderizador.setCategoriaEcor(paresDeCores);
  //passar os pares para o categoriaEcor
  ResumoDasInformacoes(validador, leitor);
  std::cin.get();

  renderizador.exibirGrafico();
  

  
  
  
  //o que falta:
  //copiar a indeia de redenrização do exemplo
  //adpatar a função printColoredBar pa receber um BarItem
  return EXIT_SUCCESS;
}
