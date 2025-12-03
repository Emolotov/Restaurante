#include "GerenciadorArquivos.h"
#include <fstream>
#include <iostream>
#include <cstdlib>

//inicializa o arquivo de log para um chef de coziinha especifico
//esta funbçãc cria, ou sobrescreve, o arqu9ivoi e escreve o cabeçalho
void GerenciadorArquivos::inicializarArquivo(int idChefe) {

    //esse comando forca o linux a criar a pasta logs se ela nao existir
    //flag "-p" impede erro se a pasta ja existir
    system("mkdir -p logs");

    //define o camiho e o nome do arquivo
    std::string nomeArquivo = "logs/ChefeCozinha_" + std::to_string(idChefe) + ".txt";

    //abreo arquivo em modo de saida padrão, limpando qualquer conteudo anterior
    std::ofstream arquivo(nomeArquivo);
    if (arquivo.is_open()) {
        //escreve a identificação do chefe na primeira linha conforme o requisito do sistema
        arquivo << "ChefeCozinha " << idChefe << std::endl;
        }

    else {
        // ADICIONE ISTO:
        std::cerr << "[ERRO] Nao foi possivel criar o arquivo: " << nomeArquivo << std::endl;
        std::cerr << "Verifique se a pasta 'logs' existe!" << std::endl;
        }
    }


//escreve uma nova linha de texto no arquivo de log do chefe, usando append para preservar o historico de pedidos
void GerenciadorArquivos::escrever(int idChefe, const std::string& texto) {
    std::string nomeArquivo = "logs/ChefeCozinha_" + std::to_string(idChefe) + ".txt";

    //abre o arquivo com a flag std::io::app(append), fazendo com que a escrita apareça no final do arquivo
    std::ofstream arquivo(nomeArquivo, std::ios::app);
    if (arquivo.is_open()) {
        arquivo << texto << std::endl;
    }
    else {
        std::cerr << "[ERRO] Nao foi possivel abrir o arquivo: " << nomeArquivo << std::endl;
    }
}