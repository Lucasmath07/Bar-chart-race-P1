#ifndef CONFIGURACAO_HPP
#define CONFIGURACAO_HPP

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
/**
 * @brief Classe responsavel por configurar a leitura do arquivo e a animação.
 */
class Configuracao{
private:
    int barras = 5; //valor padrão
    int frames = 24; //valor padrão
    std::vector<int> colunas{0, 1,3,4}; //valor padrão

public:
    /**
     * @brief Configura as variaveis internas com os dados do arquivo .ini.
     * @param caminho Uma referencia do caminho do arquivo .ini.
     */
    void carregar(const std::string& caminho = "config.ini");
    /**
     * @brief Obtém o vetor de inteiros com os indices das colunas.
     * @return O vetor de inteiros.
     */
    std::vector<int> getColunas(){
        return colunas;
    }
    /**
     * @brief Obtém o número de barras do arquivo  passados no arquivo .ini
     * @return A quantidade de barras.
     */
    int getBarras(){
        return barras;
    }
    /**
     * @brief Obtém os frames por segundo (velocidade da animação).
     * @return A quantidade de frames por segundo passados no arquivo .ini.
     */
    int getFrames(){
        return frames;
    }
};
#endif