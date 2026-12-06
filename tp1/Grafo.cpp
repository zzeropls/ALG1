#include "Grafo.hpp"

Grafo::Grafo(int qtd_vertices, int grau_max_vertices) {
    this->qtd_vertices = qtd_vertices;
    this->listas_adjacencia = new int*[qtd_vertices];

    for(int i = 0; i < qtd_vertices; i++) {
        this->listas_adjacencia[i] = new int[grau_max_vertices + 1]; // Criando lista de adj. do vértice i
        
        for(int j = 0; j < grau_max_vertices + 1; j++) 
        this->listas_adjacencia[i][j] = VAZIO; // Todos os itens de todas as listas iniciam como vazios
    }
    // OBS: elemento adicional vazio guarda é mantido no final de cada lista sempre
}

Grafo::~Grafo() {
    for(int i = 0; i < qtd_vertices; i++) 
        delete[] this->listas_adjacencia[i];

    delete[] this->listas_adjacencia;
}

int* Grafo::get_adjacentes(int idx_vertice) {
    return this->listas_adjacencia[idx_vertice];
}