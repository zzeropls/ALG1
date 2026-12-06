// Arquivo: Sistema.hpp
// Conteudo: Definicao do TAD Sistema

#ifndef SISTEMA_H
#define SISTEMA_H

#include "Mapa.hpp"

// Descrição: Classe responsável criação do mapa e execução das simulações
class Sistema {
    private:
        Mapa *mapa;
    
    public:
        Sistema();
        ~Sistema();

        // Descrição: Instancia um novo mapa através dos dados lidos da entrada padrão
        void processar_entradas();
        // Descrição: Imprime a solução para a instância do problema 
        void exibir_solucao();
};

#endif