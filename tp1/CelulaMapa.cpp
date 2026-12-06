#include "CelulaMapa.hpp"
#include <iostream>

CelulaMapa::CelulaMapa() {
    this->tempo_descobrimento_fas = CELULA_NAO_INICIALIZADA;
    this->tempo_descobrimento_artista = CELULA_NAO_INICIALIZADA;
    this->qtd_caminhos_seguros = 0;
}

void CelulaMapa::set_tempo_descobrimento_fas(int ts) {
    if(ts < 0)
        throw std::string("Tempo de descobrimento por fas " + std::to_string(ts) + " invalido.");

    this->tempo_descobrimento_fas = ts;
}

void CelulaMapa::set_tempo_descobrimento_artista(int ts) {
    if(ts < 0)
        throw std::string("Tempo de descobrimento por fas " + std::to_string(ts) + " invalido.");

    this->tempo_descobrimento_artista = ts;
}

void CelulaMapa::incrementar_qtd_caminhos_seguros(int qtd_novos_caminhos_descobertos) {
    if(qtd_novos_caminhos_descobertos < 0)
        throw std::string("Quantidade de novos caminhos descobertos " + std::to_string(qtd_novos_caminhos_descobertos) + " invalida.");

    this->qtd_caminhos_seguros = (this->qtd_caminhos_seguros + qtd_novos_caminhos_descobertos) % 1000000007;
}

int CelulaMapa::get_tempo_descobrimento_fas() {
    if(this->tempo_descobrimento_fas == CELULA_NAO_INICIALIZADA)
        throw std::string("Acesso invalido ao tempo de descobrimento de uma celula nao inicializada.");

    return this->tempo_descobrimento_fas;
}  

int CelulaMapa::get_tempo_descobrimento_artista() {
    if(this->tempo_descobrimento_artista == CELULA_NAO_INICIALIZADA)
        throw std::string("Acesso invalido ao tempo de descobrimento de uma celula nao inicializada.");

    return this->tempo_descobrimento_artista;
}

int CelulaMapa::get_qtd_caminhos_seguros() {
    return this->qtd_caminhos_seguros;
}
