// Arquivo: divconq/HeapIndexado.hpp
// Conteudo: Definicao do TAD HeapIndexado

#ifndef HEAP_INDEXADO_H
#define HEAP_INDEXADO_H

#include <vector>
#include <climits>

#define INFINITO ULLONG_MAX
#define NULO -99

class ItemHeap {
    private:
        int id;
        unsigned long long chave;
    public:
        ItemHeap();
        bool operator< (const ItemHeap &item) const;
        int get_id();
        unsigned long long get_chave();
    
    friend class HeapIndexado;
};

// Descrição: Min-Heap Binário indexado para uso auxiliar em Dijkstra
class HeapIndexado {
    private:
        std::vector<ItemHeap> &heap;
        std::vector<int> &posicoes; // Vetor com as posições dos itens no heap indexadas por id
        int num_itens;
        int id_minimo, id_maximo;

        void inverter_itens(int posicao1, int posicao2);
    public:
        // Descrição: Constrói heap indexado com raiz em (id_origem, custo_origem) 
        // e demais vértices com id's em [id_minimo , id_maximo] e chave = INFINITO
        HeapIndexado(std::vector<ItemHeap> &buffer_heap, std::vector<int> &buffer_posicoes, 
            int id_minimo, int id_maximo, int id_origem, unsigned long long custo_origem);
        ~HeapIndexado();
        int get_num_itens();
        ItemHeap remover_topo();
        void decrementar_chave(int id, unsigned long long novo_valor);
        bool nao_esta_vazio();
};

#endif