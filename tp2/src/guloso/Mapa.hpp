// Arquivo: Mapa.hpp
// Conteudo: Definicao do TAD Mapa

#ifndef MAPA_H
#define MAPA_H

#include "Grafo.hpp"
#include <vector>
#include <memory>

#define CUSTO_DESCONHECIDO ULLONG_MAX

// Descrição: Representa o mapa da mina
class Mapa {
    private:
        int num_celulas;
        int num_linhas, num_colunas;
        std::vector<int> custos;
        std::unique_ptr<Grafo> grafo;

        // Descrição: Método auxiliar para mapeamento de células do mapa para vértices indexados
        // OBS: Id's são gerados considerando a ordem de leitura da célula da matriz de entrada (percorrendo por linhas)
        int calcular_id(int linha, int coluna); 
    public:
        // Descrição: Faz o mapeamento lógico da matriz de custos recebida para um mapa modelado por grafo
        Mapa();
        int get_num_linhas();
        int get_num_colunas();
        // Descrição: Processa consultas recebidas da entrada padrão, respondendo usando o algoritmo guloso de Dijkstra para caminhos mínimos
        void responder_consultas_paradigma_guloso();
};

#endif