#ifndef LEITORDEDADOS_HPP
#define LEITORDEDADOS_HPP

#include <string>
#include <vector>
#include "../BarChart/BarChart.hpp"
#include "../help/help.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include "../ValidarArgumentos/validarArgumentos.hpp"

/**
 * @brief Classe responsável por ler e carregar todos os dados do arquivo de entrada.
 * Esta classe lê o cabeçalho (título, fonte, escala) e o corpo principal
 * do arquivo, processando os registros e criando os objetos BarChart.
 */
class leitorDeDados{
private:
    std::string titulo;
    std::string fonte;
    std::string escala;
    std::vector<BarChart> graficos;
    std::vector<int> configurarArquivo;
public:
    /**
     * @brief Lê o cabeçalho do arquivo (primeiras 3 linhas: título, escala, fonte).
     * @param caminho O caminho do arquivo de dados.
     */
    void Atribuircabecalho(const std::string& caminho);
    /**
     * @brief Lê o corpo principal do arquivo (a partir da 4ª linha).
     * Processa os registros de dados, agrupa-os por data (ano)
     * e cria os objetos BarChart correspondentes, armazenando-os internamente.
     * @param caminho O caminho do arquivo de dados.
     */
    void LerArquivo(const std::string& caminho);
    /**
     * @brief Define a configuração de mapeamento das colunas do arquivo CSV.
     * @param set Um vetor de inteiros indicando os índices das colunas (ano, nome, valor, categoria).
     */
    void setConfigurarArquivos(const std::vector<int> &set);
    /**
     * @brief Define o vetor BarChart que será usado na animação.
     * @param graficos O vetor Barchart a ser animado.
     */
    void setGraficos(const std::vector<BarChart> &graficos);
    /**
     * @brief Obtém a configuração de formatação das colunas.
     * @return O vetor de inteiros com os índices das colunas.
     */
    std::vector<int> getConfigurarArquivos();
    /**
     * @brief Obtém o título do gráfico.
     * @return Uma string contendo o título.
     */
    std::string getTitulo() const;
    /**
     * @brief Obtém a fonte.
     * @return Uma string contendo a fonte.
     */
    std::string getFonte() const;
    /**
     * @brief Obtém a fonte.
     * @return Uma string contendo a fonte.
     */
    std::string getEscala() const;
    /**
     * @brief Obtém todos os BarCharts lidos do arquivo.
     * @return Um vetor de objetos BarChart.
     */
    std::vector<BarChart> getGraficos() const;
    
};
#endif