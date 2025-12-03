#ifndef SISTEMA_RESTAURANTE_H
#define SISTEMA_RESTAURANTE_H

// Estas bibliotecas são OBRIGATÓRIAS para os tipos usados abaixo
#include <string>           // Para std::string
#include <vector>           // Para std::vector
#include <queue>            // Para std::queue
#include <unordered_map>    // Para std::unordered_map
#include <sys/types.h>      // Para pid_t
#include "Pedido.h"         // Para a classe Pedido

//classe principal que atua como o "SERVIDOR CENTRAL" e escalonador de processos
class SistemaRestaurante {
public:
    //Construtor: Resposavel por criar os pipes e raelizar os forks dos processos filhos
    SistemaRestaurante(int n, int m);
    //Fecha as pontas de escrita dos pipes encerrando os filhos
    ~SistemaRestaurante(); // Destrutor adicionado

    //recebe a entrda da main e decide se encaminha para um chefe ou coloca na fila de esprea
    void processarEntrada(int mesaId, const std::string& item);

private:
    int qtdChefes;
    int qtdMesas;

    //fila dos ids dos chefes
    std::vector<std::vector<int>> pipes;
    std::vector<pid_t> pids;

    //fila de ids dos cehfes que estão esperando
    std::queue<int> chefesLivres;

    //buffer de pedidos, armazena quando não há chefes disponiveis
    //funciona como um buffer de memoria para evitar perda de dados
    std::queue<Pedido> filaEspera;

    //Mapeamento MESA->CHEFE. permite verificar se uma mesa já está sendo atendida
    //sem percorrer vetores (O(1))
    std::unordered_map<int,int> mapaMesaChefe;


    void enviarMensagem(int idChefe, const std::string& msg);
    void verificarFilaEspera(int idChefe);
};

#endif