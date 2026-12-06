// Arquivo: Mapa.hpp
// Conteudo: Definicao do TAD Mapa

#ifndef MAPA_H
#define MAPA_H

#include "Grafo.hpp"
#include "Consulta.hpp"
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
        void particionar_consultas(std::vector<Consulta> &consultas, 
            int consultas_esq, int consultas_dir, int col_meio, int &i, int &j, int &k, int &l);
        void processar_consultas(std::vector<unsigned long long> &respostas, std::vector<Consulta> &consultas, 
            std::vector<std::vector<unsigned long long>> &buffer_custos_minimos_coluna, 
            int consultas_esq, int consultas_dir, int col_esq, int col_dir);
    public:
        // Descrição: Faz o mapeamento lógico da matriz de custos recebida para um mapa modelado por grafo
        Mapa();
        // Descrição: Método auxiliar para mapeamento de células do mapa para vértices indexados
        // OBS: Id's são gerados considerando o percurso POR COLUNA da matriz de entrada
        int calcular_id(int linha, int coluna);
        int get_num_linhas();
        int get_num_colunas();
        // Descrição: Processa consultas recebidas da entrada padrão, respondendo usando o método de divisão e conquista
        // aliado ao algoritmo guloso de Dijkstra para caminhos mínimos
        void responder_consultas_paradigma_divconq();
};

#endif