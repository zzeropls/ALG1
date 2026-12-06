// Arquivo: CelulaMapa.hpp
// Conteudo: Definicao do TAD CelulaMapa

#ifndef CELULA_MAPA_H
#define CELULA_MAPA_H

#include <climits>
#define INFINITO INT_MAX
#define CELULA_NAO_INICIALIZADA INT_MIN

// Descrição: Representa uma célula caminhável do mapa
class CelulaMapa {
    private:
        int tempo_descobrimento_fas;
        int tempo_descobrimento_artista;
        int qtd_caminhos_seguros;
    public:
        CelulaMapa();

        void set_tempo_descobrimento_fas(int ts);
        void set_tempo_descobrimento_artista(int ts);
        void incrementar_qtd_caminhos_seguros(int qtd_novos_caminhos_descobertos);

        int get_tempo_descobrimento_fas();  
        int get_tempo_descobrimento_artista();
        int get_qtd_caminhos_seguros();
};

#endif