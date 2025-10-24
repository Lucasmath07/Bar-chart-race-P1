#include "leitorDeDados.hpp"

void leitorDeDados::Atribuircabecalho(const std::string& caminho){

    std::ifstream arv(caminho); //abre o arquivo
    if(not arv.is_open())
    {
        usage("Problema para abrir o arquivo");
    }
    unsigned short int i = 0;
    std::string linha;
    while(std::getline(arv, linha) and 3 > i)
    {
        switch (i) { //passa as três primieras linhas como cabeçalho
            case 0 : this->titulo = linha; break;
            case 1 : this->escala = linha; break;
            case 2 : this->fonte = linha; break;
        }
        i++;
    }
    arv.close();
}

void leitorDeDados::LerArquivo(const std::string& caminho){
    int ComeceALeituraApartir = 3; //Depois de já ter lido as primeiras linhas no atribuiCabecalho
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
    std::vector<int> associador = getConfigurarArquivos();

    size_t qtdRegistroPorLinha{0};
    while(getline(arquivo, linha))
    {   
        if(linha.empty())
        {
            continue;
        }
        if(linha.find(",") == linha.npos)
        {
            qtdRegistroPorLinha = stoi(linha);
        }

        std::string DataRegistro{""};
        if(qtdRegistroPorLinha != 0)
        {
            BarChart GraficoAtual;
            while(getline(arquivo, linha) and qtdRegistroPorLinha > 0)
            {
                qtdRegistroPorLinha--;
                std::stringstream ss(linha);
                std::string ano_string{}; //Ano do registro
                std::string label{}; //etique do registro
                std::string pula{}; //Só pra pular
                std::string valor{}; //Valor do registro
                std::string categoria{}; //Categoria do registro
            
                std::vector<std::string> colunas{};
                std::string coluna_temp;
                while(std::getline(ss,coluna_temp,',')){ //guarda todas as palavras da linha em um vetor
                    colunas.push_back(coluna_temp);
                }
                //associa as colunas corretas do arquico aos dados
                ano_string = colunas[associador[0]]; 
                label = colunas[associador[1]];
                valor = colunas[associador[2]];
                categoria = colunas[associador[3]];


                long int valor_int = std::stoi(valor);
                
                //std::getline(ss, categoria);
                BarItem RegistroDaLinha(label,valor_int,categoria);
                GraficoAtual.addDados(RegistroDaLinha);
                DataRegistro = ano_string;
            }
            //colunas.clear();
            
            GraficoAtual.setData(DataRegistro);
            GraficoGeral.push_back(GraficoAtual);
        }
    }

    setGraficos(GraficoGeral);
}
void leitorDeDados::setConfigurarArquivos(const std::vector<int> &set){
    configurarArquivo = set;
}
std::vector<int> leitorDeDados::getConfigurarArquivos(){
    return configurarArquivo;
}
void leitorDeDados::setGraficos(const std::vector<BarChart> &graficos){
    this->graficos = graficos;
}

std::string leitorDeDados::getTitulo() const {
    return this->titulo;
}

std::string leitorDeDados::getFonte() const {
    return this->fonte;
}

std::string leitorDeDados::getEscala() const {
    return this->escala;
}

std::vector<BarChart> leitorDeDados::getGraficos() const {
    return this->graficos;
}