cmake_minimum_required(VERSION 3.5)
project(BarCharRace VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
set(APP_NAME "bcr")


set(SOURCES
    "main3.cpp"
    "Funcoes/Funcoes.cpp"
    "LeitorDeDados/leitorDeDados.cpp" 
    "Renderizar/Renderizar.cpp"
    "ValidarArgumentos/validarArgumentos.cpp"
    "help/help.cpp"
    "BarItem/BarItem.cpp"
    "BarChart/BarChart.cpp"
    "Configuracao/configuracao.cpp"
)

add_executable(${APP_NAME} ${SOURCES})

# Inclui todos os diretórios onde estão os headers
target_include_directories(${APP_NAME} PUBLIC
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/libs
    ${CMAKE_SOURCE_DIR}/Funcoes
    ${CMAKE_SOURCE_DIR}/LeitorDeDados
    ${CMAKE_SOURCE_DIR}/Renderizar
    ${CMAKE_SOURCE_DIR}/ValidarArguments   
    ${CMAKE_SOURCE_DIR}/help
    ${CMAKE_SOURCE_DIR}/BarItem
    ${CMAKE_SOURCE_DIR}/BarChart
    ${CMAKE_SOURCE_DIR}/RunningOptions
    ${CMAKE_SOURCE_DIR}/Configuracao    
)

target_compile_features(${APP_NAME} PUBLIC cxx_std_17)
target_compile_options(${APP_NAME} PRIVATE -Wall -pedantic -g)