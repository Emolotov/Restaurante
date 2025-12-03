#ifndef GERENCIADOR_ARQUIVOS_H
#define GERENCIADOR_ARQUIVOS_H
//guarda a inclusao, impedindo que o arquivo seja importado mais de uma vez


#include <string>

//Classe responsavel pela abstração das Entradas e Saidas
class GerenciadorArquivos {
public:
    //cria, ou zera,o arquivo de log para um chefe especifico e escreve o cabeçalho
    static void inicializarArquivo(int idChefe);
    //Adiciona texto ao final de um arquivo de log existente(append)
    static void escrever(int idChefe, const std::string& texto);
};

#endif//fim do bloco de guarda