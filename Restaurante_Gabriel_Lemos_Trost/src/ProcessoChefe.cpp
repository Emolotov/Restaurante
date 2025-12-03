#include "ProcessoChefe.h"
#include "GerenciadorArquivos.h"
#include <unistd.h>
#include <string>
#include <cstdlib>
#include <sstream>

ProcessoChefe::ProcessoChefe(int id, int fdLeitura)
    : id(id), pipeLeitura(fdLeitura) {}

//executa o loop principal de leitura do pipe
void ProcessoChefe::executar() {
    GerenciadorArquivos::inicializarArquivo(id);

    //buffer grande
    char buffer[256];

    while (true) {
        // Realiza a leitura do pipe armazenando no buffer
        ssize_t n = read(pipeLeitura, buffer, sizeof(buffer) - 1);

        // Verifica se a leitura terminou ou ocorreu erro
        if (n <= 0) break;

        buffer[n] = '\0'; // Adiciona o terminador nulo

        std::string conteudoBruto(buffer);
        std::stringstream ss(conteudoBruto);
        std::string linha;

        // Processa linha por linha para evitar erros se as mensagens chegarem grudadas
        while (std::getline(ss, linha, '\n')) {
            if (linha.empty()) continue;

            // LÓGICA CORRIGIDA:
            // 1. Verifica se é cabeçalho de mesa
            if (linha.find("#MESA:") == 0) {
                // Remove o "#MESA:" (6 caracteres) para pegar só o número
                std::string idMesa = linha.substr(6);

                // Formatação: "MESA X"
                GerenciadorArquivos::escrever(id, "MESA " + idMesa);
            }
            else {
                // 2. Se não for mesa, é item.
                // Formatação: " -item" (espaço, hífen, item)
                GerenciadorArquivos::escrever(id, " -" + linha);
            }
        }
    }

    close(pipeLeitura);
    exit(0);
}