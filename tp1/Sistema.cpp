#include "Sistema.hpp"
#include <iostream>

Sistema::Sistema() {
    this->mapa = nullptr;
}

Sistema::~Sistema() {
    delete this->mapa;
}

void Sistema::processar_entradas() {
    int linhas, colunas, velocidade_artista;
    std::cin >> linhas >> colunas >> velocidade_artista;

    int qtd_celulas_caminhaveis = 0;
    int qtd_fas = 0;
    int **M = new int*[linhas];
    for(int i = 0; i < linhas; i++) {
        M[i] = new int[colunas];
        for(int j = 0; j < colunas; j++) {
            char c;
            std::cin >> c;
            M[i][j] = c;

            if(M[i][j] == '#')
                continue;

            if(M[i][j] == 'F')
                qtd_fas++;

            qtd_celulas_caminhaveis++;
        }
    }

    // Criando um novo mapa com base nos valores obtidos da entrada padrão
    try {
        this->mapa = new Mapa(linhas, colunas, M, velocidade_artista, qtd_fas, qtd_celulas_caminhaveis);
    } catch(std::string msg_erro) {
        std::cerr << "ERRO NA CONSTRUÇÃO DO MAPA!" << std::endl;
        std::cerr << "Causa da falha: " << msg_erro << std::endl;
        this->mapa = nullptr;
    }

    for(int i = 0; i < linhas; i++)
        delete[] M[i];
    delete[] M;
}

void Sistema::exibir_solucao() {
    if(!this->mapa)
        throw std::string("Mapa nao foi inicializado apropriadamente.");

    // Computando solução através das simulações
    this->mapa->simular_movimentacao_fas();
    this->mapa->simular_movimentacao_artista();

    // Recuperando resultados produzidos
    int caminhos = this->mapa->get_qtd_caminhos_minimos_ate_o_camarim();
    int tempo = this->mapa->get_qtd_minima_movimentos_ate_o_camarim();
    if(tempo == INFINITO) // Caso o artista nunca alcance o camarim 
        tempo = -1;

    std::cout << tempo << " " << caminhos << std::endl;
}
