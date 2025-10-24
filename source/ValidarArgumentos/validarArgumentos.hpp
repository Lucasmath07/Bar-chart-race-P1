#ifndef VALIDARARGUMENTOS_HPP
#define VALIDARARGUMENTOS_HPP
#include <string>
#include <vector>
#include <filesystem>
#include <iostream>
#include <cstdlib>
#include <cctype>
#include "../help/help.hpp"

/**
 * @brief Classe responsável por validar e processar os argumentos da linha de comando.
 * * Esta classe analisa os argumentos passados para o programa (argc, argv),
 * valida e armazena internamente a quantidade de barras, a velocidade da animação (frames) e o caminho do arquivo de dados.
 */
class validarArgumentos{
    private:
    int qtdBarras{0};
    int qtdFrames{0};
    std::string arquivo;
    /**
     * @brief Valida se um argumento de string contém apenas dígitos.
     * @param Argumento A string a ser validada.
     * @return true se contiver apenas dígitos, false caso contrário (chama usage() em caso de falha).
     */
    bool ValidarArgumentoDeTamanho(const std::string &Argumento);
    /**
     * @brief Valida se o caminho do arquivo fornecido existe e é um arquivo regular.
     * @param possivelArquivo O caminho do arquivo a ser verificado.
     * @return true se o arquivo for válido, false caso contrário (chama usage() em caso de falha).
     */
    bool validarArquivos(std::string &possivelArquivo);
    

    public:
    /**
     * @brief Analisa os argumentos passados na linha de comando (argc, argv).
     * * Itera sobre os argumentos, identifica as flags (-b, -f), os digitos após as flags, o nome do arquivo,
     * e armazena os valores internamente.
     * @param argc O contador de argumentos.
     * @param argv O vetor de argumentos.
     */
    void validar(int argc, char *argv[]);
    /**
     * @brief Obtém a quantidade de barras por gráfico.
     * @return A quantidade de barras (5 por padrão).
     */
    int getQtdBarras() const;
    /**
     * @brief Obtém a quantidade de frames por segundo (velocidade da animação).
     * @return A quantidade de frames (padrão 24).
     */
    int getQtdFrames() const;
    /**
     * @brief Obtém o caminho do arquivo de dados.
     * @return O caminho do arquivo.
     */
    std::string getArquivo() const;
    /**
     * @brief Define a quantidade de barras.
     * @param n Quantidade de barras.
     */
    void setQtdBarras(int &n);
    /**
     * @brief Define a quantidade de frames.
     * @param n Quantidade de frames.
     */
    void setQtdFrames(int &n);
    
};
#endif