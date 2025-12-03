#pragma once
#include <string>


//classe para encpasular os dados de um pedido
class Pedido {
public:
    int mesaId; //o numero inteiro correspondente a mesa
    std::string item;//a string correspondente ao item pedido


    //construtor: ultiliza lista de inicialização, pois é mais eficiente do que
    //atribuir valores dentro da chave
    Pedido(int m, const std::string& i) : mesaId(m), item(i) {}
};