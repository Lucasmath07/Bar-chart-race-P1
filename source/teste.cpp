#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <vector>
#include <string>

// Códigos de escape ANSI para cores
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"

void printColoredBar(int value, const std::string& color, int maxWidth = 50) {
    int barWidth = (value * maxWidth) / 100; // Assume valores de 0-100
    
    std::cout << color;
    for (int i = 0; i < barWidth; i++) {
        std::cout.flush() << "█";
    }
    std::cout << RESET << " " << value << "%" << std::endl;
}

int main() {
    //std::vector<int> values = {75, 50, 90, 30, 60};
    std::vector<std::vector<int>> Barras;
    Barras = {{50, 10, 30},{100, 50, 20},{30, 50, 20}};
    std::vector<std::string> colors = {GREEN, BLUE, YELLOW, RED, CYAN};
    
    for (size_t i = 0; i < Barras.size(); i++) {
        std::cout << "\033[2J\033[1;1H";
        std::sort(Barras[i].begin(), Barras[i].end(), 
        [] (int a, int b) {return a > b;}  );
        for(size_t ix = 0; ix < 3; ix++)
        {
            printColoredBar(Barras[i][ix], colors[rand() % 5]);
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "\r";
    }
    
    return 0;
}