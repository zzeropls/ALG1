// Arquivo: Mapa.hpp
// Conteudo: Definicao do TAD Mapa

#ifndef MAPA_H
#define MAPA_H

#include "Grafo.hpp"
#include "CelulaMapa.hpp"

#define INACESSIVEL -1111

// Descrição: Representa o mapa em que ocorrem as movimentações do artista e dos fãs
class Mapa {
    private:
        CelulaMapa *celulas = nullptr;
        int qtd_celulas;
        Grafo *movimentos = nullptr;
        int idx_artista;
        int idx_camarim;
        int qtd_fas, *idxs_fas;
        int velocidade_artista;
        
        // Descrição: Verifica se um novo passo do artista para a célula de índice idx_celula no tempo específicado será válido
        bool existe_caminho_minimo_e_seguro(int idx_celula, int tempo_descobrimento_atual);

        // Descrição: Mapeia caracteres da matriz de entrada para elementos do tipo CelulaMapa
        void inicializar_celulas(int linhas, int colunas, int **M);
        // Descrição: Mapeia adjacências entre elementos da matriz de entrada para adjacências em um grafo 
        void inicializar_movimentacoes(int linhas, int colunas, int **M);
    public:
        // Descrição: Faz o mapeamento lógico da matriz M recebida para um mapa modelado por grafo
        Mapa(int linhas, int colunas, int **M, int velocidade_artista, int qtd_fas, int qtd_celulas_caminhaveis);
        ~Mapa();

        // Descrição: Calcula menores tempos de descobrimento dos fãs para cada célula 
        // (considerando o alcance de um novo nível a cada velocidade_artista unidades de tempo)
        void simular_movimentacao_fas();
        // Descrição: Calcula menores tempos de descobrimento do artista para cada célula 
        // até alcançar o camarim ou ser alcançado pelos fãs (considerando um passo do artista como unidade de tempo)
        void simular_movimentacao_artista();

        int get_qtd_minima_movimentos_ate_o_camarim();
        int get_qtd_caminhos_minimos_ate_o_camarim();
};

#endif