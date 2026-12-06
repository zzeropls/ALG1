#include "Grafo.hpp"
#include <cassert>
#include <iostream>

// OBS: últimas posições das listas de adjacência indicam o final da lista

Grafo::Grafo(int qtd_vertices, int grau_max_vertices, const std::vector<int> &custos) 
    : qtd_vertices(qtd_vertices), custos(custos), listas_adjacencia(qtd_vertices, std::vector<int>(grau_max_vertices + 1, POSICAO_VAZIA)),
    buffer_itens_heap(qtd_vertices), buffer_posicoes_heap(qtd_vertices) {

}

std::vector<int>& Grafo::get_adjacentes(int vertice) {
    return this->listas_adjacencia[vertice];
}

unsigned long long Grafo::get_custo_caminho_minimo_dijkstra(std::vector<unsigned long long> &buffer_distancias, int id_origem, int id_destino) {
    // Inicializa min-heap com todas as distâncias infinitas, exceto a da origem
    HeapIndexado heap_distancias(this->buffer_itens_heap, this->buffer_posicoes_heap, this->qtd_vertices, id_origem, this->custos[id_origem]); 
    
    for(int i = 0; i < this->qtd_vertices; i++) {
        buffer_distancias[i] = INFINITO;
    }

    while(heap_distancias.nao_esta_vazio()) {
        ItemHeap topo = heap_distancias.remover_topo();
        int id_vertice = topo.get_id();
        unsigned long long distancia_minima_vertice = topo.get_chave();

        if(distancia_minima_vertice == INFINITO) {
            std::cerr << "[Grafo::get_custo_caminho_minimo_dijkstra] ATENCAO! Grafo construido NAO eh conexo.\n";
            std::cerr << "Deteccao: vertice " << id_origem << " nao alcanca vertice " << id_vertice << " (e outros " << heap_distancias.get_num_itens() << " vertices).";
            break; // Saindo do laço, pois todas as demais distâncias serão infinitas
        }

        buffer_distancias[id_vertice] = distancia_minima_vertice; // Distância mínima encontrada para o vértice do topo

        if(id_vertice == id_destino) { // Distancia minima ate o destino encontrada
            break;
        }

        for(int k = 0; this->listas_adjacencia[id_vertice][k] != POSICAO_VAZIA; k++) {
            int id_vizinho = this->listas_adjacencia[id_vertice][k];
            unsigned long long distancia_predita = distancia_minima_vertice + this->custos[id_vizinho];

            if(distancia_predita < buffer_distancias[id_vizinho]) {
                buffer_distancias[id_vizinho] = distancia_predita;
                heap_distancias.decrementar_chave(id_vizinho, distancia_predita);
            }
        }
    }

    return buffer_distancias[id_destino];
}