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

#include <cstdlib> // EXIT_SUCCESS
#include <string> 
#include <iostream>

//#include "bcr_am.h"

class RunningOptions{
  unsigned short int qtd_barras{};
  unsigned short int qtd_frames{};
  std::string arquivo;

bool ValidarArgumentoDeTamanho(const std::string &Argumento)
{

  for(size_t i = 0; Argumento.length() > i; i++)
  {
    if(!std::isdigit(Argumento[i]))
    {
      return false;
    }
  }

  return true;
}

  //construtor
  RunningOptions(unsigned short int qb=5, unsigned short int qf=24, std::string caminho = ""){
    qtd_barras=qb;
    qtd_frames=qf;
    arquivo = caminho;
  };
  public:
    void usage(std::string msg){
      std::cout << "Erro: " << msg << "\n";
      
      std::cout << R"(
      Usage: bcr [<options>] <input_data_file>
        Bar Chart Race options:
            -b  <num> Max # of bars in a single char.
                Valid range is [1,15]. Default values is 5.
            -f  <num> Animation speed in fps (frames per second).
                Valid range is [1,24]. Default value is 24.)" << "\n";
    }
    void validar_arqumentos(int argc, char *argv[]){
      char *possivel_arquivo[argc]; //guarda os possiveis arquivos. Tem tamanho arc só por garantia.
      for(int i =1; i < argc; ++i){
        if(argv[i] == "-b" or argv[i] == "-B"){
          //fazer leitura do numero maximo de barras(graficos)
          if(i+1 < argc){
            ++i;
            if(!ValidarArgumentoDeTamanho(argv[i])){
              //reportar erro ou informar uso do default
            }
            qtd_barras = std::stoi(argv[i]);
          }
          //TODO: fazer else
        }
        else if(argv[i] == "-f" or argv[i] == "-F"){
          //fazer leitura da velocidade da animação  
        }
        else{
          possivel_arquivo[i] = argv[i]; //guarda um possivel arquivo para configuração
        }
        

        //chamar verificação para possiveis argumentos

        //se os argumentos forem vazios printar o help 
        //validar argumentos de entrada
        //se os argumentos forem vazios, chamar os construtor default
        //se tiver erros nos argumentos retornar erros
    }
};
class AnimationManager{
public:
  void initialize(){}

  void process(){}

  void update(){}

  void render(){}
private:
};

class AnimationController{};

int main(int argc, char *argv[]){
  AnimationController animation; //classe

  // Parse CLI options or .INI file.
  //animation.initialize(argc, argv);

  // The Game Loop architecture or design pattern.
  //while(not animation.is_over()){
    //animation.process_events();
    //animation.update();
    //animation.render();
  //}

  return EXIT_SUCCESS;
}
