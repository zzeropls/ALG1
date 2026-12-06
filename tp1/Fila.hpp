// Arquivo: Fila.hpp
// Conteudo: Definicao dos TAD's Fila e NoFila

#ifndef FILA_H
#define FILA_H

// Descrição: Classe auxiliar para compor uma Fila 
class NoFila {
    private:
        int item;
        NoFila* prox = nullptr;
    public:
        NoFila(int item);
        
    friend class Fila;
};

// Descrição: Fila via lista encadeada 
class Fila {
    private:
        NoFila *inicio = nullptr;
        NoFila *final = nullptr; 
    public:
        Fila();
        ~Fila();

        // Descrição: Insere novo item no final da fila
        void enfileirar(int item);

        // Descrição: Remove e retorna o primeiro da fila 
        int desenfileirar();

        bool nao_esta_vazia() const;
};

#endif