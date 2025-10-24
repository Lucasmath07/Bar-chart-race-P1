# Introduction
Este projeto implementa uma aplicação de "Bar Chart Race" que roda no terminal. O programa lê um arquivo de dados, processa a evolução desses dados ao longo do tempo e exibe uma animação de gráfico de barras coloridas diretamente no terminal.

# Author(s)

Nome: Lucas Matheus Ferreira da Rocha
Email: lucas.mat.ferr.roch@gmail.com

Nome: Gabriel Santa Rosa Cortez
Email: gabriel.santa.709@ufrn.com.br

# Problems found or limitations

Foma da escala do Eixo X: A escala do eixo X foi implementada para escalar com base no valor minimo e máximo de cada quadro. A especificação do projeto sugeria um eixo dinâmico que se ajustasse entre o valor minimo e o valor maximo daquele quadro específico, com movimentação no ponto de referência, mas nós não implementamos essa especificação. Portanto, a escala ficou fixa, mas os valores ficaram variando de acordo com o gráfico.

Tratamento de arquivos com variação no número de registros: Ao rodar o programa em arquivos com variações no número de registros, como o game-of-throne.txt, ocorrem alguns erros de exibição.

Tivemos problemas para encontrar uma maneira de 'limpa' o terminal a cada interação, usar o system(clear), não é legal, pois você esta executando um comando que é invasivo, e o usuario não quer que você faça procedimento sem a autorização dele. Usando os caracteres de escape da ascii para limpa o terminal e reposicional o curso. usamos os caracteres de espace da ascii para pintar o grafico.

# Grading


Preencha os itens que você implementou, indicando qual a nota esperada para cada item.


Item     | Valor máximo   | Valor esperado
-------- | :-----: | :-----:
Read, validate, and process command line arguments | 5 | 5
Program runs with default values, if no options are provided | 5 | 5
Read the input data file and store the information in memory    | 10 | 10
Display a summary of the data read from the input file _before_ the animation starts | 5 | 5
Display a summary of the running options (set by the user or default values) _before_ the animation starts | 5 | 5
The project contains at least two classes | 10 | 10
Create individual bar charts containing all data items for a single date | 10 | 10
Run the bar chart animation at the correct speed | 10  | 10
The bar chart anatomy is complete and correct | 30 | 25
Program handles errors properly | 10 | 10

# Compiling and Runnig

Usamos o cmake para compilar e executar o programa.

