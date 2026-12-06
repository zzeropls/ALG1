// Arquivo: Grafo.hpp
// Conteudo: Definicao do TAD Grafo

#ifndef GRAFO_H
#define GRAFO_H

#define VAZIO -999

// Descrição: Classe para representar um grafo, relacionando vértices às suas listas de adjacência via indexação
class Grafo {
    private:
        int qtd_vertices;
        int **listas_adjacencia = nullptr;

    public:
        Grafo(int qtd_vertices, int grau_max_vertices);
        ~Grafo();
        int* get_adjacentes(int idx_vertice);
};

#endif