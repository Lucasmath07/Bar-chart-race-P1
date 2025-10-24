

#include "Renderizar.hpp"
#include <iomanip>
#include <iostream>
#include <thread>
#include <chrono>

inline void Renderizar::printColoredBar(const BarItem& item, unsigned long int valorReferencia, Color::value_t color){
    int maxWidth = 80;
    int barWidth = (item.getValor() * maxWidth) / valorReferencia; //do jeito que está ele evita estouro do grafico e vai modelando a partir do maior valor
    //barWidth = std::min(barWidth, maxWidth);  //evita estouro na largura
    //const int larguraNome = 18;
    //std::cout << std::left <<  std::setw(larguraNome) <<item.getNome() << "|";
    //std::cout << color;
    std::cout << std::left << "\033[" << color << "m";
    for (int i = 0; i < barWidth; i++){
        std::cout << "█";
    }
    std::cout << " " << item.getNome();
    std::cout << RESET << " ( "<< item.getValor() << " ) "<< "\033[K" << "\n";

} 

inline void Renderizar::printLinhaReferencia(unsigned long int &valorReferencia, unsigned long int &valor_minimo){
    int maxWidth{80};
    //const int larguraNome = 18;
    unsigned short int qtdReferencias = 6;
    const int espacamento = maxWidth/qtdReferencias; 
    const int incremento = valorReferencia/qtdReferencias; //valor da diferença entre os pontos de referencia
    const int restante = maxWidth%qtdReferencias; //para saber quanto falta para completar a linha

    std::cout << std::left;
    for(unsigned short int i = 0; i < qtdReferencias; ++i){
        std::cout << "+" << std::string(espacamento-1, '-');
    }
    //std::cout << "\n" << "+" << std::string(maxWidth - 2, '-') << ">" << "\n"; //linha
    std::cout << std::string(restante-1,'-') << ">" << "\n";
    std::cout << std::left;

    for (unsigned short int i = 0; i < qtdReferencias; i++) {
        unsigned long int valorReferencia = incremento * i; //adiciona o valor correto a posição do ponto de refencia
        std::cout << std::setw(espacamento) << valorReferencia;
    }
    int espacoFinal = espacamento + restante;
    std::cout << std::setw(espacoFinal) << valorReferencia;
    std::cout << "\n";
    


}

void Renderizar::exibirGrafico(){

  auto first = this->graficos.begin(); //função begin para retornar o pointer para o primeiro barchart, o this para dizer que é o grafico do obj que chamou a função
  auto last = this->graficos.end(); //investigar this->
  std::cout << "\033[J\033[1;1H";
  while(first != last)
  {
    std::cout << "\033[J\033[1;1H"; //Sugestão da IA, \033 iniciar o comando ascii, [J apaga da posição atual até o final da tela, e [1;1H posicional o curso para a linha 1 coluna 1
    desenharGraficoUnico(*first,categoriaEcor);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 / getQtdFrames())); 
    first++;
  }
}

void Renderizar::desenharGraficoUnico(BarChart& grafico, std::vector<std::pair<std::string, Color::value_t>>& pares) {

    grafico.ordenarBarItem(grafico); //Ordenar os barItem
    auto dados = grafico.getBars();
    //std::vector<std::string> colors = {GREEN, BLUE, YELLOW, RED, CYAN, MAGENTA};
    
    //Cabeça
    std::cout << std::right;
    std::cout << std::setw(getTitulo().size() + 25) << getTitulo() << " " << "\n"; //coloca os texto na posição correta
    std::cout << std::setw(getTitulo().size() + 5) << "Ano da análise: " << grafico.getData() << " " << "\n";
    std::cout << std::string(100, '=') << "\n\n";


    unsigned long int valorReferencia = 0;
    unsigned long int valor_minimo = 1000000;
    //Meio
    unsigned long qtd = getQtdBarras(); //tamanho digitado pelo usuario
    for(unsigned long i = 0; i < dados.size() and i < qtd; i++){
        Color::value_t color = Color::WHITE; //padrão
        //int run = 0;
        BarItem k = dados[i];

        for(auto& r : dados){
            if(r.getValor() > valorReferencia){
                valorReferencia = r.getValor(); //busca pelo maior valor do conjunto de dados atual
                                            //é impotante para exibição da linha inferior.
            }

        }
        for(auto& r : dados){
            if(r.getValor() < valor_minimo){
                valor_minimo = r.getValor(); //busca pelo menor valor do conjunto de dados atual
                                            //é impotante para exibição da linha inferior com a noção de tamanho
            }

        }

        for(auto& par : pares){
            if(k.getCategoria() == par.first){
                color = par.second; //a cor é o segundo elemento do par
            }

        }
        printColoredBar(dados[i],valorReferencia, color);
        std::cout << "\n";
        
    }
    printLinhaReferencia(valorReferencia, valor_minimo);
    
    //std::cout << "\n";
    //barra inferior com norte do tamanho:


    // Rodape
    std::cout << "\n" << std::string(100, '-') << "\n";
    std::cout << "Fonte: " << getFonte() << "\n\n";
    for(auto& i : pares){ //Imprime a categoria com a cor associada
        //std::cout << "\n";
        std::cout  << " " << "\033[" << i.second << "m";
        std::cout << "█" << " : ";
        std::cout << i.first << " "; 
    }
    std::cout << RESET << " " << "\n";
}

void Renderizar::setEscala(const std::string &escala){
    this->escala = escala;
}

void Renderizar::setFonte(const std::string &fonte){
    this->fonte = fonte;
}

void Renderizar::setTitulo(const std::string &titulo){
    this->titulo = titulo;
}

std::string Renderizar::getEscala() const{
    return escala;
}

std::string Renderizar::getFonte() const{
    return fonte;
}

std::string Renderizar::getTitulo() const{
    return titulo;
}
int Renderizar::getQtdBarras() const{
    return qtd_barras;
}
void Renderizar::setQtdBarras(int &n){
    qtd_barras = n;
}
void Renderizar::setQtdFrames(int &n){
    qtd_frames = n;
}
int Renderizar::getQtdFrames() const{
    return qtd_frames;
}
void Renderizar::setGraficos(const std::vector<BarChart> &graficos){
    this->graficos = graficos;
}
void Renderizar::setCategoriaEcor(const std::vector<std::pair<std::string, Color::value_t>>& pares){
    categoriaEcor = pares;
}
std::vector<std::pair<std::string, Color::value_t>> Renderizar::associarColors(std::vector<std::string>& categorias){
    std::vector<std::pair<std::string, Color::value_t>> pares;
    unsigned long i = 0;
    for(std::string a : categorias){
        if(Color::color_list.size() == i){
            i = 0;
        }
        pares.push_back({a, Color::color_list[i]});
        ++i;
    }
    return pares;
}