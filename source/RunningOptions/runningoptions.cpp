#include "runningoptions.hpp"
#include "../help/help.hpp"

#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <ostream>
#include <string>
#include <thread>
#include <vector>
#include <sstream>
#include <iomanip>
namespace fs = std::filesystem;


bool RunningOptions::ValidarArgumentoDeTamanho(const std::string &Argumento)
{
  for(size_t i = 0; Argumento.length() > i; i++)
  {
    if(!std::isdigit(Argumento[i]))
    {
        usage("Argumento passado não corresponde ao esperado: " + Argumento + " , Por favor verifique o argumento.");
      //return false;
    }
  }
  return true;
}

void RunningOptions::validar_argumentos(int argc, char *argv[]){

    for(int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if(arg[0] == '-')
        {
            if(arg[1] == 'b' or arg[1] == 'B')
            {
                if(i + 1 < argc)
                {
                    i++;
                    if(ValidarArgumentoDeTamanho(argv[i]))
                    {
                        this->qtd_barras = std::stoi(argv[i]);
                        continue;
                    }
                    usage("Argumento de numeração errado após o: " + arg);
                }
                else
                {
                    usage("faltou argumento para seta a quantidade de barras");
                }
            }
            else if(arg[1] == 'f' or arg[1] == 'F')
            {
                if(i + 1 < argc)
                {
                    i++;
                    if(ValidarArgumentoDeTamanho(argv[i]))
                    {
                        this->qtd_frames = std::stoi(argv[i]);
                        continue;
                    }
                    usage("Argumento de numeração errado após o: " + arg);
                }
            }
            else 
            {
                usage("Argumento desconhecido: " + arg);
            }
        }
        else
        {
            if(validar_arquivos(arg))
            {
                this->arquivo = arg;
            }
        } 
    }
}

//Nem preciso dessa função
bool RunningOptions::validar_arquivos(std::string& possivel_arquivo){
    std::string arquivo_valido;

    fs::path verificar{possivel_arquivo}; //objeto path para usar funçoes da biblioteca filesystem
    
    if(fs::is_regular_file(verificar))
    {
        return true;
    }
    else {
        usage("Não foi possivel ler nenhum arquivo");
    }
    return false;
};

void RunningOptions::setEscala(const std::string &escala){
    this->escala = escala;
}

void RunningOptions::setFonte(const std::string &fonte){
    this->fonte = fonte;
}

void RunningOptions::setTitulo(const std::string &titulo){
    this->titulo = titulo;
}

std::string RunningOptions::getEscala() const{
    return escala;
}

std::string RunningOptions::getFonte() const{
    return fonte;
}

std::string RunningOptions::getTitulo() const{
    return titulo;
}

void RunningOptions::Atribuircabecalho(const std::string caminho){

    std::ifstream arv(caminho);
    if(not arv.is_open())
    {
        usage("Problema para abrir o arquivo");
    }
    unsigned short int i = 0;
    std::string linha;
    while(std::getline(arv, linha) and 3 > i)
    {
        switch (i) {
            case 0 : this->titulo = linha;
            case 1 : this->escala = linha;
            case 2 : this->fonte = linha;
        }
        i++;
    }
    arv.close();
}

void RunningOptions::LerArquivo(const std::string caminho){
    int ComeceALeituraApartir = 3;
    std::ifstream arquivo(caminho);
    if(not arquivo.is_open())
    {
        usage("Mensagem de erro, não conseguiu abrir o arquivo");
    }

    std::string linha{};
    
    while(std::getline(arquivo, linha) and ComeceALeituraApartir > 0)
    {
        ComeceALeituraApartir--;
    }

    std::vector<BarChart> GraficoGeral; //Lugar onde vou guarda o conjunto de graficos, que por sua vez há um conjunto de barra

    size_t qtd_registro_por_linha{0};
    while(getline(arquivo, linha))
    {   
        if(linha.empty())
        {
            continue;
        }
        if(linha.find(",") == linha.npos)
        {
            qtd_registro_por_linha = stoi(linha);
        }

        std::string DataRegistro{""};
        if(qtd_registro_por_linha != 0)
        {
            BarChart GraficoAtual;
            while(getline(arquivo, linha) and qtd_registro_por_linha > 0)
            {
                qtd_registro_por_linha--;
                std::stringstream ss(linha);
                std::string ano_string{}; //Ano do registro
                std::string label{}; //etique do registro
                std::string pula{}; //Só pra pular
                std::string valor{}; //Valor do registro
                std::string categoria{}; //Categoria do registro
        
                std::getline(ss, ano_string, ','); 
                DataRegistro = ano_string; //
                std::getline(ss, label, ',');
                std::getline(ss, pula, ',');
                std::getline(ss, valor, ',');

                long int valor_int = std::stoi(valor);
                std::getline(ss, categoria);
                BarItem RegistroDaLinha(label,valor_int,categoria);
                GraficoAtual.addDados(RegistroDaLinha);
            }
            GraficoAtual.setData(DataRegistro);
            GraficoGeral.push_back(GraficoAtual);
        }
    }

    setGraficos(GraficoGeral);
}

