#include "Fila.hpp"
#include <iostream>

NoFila::NoFila(int item) { this->item = item; }

Fila::Fila() {}

Fila::~Fila() {
    NoFila *remover;
    // Desalocando todos os nós da fila
    while(this->inicio) {
        remover = this->inicio;
        this->inicio = this->inicio->prox;
        delete remover;
    }
}

void Fila::enfileirar(int item) {
    if(this->inicio) { // Se a fila não está vazia
        // Insere item no final
        this->final->prox = new NoFila(item);
        this->final = this->final->prox;
    } else { // Caso contrário, este será o novo item inicial
        this->inicio = new NoFila(item);
        this->final = this->inicio;
    }
}

int Fila::desenfileirar() {
    if(!this->inicio)  
        throw std::string("Tentativa invalida de desenfileirar item de fila vazia.");
    
    NoFila *primeiro_fila = this->inicio;
    int item = primeiro_fila->item;

    this->inicio = this->inicio->prox;
    if(!this->inicio)  // Se a fila ficou vazia (final aponta para o nó que será removido)
        this->final = nullptr; // Anula ponteiro do final 

    delete primeiro_fila;

    return item;
}

bool Fila::nao_esta_vazia() const { 
    return this->inicio; 
}