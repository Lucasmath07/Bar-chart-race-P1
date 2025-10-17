#ifndef HELP_HPP
#define HELP_HPP

#include <cstdlib>
#include <string_view>

/**
 * @brief Exibe a mensagem de ajuda e uso do programa
 * 
 * Esta função mostra as instruções de uso do programa na saída padrão.
 * Se uma mensagem for fornecida, exibe-a como erro antes de mostrar a ajuda.
 * 
 * @param Msg Mensagem de erro opcional a ser exibida antes da ajuda
 * 
 * @note A função sempre termina a execução do programa após exibir a ajuda
 * @see RunningOpt
 */
void usage(std::string_view Msg = "");

#endif