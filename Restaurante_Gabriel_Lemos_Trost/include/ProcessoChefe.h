#ifndef PROCESSO_CHEFE_H
#define PROCESSO_CHEFE_H
//HEADER_GUARD. impede redefunições se incluindo multiplas vezes


//classe que representa a logica do processo filho(chfe de cozinha)
class ProcessoChefe {
private:
    int id;//identificador do chefe
    int pipeLeitura;//descritor de arquvo da ponta da leitura do pipe

public:
    //Costrutor: recebe o id e o fd fo pipe para configiurar o objeto
    ProcessoChefe(int id, int fdLeitura);

    //metodo principal. contem o loop infinito que le o pipe e escreve no arquivo
    void executar();
};

#endif