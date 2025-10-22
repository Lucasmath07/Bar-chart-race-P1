#ifndef BAR_ITEM_HPP
#define BAR_ITEM_HPP

#include <string>
/**
 * @brief Representa uma única barra no gráfico.
 * Esta é a unidade de dados fundamental, contendo o nome,
 * o valor e a categoria.
 */
class BarItem {
private:
    std::string nome{""};
    unsigned long int valor{};
    std::string categoria{};

public:
    // Construtor
    BarItem(const std::string& n, long int v, const std::string& c);
    /**
     * @brief Obtém o nome da barra.
     * @return Uma string com o nome da barra.
     */
    std::string getNome() const;
    /**
     * @brief Obtém o valor da barra.
     * @return O valor.
     */
    unsigned long int getValor() const;
    /**
     * @brief Obtém a categoria da barra.
     * @return Uma string contendo a categoria.
     */
    std::string getCategoria() const;
    
};

#endif