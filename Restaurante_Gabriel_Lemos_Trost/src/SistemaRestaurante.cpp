#include "SistemaRestaurante.h"
#include "ProcessoChefe.h"
#include <unistd.h>
#include <signal.h>
#include <iostream>
#include <vector>

//CONSTRUTOR: inicializa o sistema, criando os processos e a comunicação
SistemaRestaurante::SistemaRestaurante(int n, int m)
    : qtdChefes(n), qtdMesas(m) {

    //define que o sinal SIGCHLD sera ignorado, fazendo c kernel limpe os processos filhos,
    //evitando a criação de processos zumbis na tabela de processos
    signal(SIGCHLD, SIG_IGN);

    for (int i = 0; i < qtdChefes; i++) {
        std::vector<int> p(2);

        //cria um pipe (canal unidirecional). p[0] é leitura, p[1] é escrita
        if (pipe(p.data()) < 0) {
            std::cerr << "Erro ao criar pipe\n";
            exit(1);
        }

        pipes.push_back(p);

        //cria um novo processo(fork). o processo atiual é duplicado
        pid_t pid = fork();
        if (pid < 0) {
            std::cerr << "Erro no fork\n";
            exit(1);
        }

        if (pid == 0) {
            //processo filho (chefe) não precisa escrever no pipe, apenas ler as ordens do pai
            close(p[1]); //fecha a ponta de escrita do pipe

            //instancia o logica do chefe e entra no loop de execução(leitura)
            ProcessoChefe chefe(i + 1, p[0]);
            chefe.executar();
            //o filho nunca passa daqui, pois 'executar' chama exit(0) ao terminar.

        } else {
            // Processo Pai (Sistema), não precisa ler o pipe, apenas escrever as ordens ao filho.
            close(p[0]); //fecha a ponta de leitura do pipe

            pids.push_back(pid);//guarda i id do filho
            chefesLivres.push(i);//marca o chefe (indice i) como disponivel
        }
    }
}

//destruidor : encerra os processos filhos
SistemaRestaurante::~SistemaRestaurante() {
    //quando fecha a ponta da escrita, o filho recebo um 'End of File' no read().
    //fazendo o loop while(read) di filho termine
    for (auto& p : pipes) {
        close(p[1]); //fecha a escrita para liberar os filhos do loop
    }
}

//verifica se existe pedidos pendentes quando um chefe fica livre
void SistemaRestaurante::enviarMensagem(int idChefe, const std::string& msg) {
    int fd = pipes[idChefe][1];

    //adiciona um quebra de linha para garantir a comunicação, evitando multiplas
    //mensagens guardadas do bufer de leitura do filho
    std::string mensagemComEnter = msg + "\n";
    write(fd, mensagemComEnter.c_str(), mensagemComEnter.size());
}

//verifica se exite algum pedido pendente quando um chefe fica livre
void SistemaRestaurante::verificarFilaEspera(int idChefe) {
    if (!filaEspera.empty()) {
        //se ha pedidos na fila, retira o primeiro
        Pedido proximo = filaEspera.front();
        filaEspera.pop();

        mapaMesaChefe[proximo.mesaId] = idChefe;

        enviarMensagem(idChefe, "#MESA:" + std::to_string(proximo.mesaId));
        enviarMensagem(idChefe, proximo.item);
    } else {
        chefesLivres.push(idChefe);
    }
}


//logica principal da rotação dos pedidos
void SistemaRestaurante::processarEntrada(int mesaId, const std::string& item) {

    //Caso 1: encerramento de conta("fim")
    if (item == "fim" || item == "FIM") {
        if (mapaMesaChefe.find(mesaId) != mapaMesaChefe.end()) {
            int idChefe = mapaMesaChefe[mesaId];

            //desconecta a mesa do chefe
            mapaMesaChefe.erase(mesaId);

            //o chefe ficou livre, verifica se ha trabalho na fila de espera
            verificarFilaEspera(idChefe);
        }
        return;
    }

    //Caso 2: Mesa ja possui um chefe alocado
    if (mapaMesaChefe.find(mesaId) != mapaMesaChefe.end()) {
        int idChefe = mapaMesaChefe[mesaId];
        enviarMensagem(idChefe, item);
        return;
    }

    //caso 3: Mesa nova e ha chefes disponveis
    if (!chefesLivres.empty()) {
        int idChefe = chefesLivres.front();
        chefesLivres.pop();

        //pealiza o mapeamento MESA-> CHEFE (complexidade O(1) com unorder_map)
        mapaMesaChefe[mesaId] = idChefe;

        //inicia o atendimento enviando o cabeçalho de mesa e o prmeiro item
        enviarMensagem(idChefe, "#MESA:" + std::to_string(mesaId));
        enviarMensagem(idChefe, item);
        return;
    }

    //Caso 4: Mesa nova, mas todos os chefes estão ocupados(vai para lista de espera)
    filaEspera.push(Pedido(mesaId, item));
}