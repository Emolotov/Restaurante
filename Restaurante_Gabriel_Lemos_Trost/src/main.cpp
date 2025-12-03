#include <iostream>
#include <sstream>
#include <string>
#include "SistemaRestaurante.h"

int main() {

    int n;
    int m;
    //le a configuração inicial(numero de chefe e numero de mesas
    std::cin >> n >> m;
    //limpa o carectere de uma nova linha ('\n') residual do buffer para não atrapalhar a leitura
    std::cin.ignore();
    //instancia o sistema principal
    SistemaRestaurante sistema(n, m);

    std::string linha;
    //processa a entrada linha por linha
    while (std::getline(std::cin, linha)) {
        //verifica a condição de parada especificada
        if (linha == "FIM" || linha == "fim") break;
        if (linha.empty()) continue;//ignora linhas em brnco acidentais

        std::stringstream ss(linha);
        int mesaId;
        std::string item;

        //extrai o id da mesa e valida se é um número
        if (ss >> mesaId) {
            //le o restante da linha como o item do pedido, ignorando espaços em branco
            std::getline(ss >> std::ws, item);
            //envia o pedido para o sistema processar
            sistema.processarEntrada(mesaId, item);
        }
    }

    return 0;
}