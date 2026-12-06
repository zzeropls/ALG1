// Arquivo: Grafo.hpp
// Conteudo: Definicao do TAD Grafo

#ifndef GRAFO_H
#define GRAFO_H

#include <climits>
#include <vector>

#include "HeapIndexado.hpp"

#define POSICAO_VAZIA -999

// Descrição: Classe para representar um grafo, relacionando vértices às suas listas de adjacência via indexação
class Grafo {
    private:
        int qtd_vertices;
        // Custos de percorrer cada vértice
        const std::vector<int> &custos;
        // Matriz com linhas = vértices, colunas = vizinhos
        // OBS 1: listas_adjacencia[i][j] = j-ésimo vizinho do vértice i
        // OBS 2: última posição da lista é reservada para indicar o final (POSICAO_VAZIA)
        std::vector<std::vector<int>> listas_adjacencia; 
        // Buffer's auxiliares para o método que executa Dijkstra, para evitar realocações a cada chamada
        std::vector<ItemHeap> buffer_itens_heap;
        std::vector<int> buffer_posicoes_heap;
    public:
        // Descrição: Constrói grafo com vértices de id's de 0 a qtd_vertices - 1, com listas de adjacência inicialmente vazias,
        // com capacidade de grau_max_vertices vizinhos
        Grafo(int qtd_vertices, int grau_max_vertices, const std::vector<int> &custos);
        // Descrição: Retorna a lista de vizinhos do vértice recebido, em que a última posição indica o final da lista (POSICAO_VAZIA)
        std::vector<int>& get_adjacentes(int vertice);
        // Descrição: Preenche buffer_distancias com os custos dos caminhos mínimos partindo da origem aos demais vértices do subgrafo
        // OBS: Subgrafo consiste no conjunto de vértices de id's em [id_minimo, id_maximo] e suas arestas internas
        void executar_dijkstra_subgrafo(std::vector<unsigned long long> &buffer_distancias, 
            int id_minimo, int id_maximo, int id_origem);

};

#endif