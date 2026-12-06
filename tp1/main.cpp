#include "Sistema.hpp"
#include <iostream>

int main() {
    Sistema *sistema = new Sistema();

    try {
        sistema->processar_entradas();
        sistema->exibir_solucao();
    } catch(std::string msg_erro) {
        std::cerr << "ERRO DETECTADO!" << std::endl;
        std::cerr << "Causa da falha: " << msg_erro << std::endl;
    }

    delete sistema;
    return 0;
}