#include "Mapa.hpp"
#include <iostream>

int Mapa::calcular_id(int linha, int coluna) {
    return linha * this->num_colunas + coluna; // Cálculo do id considerando percurso por linhas da matriz de entrada 
}

Mapa::Mapa() {
    std::cin >> this->num_linhas >> this->num_colunas;
    this->num_celulas = this->num_linhas * this->num_colunas;

    // Armazenando custos recebidos
    this->custos.resize(this->num_celulas);
    for(int i = 0; i < this->num_celulas; i++) {
        std::cin >> this->custos[i];
    }

    this->grafo = std::make_unique<Grafo>(this->num_celulas, 4, this->custos);
    // Inicializando adjacências do grafo
    int id_vertice = 0;
    for(int i = 0; i < this->num_linhas; i++) {
        for(int j = 0; j < this->num_colunas; j++) {
            std::vector<int> &lista_adj = grafo->get_adjacentes(id_vertice);
            int contagem_vizinhos = 0;

            if(i > 0) // Verificando acessibilidade à célula acima
            {
                lista_adj[contagem_vizinhos++] = this->calcular_id(i - 1, j); // Registrando id do vizinho
            }
            if(i < this->num_linhas - 1) // Verificando acessibilidade à célula abaixo
            {
                lista_adj[contagem_vizinhos++] = this->calcular_id(i + 1, j); // Registrando id do vizinho
            }
            if(j > 0) // Verificando acessibilidade à célula esquerda
            {
                lista_adj[contagem_vizinhos++] = this->calcular_id(i, j - 1); // Registrando id do vizinho
            }
            if(j < this->num_colunas - 1) // Verificando acessibilidade à célula direita
            {
                lista_adj[contagem_vizinhos++] = this->calcular_id(i, j + 1); // Registrando id do vizinho
            }

            id_vertice++;
        }
    }
}

int Mapa::get_num_linhas() {
    return this->num_linhas;
}

int Mapa::get_num_colunas() {
    return this->num_colunas;
}

void Mapa::responder_consultas_paradigma_guloso() {
    int num_consultas;
    std::cin >> num_consultas;

    std::vector<unsigned long long> buffer_distancias(this->num_celulas);
    
    for(int i = 0; i < num_consultas; i++) {
        int l1, c1, l2, c2;
        std::cin >> l1 >> c1 >> l2 >> c2;
        // Calcula id's de origem e destino no grafo (considerando a correção da indexação, já que ela começa a partir de 1 na entrada)
        int id_origem = this->calcular_id(l1 - 1, c1 - 1);
        int id_destino = this->calcular_id(l2 - 1, c2 - 1);
        // Calculando caminhos mínimos via dijkstra
        std::cout << grafo->get_custo_caminho_minimo_dijkstra(buffer_distancias, id_origem, id_destino) << std::endl;
    }
}