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
#include <vector>
#include <filesystem>

//#include "bcr_am.h"
namespace fs = std::filesystem;

#include "./help/help.hpp"
#include "RunningOptions/runningoptions.hpp"
/*class RunningOptions{ //antes analisar se tudo isso não deveria estar no metodo initialize..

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
 // RunningOptions(unsigned short int qb=5, unsigned short int qf=24, std::string caminho = ""){
   // qtd_barras=qb;
    //qtd_frames=qf;
    //arquivo = caminho;
  //};
  public:
    void validar_argumentos(int argc, char *argv[]){
      std::vector<std::string> possivel_arquivo; //guarda os possiveis arquivos. Tem tamanho arc só por garantia.

      for(int i = 1; i < argc; ++i){

        std::string arg = argv[i];
        if(arg == "-b" or arg == "-B"){
          //fazer leitura do numero maximo de barras(graficos)
          if(i+1 < argc){
            ++i;
            if(!ValidarArgumentoDeTamanho(argv[i])){
              //reportar erro ou informar uso do default
              std::cout << "Usando tamanho padrão: 5\n";
            }
            qtd_barras = std::stoi(argv[i]);
            continue;
          } else{
            usage("faltou tamanho");
          }
          
          //TODO: fazer else
        }
        else if(arg == "-f" or arg == "-F"){
          
          if(i+1 < argc){
            ++i;
            if(!ValidarArgumentoDeTamanho(argv[i])){
              //reportar erro ou informar uso do default
              std::cout << "Usando tamanho padrão: 5\n";
            }
            qtd_frames = std::stoi(argv[i]);
            continue;
          } else{
            usage("faltou tamanho");
          }
        }
        else{
          possivel_arquivo.push_back(arg); //guarda um possivel arquivo
        }
        validar_arquivos(possivel_arquivo); //vai fazer a validação dos arquivos 


        //chamar verificação para possiveis argumentos

        //se os argumentos forem vazios printar o help 
        //validar argumentos de entrada
        //se os argumentos forem vazios, chamar os construtor default
        //se tiver erros nos argumentos retornar erros
      }
    }
    void validar_arquivos(std::vector<std::string>& possivel_arquivo){
      auto first{possivel_arquivo.begin()};
      auto last{possivel_arquivo.end()};
      std::string arquivo_valido;
      bool tem_arquivo_valido{false};

      while(first != last){
        fs::path verificar{*first}; //objeto path para usar funçoes da biblioteca filesystem
        
       // if(fs::exists(verificar)){ //retorna um booleano se o caminho exite realmente
          if(fs::is_regular_file(verificar)){
            tem_arquivo_valido = true;
            arquivo = *first; //caso sempre haja somente um arquivo valido
            break;
            //entrar na pasta
          }
          //else if(fs::is_directory(verificar)){ //só precisa de um arquivo valido???
            //precisa???
            //caso precise 
          //}
        
        ++first;

      }
      if(!tem_arquivo_valido){
        usage("Não foi possivel ler nenhum arquivo");
      }

    }
    unsigned short int get_qtd_barras(){
      return qtd_barras;
    }
    unsigned short int get_qtd_frames(){
      return qtd_frames;
    }

private:
  unsigned short int qtd_barras{};
  unsigned short int qtd_frames{};
  std::string arquivo;
};*/

class AnimationManager{
public:
  void initialize(){}

  void process(){}

  void update(){}

  void render(){}
private:
};

class AnimationController{};


struct BarItem{
     std::string nome;
    unsigned short int valor;
     std::string categoria;

    //construtor
    
    BarItem(const std::string n, unsigned short int v, const std::string c) : 
    nome(n), valor(v), categoria(c){}
};
using Pointer = BarItem* ;
class BarChart{
public:
    //construtor
    BarChart(unsigned short int ano=0) : data(ano) {}
    void add_dados(BarItem& s){
        bars.push_back(s);
    }
    size_t get_size_bars(){
        return bars.size();
    }
    unsigned short int get_data(){
        return data;
    }
    std::vector<BarItem>& get_bars(){
        return bars;
    }

private:
std::vector<BarItem> bars;
std::string titulo;
unsigned short int qtd_total_barras;
unsigned short int data;
};

int main(int argc, char *argv[]){
  //AnimationController animation; //classe
  //Teste da validação dos argumentos:
  /*RunningOptions runner;
  runner.validar_argumentos(argc, argv);
  std::cout << runner.get_qtd_barras() << " " << runner.get_qtd_frames() << "\n";
  */

  //teste do funcionamento das classes:
  BarItem cidade("Natal",10,"Nordste");
  BarItem cidade2("Fortaleza",9,"Nordeste");
  BarItem cidade3("São Paulo",20,"Sudeste");
  BarChart ano_2025(2025);
  ano_2025.add_dados(cidade);
  ano_2025.add_dados(cidade2);
  ano_2025.add_dados(cidade3);
  
  std::vector<BarChart> anos;
  anos.push_back(ano_2025);
  auto first = anos.begin();
  auto last = anos.end();

  for(auto& chart : anos){
      std::cout << "Ano: " << chart.get_data() << "\n";

      for(auto& item : chart.get_bars()){
          std::cout << item.categoria << "\n";
      }
  }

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
