#ifndef BAR_ITEM_HPP
#define BAR_ITEM_HPP

#include <string>

class BarItem {
private:
    std::string nome{""};
    long int valor{};
    std::string categoria{};

public:
    // Construtor
    BarItem(const std::string& n, long int v, const std::string& c);
    
    std::string getNome() const;
    long int getValor() const;
    std::string getCategoria() const;
    
};

#endif