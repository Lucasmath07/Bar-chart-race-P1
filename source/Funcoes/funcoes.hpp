#ifndef  FUNCOES_HPP
#define  FUNCOES_HPP
#include "../ValidarArgumentos/validarArgumentos.hpp"
#include "../LeitorDeDados/leitorDeDados.hpp"
/**
 * @brief Imprime o resumo das informações (Quatidade de barras, frames, nome do arquivo, catogorias...).
 * @param validador Objeto validarArgumentos com dados dos argumentos de linha de comando.
 * @param leitor Objeto leitorDeDados com os dados do arquivo lido.
 */
void ResumoDasInformacoes(validarArgumentos& validador, leitorDeDados& leitor, std::vector<std::string> &categorias);

#endif