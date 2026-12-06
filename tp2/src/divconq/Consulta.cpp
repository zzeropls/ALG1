#include "Consulta.hpp"

Consulta::Consulta() {

}

void Consulta::inicializar(int id_consulta, int id1, int c1, int id2, int c2) {
    this->id_consulta = id_consulta;
    // Impedindo a origem de estar à direita do destino (considerando as células da matriz de entrada)
    if(c1 <= c2) {
        this->coluna_origem = c1;
        this->id_origem = id1;
        this->coluna_destino = c2;
        this->id_destino = id2;
    } else {
        this->coluna_origem = c2;
        this->id_origem = id2;
        this->coluna_destino = c1;
        this->id_destino = id1;
    }
}

int Consulta::get_coluna_origem() {
    return this->coluna_origem;
}

int Consulta::get_coluna_destino() {
    return this->coluna_destino;
}

int Consulta::get_id_origem() {
    return this->id_origem;
}

int Consulta::get_id_destino() {
    return this->id_destino;
}

int Consulta::get_id_consulta() {
    return this->id_consulta;
}
