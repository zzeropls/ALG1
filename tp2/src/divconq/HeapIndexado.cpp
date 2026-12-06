#include "HeapIndexado.hpp"
#include <vector>
#include <utility>
#include <stdexcept>
#include <iostream>

ItemHeap::ItemHeap() {
    
}

bool ItemHeap::operator<(const ItemHeap &item) const {
    return this->chave < item.chave;
}

int ItemHeap::get_id() {
    return this->id;
}

unsigned long long ItemHeap::get_chave() {
    return this->chave;
}

inline int pai(int i) {
    return (i - 1) / 2;
}

inline int filho_esq(int i) {
    return 1 + 2 * i;
}

inline int filho_dir(int i) {
    return 2 + 2 * i;
}

void HeapIndexado::inverter_itens(int posicao1, int posicao2) {
    // Atualiza posições registradas
    this->posicoes[this->heap[posicao1].id] = posicao2;
    this->posicoes[this->heap[posicao2].id] = posicao1;
    // Inverte itens no heap
    std::swap(this->heap[posicao1], this->heap[posicao2]); 
}

// Inicializa Heap com chaves valendo infinito, exceto pela origem
HeapIndexado::HeapIndexado(std::vector<ItemHeap> &buffer_heap, std::vector<int> &buffer_posicoes, 
    int id_minimo, int id_maximo, int id_origem, unsigned long long custo_origem) : heap(buffer_heap), posicoes(buffer_posicoes) {

    if(id_maximo < id_minimo) {
        throw std::invalid_argument("[HeapIndexado] Id minimo " + std::to_string(id_minimo) + " supera id maximo " + std::to_string(id_maximo) + ".");
    } else if (id_origem < id_minimo || id_origem > id_maximo) {
        throw std::invalid_argument("[HeapIndexado] Id origem " + std::to_string(id_origem) + " esta fora da faixa [" + std::to_string(id_minimo) + ", " + std::to_string(id_maximo) + "].");
    }

    this->num_itens = 1 + id_maximo - id_minimo;
    this->id_minimo = id_minimo;
    this->id_maximo = id_maximo;
        
    // Construindo estrutura inicial para armazenar os itens de id na faixa [id_minimo, id_maximo]
    for(int i = 0; i < this->num_itens; i++) {
        this->heap[i].id = id_minimo + i;
        this->heap[i].chave = INFINITO;
        this->posicoes[id_minimo + i] = i;
    }

    this->heap[this->posicoes[id_origem]].chave = custo_origem;
    // Definindo a origem como raiz da árvore (troca de posição com o vértice que está na posição 0 (raiz))
    this->inverter_itens(0, this->posicoes[id_origem]);

    // RESULTADO: heap contém todos num_itens na faixa de id's especificada, armazenados em buffer_heap[0:num_itens-1]
    // sendo que a origem é a raiz (com custo finito) e os demais possuem chave infinita
}

HeapIndexado::~HeapIndexado() {

}

int HeapIndexado::get_num_itens() {
    return this->num_itens;
}

ItemHeap HeapIndexado::remover_topo() {
    if(this->nao_esta_vazio()) {
        this->num_itens--;
        ItemHeap topo = this->heap[0]; // Guarda o topo
        
        this->heap[0] = this->heap[this->num_itens]; // Troca a raiz pelo último item
        this->posicoes[this->heap[0].id] = 0; // Atualiza posição da nova raiz
        
        // Corrige heap: desce a árvore trocando inversões de pai e filho
        int posicao_item = 0;
        while(filho_esq(posicao_item) < this->num_itens) { // Enquanto heap[i] não é uma folha (= filho esquerdo existe)
            int esq = filho_esq(posicao_item);
            int dir = filho_dir(posicao_item);
            
            if(dir < this->num_itens) { // Se o filho direito existe
                if((this->heap[esq].chave < this->heap[posicao_item].chave) ||
                (this->heap[dir].chave < this->heap[posicao_item].chave))
                {
                    if(this->heap[esq].chave < this->heap[dir].chave) {
                        // Troca de posição com filho esquerdo
                        this->inverter_itens(posicao_item, esq);
                        posicao_item = esq;
                    } else {
                        // Troca de posição com filho direito
                        this->inverter_itens(posicao_item, dir);
                        posicao_item = dir;
                    }
                    
                } else {
                    break;
                }
            } else if(this->heap[esq].chave < this->heap[posicao_item].chave)  { // Se somente o filho esquerdo existe
                // Troca de posição com filho esquerdo
                this->inverter_itens(posicao_item, esq);
                posicao_item = esq;
            } else {
                break; // Heap já está válido
            }
        }

        this->posicoes[topo.id] = NULO; // Registra que o item foi removido
        
        return topo;
    } else {
        throw std::logic_error("[HeapIndexado] Tentativa de remover item de um heap vazio.");
    }
}

void HeapIndexado::decrementar_chave(int id, unsigned long long novo_valor) {
    if(id < this->id_minimo || id > this->id_maximo || this->posicoes[id] == NULO) {
        throw std::invalid_argument("[HeapIndexado] Item de id " + std::to_string(id) + " nao esta no heap.");
    }

    int posicao_item = this->posicoes[id];
    // Verifica se o novo valor é de fato decremental
    if (this->heap[posicao_item].chave > novo_valor) {
        this->heap[posicao_item].chave = novo_valor;
    } else {
        throw std::invalid_argument("[HeapIndexado] Novo valor da chave (" + std::to_string(novo_valor) + ") deve ser menor que a chave atual (" + std::to_string(this->heap[posicao_item].chave) + ") !");
    }
    // Corrige heap: sobe a árvore corrigindo inversões de pai e filho
    while(posicao_item > 0 && novo_valor < this->heap[pai(posicao_item)].chave) {
        int posicao_pai = pai(posicao_item);
        this->inverter_itens(posicao_item, posicao_pai);
        posicao_item = posicao_pai;
    }
}

bool HeapIndexado::nao_esta_vazio() {
    return this->num_itens > 0;
}
