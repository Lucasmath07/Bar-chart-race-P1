#include "help.hpp"
#include <iostream>
#include <fstream>

// Função que exibe a mensagem de ajuda do programa
void usage( std::string_view Msg)
{
 // Se foi passada uma mensagem de erro, exibe e termina o programa
  if(not Msg.empty())
  {
    std::cout << "Mensagem de erro";
    exit(EXIT_FAILURE);
  }
   // Abre o arquivo de ajuda
  std::ifstream help;
  std::string palavra{};
  help.open("./help/HelpFile.txt");
    // Exibe o manual página por página
  std::cout << "The manual page" << '\n';
  while (getline(help,palavra)) {
    std::cout << palavra << '\n';
  }

    // Termina o programa após mostrar a ajuda
  exit(EXIT_FAILURE);
}