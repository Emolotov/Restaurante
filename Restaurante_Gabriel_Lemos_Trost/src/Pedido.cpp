#ifndef PEDIDO_H
#define PEDIDO_H
#include <string>

//classe que representa um pedido realizado por uma mesa
class Pedido {
   public:
      int mesaId; //identificador numerico da mesa
      std::string item; //descrição do item pedido (ex: "Hamburger")

      // construtor inicializa o objeto com id da mesa e o item solicitado
      Pedido(int m, const std::string& i) : mesaId(m), item(i) {}
};

#endif //encerra o bloco #ifndef PEDIDO_H (obrigatorio)