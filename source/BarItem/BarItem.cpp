#include "BarItem.hpp"

// Construtor
BarItem::BarItem(const std::string& n, long int v, const std::string& c) 
    : nome(n), valor(v), categoria(c) {}

std::string BarItem::getNome() const {
    return nome;
}

unsigned long int BarItem::getValor() const {
    return valor;
}

std::string BarItem::getCategoria() const {
    return categoria;
}