void RunningOptions::setGraficos(const std::vector<BarChart> &graficos){
    this->graficos = graficos;
}
void RunningOptions::setCategoriaEcor(const std::vector<std::pair<std::string, Color::value_t>>& pares){
    categoriaEcor = pares;
}

std::vector<BarChart> RunningOptions::getGraficos() const{
    return graficos;
}


// Códigos de escape ANSI para cores
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"


//Para evitar que a função seja definida varias vezes
inline void RunningOptions::printColoredBar(const BarItem& item, const Color::value_t color){
    int maxWidth = 80;
    int barWidth = (item.getValor() * maxWidth) / 25000; //do jeito que está ele evita estouro do grafico e vai modelando a partir do maior valor
    //barWidth = std::min(barWidth, maxWidth);  //evita estouro na largura
    const int largura_nome = 18;
    std::cout << std::left <<  std::setw(largura_nome) <<item.getNome() << "|";
    //std::cout << color;
    std::cout << "\033[" << color << "m";
    for (int i = 0; i < barWidth; i++) {
        std::cout << "█";
    }
    std::cout << RESET << " " << item.getValor() << std::endl;
}

void RunningOptions::ExibirGrafico(){

  auto first = this->graficos.begin(); //função begin para retornar o pointer para o primeiro barchart, o this para dizer que é o grafico do obj que chamou a função
  auto last = this->graficos.end(); //investigar this->
  std::system("clear"); // não é uma boa pratica, mas não encontrei nenhum outro jeito
  while(first != last)
  {
    //std::system("clear"); //para limpar o terminal
    std::cout << "\033[J\033[1;1H"; //Sugestão da IA, \033 iniciar o comando ascii, [J apaga da posição atual até o final da tela, e [1;1H posicional o curso para a linha 1 coluna 1
    desenharGraficoUnico(*first,categoriaEcor);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 / get_qtd_frames()));    
    first++;
  }
}

void RunningOptions::desenharGraficoUnico(BarChart& grafico, std::vector<std::pair<std::string, Color::value_t>>& pares) {

    grafico.ordenarBarItem(grafico); //Ordenar os barItem
    auto dados = grafico.getBars();
    std::vector<std::string> colors = {GREEN, BLUE, YELLOW, RED, CYAN, MAGENTA};
    
    //Cabeça
    std::cout << std::right;
    std::cout << std::setw(getTitulo().size() + 20) << getTitulo() << " " << "\n";
    std::cout << std::setw(getTitulo().size()) << "Ano da análise: " << grafico.getData() << " " << "\n";
    std::cout << std::string(100, '=') << "\n\n";
    









    //Meio
    int qtd = get_qtd_barras(); //tamanho digitado pelo usuario
    for(int i = 0; i < dados.size() and i < qtd; i++){
        Color::value_t color = Color::WHITE;
        int run = 0;
        BarItem k = dados[i];
            for(auto& par : pares){
                if(k.getCategoria() == par.first){
                    color = par.second; //a cor é o segundo elemento do par
                }

            }
        printColoredBar(dados[i], color);
        std::cout << "\n";
    }
    for(auto& i : pares){
        //std::cout << "\n";
        std::cout  << " " << "\033[" << i.second << "m";
        std::cout << "█" << " : ";
        std::cout << i.first << " "; 
    }
    //std::cout << "\n";
    std::cout << RESET << " " << "\n";
    // Rodape
    std::cout << "\n" << std::string(100, '-') << "\n";
    std::cout << "Fonte: " << getFonte() << "\n";
}

void RunningOptions::ResumoDasInformacoes()
{
    std::cout << "Lendo o arquivo: " << arquivo  << "\n";
    std::cout << "Processando informações do arquivo" << "\n";
    std::cout << "Nós temos" << getGraficos().size() << " graficos, cada um com " << get_qtd_barras() << " barras" << "\n";
    std::cout << "Velocidade da animação " << get_qtd_frames() << "\n";
    std::cout << "Titulo da análise: " << getTitulo() << "\n";
    std::cout << "Fonte: " << getFonte() << "\n";
    std::cout << "Nomes das categorias: " << "\n";
    std::cout << "Clique no enter para iniciar..." << "\n";
}

std::vector<std::pair<std::string, Color::value_t>> RunningOptions::associate_colors(std::vector<std::string>& categorias){
    std::vector<std::pair<std::string, Color::value_t>> pares;
    int i = 0;
    for(std::string a : categorias){
        //std::make_pair(a, Color::color_list[i]);
        pares.push_back({a, Color::color_list[i]});
        ++i;
    }
    return pares;
}