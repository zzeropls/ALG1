#include "Mapa.hpp"
#include "Fila.hpp"
#include <iostream>

Mapa::Mapa(int linhas, int colunas, int **M, int velocidade_artista, int qtd_fas, int qtd_celulas_caminhaveis) {
    this->velocidade_artista = velocidade_artista;
    // Inicializando como vazios os índices a serem encontrados posteriormente
    this->idx_artista = VAZIO;
    this->idx_camarim = VAZIO;
    // Alocando vetor para armazenar os índices dos fãs
    this->qtd_fas = qtd_fas;
    this->idxs_fas = new int[qtd_fas];
    // Variáveis para a simulação das movimentações pelo mapa
    this->qtd_celulas = qtd_celulas_caminhaveis;
    this->celulas = new CelulaMapa[qtd_celulas_caminhaveis];
    this->movimentos = new Grafo(qtd_celulas_caminhaveis, 4);

    try {
        this->inicializar_celulas(linhas, colunas, M);
        this->inicializar_movimentacoes(linhas, colunas, M);
    } catch(std::string msg_erro) {
        delete[] this->idxs_fas;
        delete[] this->celulas;
        delete this->movimentos;
        throw msg_erro;
    }
}

Mapa::~Mapa() {
    delete[] this->idxs_fas;
    delete[] this->celulas;
    delete this->movimentos;
}

void Mapa::inicializar_celulas(int linhas, int colunas, int **M) {
    int contagem_celulas = 0; // Contagem de células caminháveis
    int contagem_fas = 0;
    for(int i = 0; i < linhas; i++) {
        for(int j = 0; j < colunas; j++) {
            if(M[i][j] == '#') {
                M[i][j] = INACESSIVEL;
                continue;
            }

            if(M[i][j] == 'F') {
                this->idxs_fas[contagem_fas] = contagem_celulas;
                contagem_fas++;
            } else if(M[i][j] == 'A') {
                this->idx_artista = contagem_celulas;
            } else if(M[i][j] == 'C') {
                this->idx_camarim = contagem_celulas;
            }

            // Inicializando célula
            this->celulas[contagem_celulas].set_tempo_descobrimento_fas(INFINITO);
            this->celulas[contagem_celulas].set_tempo_descobrimento_artista(INFINITO);

            // Armazenando na matriz a posição da célula no vetor para recuperar as adjacências posteriormente
            // (utilizado no método "Mapa::inicializar_adjacencias()")
            M[i][j] = contagem_celulas;

            contagem_celulas++;
        }
    }

    if(contagem_fas != this->qtd_fas)
        throw std::string("Quantidade de fas recebida como parametro eh incompativel com a contagem realizada.");

    if(contagem_celulas != this->qtd_celulas)
        throw std::string("Quantidade de celulas recebida como parametro eh incompativel com a contagem realizada.");

    if(this->idx_artista == VAZIO)
        throw std::string("Artista nao localizado na matriz de entrada.");

    if(this->idx_camarim == VAZIO)
        throw std::string("Camarim nao localizado na matriz de entrada.");
}

void Mapa::inicializar_movimentacoes(int linhas, int colunas, int **M) {
    for(int i = 0; i < linhas; i++) {
        for(int j = 0; j < colunas; j++) {
            if(M[i][j] == INACESSIVEL)
                continue;

            int *lista_adj = this->movimentos->get_adjacentes(M[i][j]);
            int contagem_vizinhos = 0;

            if(i > 0 && M[i - 1][j] != INACESSIVEL) // Verificando acessibilidade à célula acima
            {
                lista_adj[contagem_vizinhos++] = M[i - 1][j];
            }
            if(i < linhas - 1 && M[i + 1][j] != INACESSIVEL) // Verificando acessibilidade à célula abaixo
            {
                lista_adj[contagem_vizinhos++] = M[i + 1][j];
            }
            if(j > 0 && M[i][j - 1] != INACESSIVEL) // Verificando acessibilidade à célula esquerda
            {
                lista_adj[contagem_vizinhos++] = M[i][j - 1];
            }
            if(j < colunas - 1 && M[i][j + 1] != INACESSIVEL) // Verificando acessibilidade à célula direita
            {
                lista_adj[contagem_vizinhos++] = M[i][j + 1];
            }
        }
    }
}

void Mapa::simular_movimentacao_fas() {    
    Fila proximas_visitas; // Criando fila de vértices a serem visitados
    for(int i = 0; i < this->qtd_fas; i++) {
        int grupo_de_fas = this->idxs_fas[i];
        this->celulas[grupo_de_fas].set_tempo_descobrimento_fas(0); // Tempo de descobrimento dos fãs por eles mesmos é 0
        proximas_visitas.enfileirar(grupo_de_fas);
    }
    
    // Percorrendo vértices por nível e armazenando tempos de descobrimento
    while(proximas_visitas.nao_esta_vazia()) { 
        int vertice = proximas_visitas.desenfileirar();
        int tempo_atual = this->celulas[vertice].get_tempo_descobrimento_fas();

        int *lista_adj = this->movimentos->get_adjacentes(vertice); // Obtendo células alcançáveis (adjacentes)
        for(int i = 0; lista_adj[i] != VAZIO; i++) { // Percorrendo vértices vizinhos
            int celula_vizinha = lista_adj[i];

            // Verificando se a simulação atual alcança a célula vizinha mais rápido do que as demais simulações (até o momento)
            if(this->celulas[celula_vizinha].get_tempo_descobrimento_fas() > tempo_atual + this->velocidade_artista) { 
                this->celulas[celula_vizinha].set_tempo_descobrimento_fas(tempo_atual + this->velocidade_artista); // Registrando novo tempo encontrado
                proximas_visitas.enfileirar(celula_vizinha); // Adiciona na fila de visitações
            }
        }
    }
}

bool Mapa::existe_caminho_minimo_e_seguro(int idx_celula, int tempo_descobrimento_atual) {
    return (this->celulas[idx_celula].get_tempo_descobrimento_artista() >= tempo_descobrimento_atual) // Caminho até a célula é mínimo
            && 
           (tempo_descobrimento_atual < this->celulas[idx_celula].get_tempo_descobrimento_fas()); // Caminho até a célula é seguro
}

void Mapa::simular_movimentacao_artista() {
    this->celulas[this->idx_artista].set_tempo_descobrimento_artista(0); // Tempo de descobrimento do artista por ele mesmo é 0
    this->celulas[this->idx_artista].incrementar_qtd_caminhos_seguros(1); // Existe um caminho mínimo seguro do artista até ele mesmo
    Fila proximas_visitas; // Criando fila de vértices a serem visitados
    proximas_visitas.enfileirar(this->idx_artista);

    // Percorrendo vértices por nível e armazenando tempos de descobrimento
    while(proximas_visitas.nao_esta_vazia()) { 
        int vertice = proximas_visitas.desenfileirar();

        if(vertice == this->idx_camarim)
            break; // Interrompendo a procura. Camarim alcançado em segurança!
        
        // Verificando se ainda é possível chegar até o camarim em segurança
        int tempo_descobrimento_atual = 1 + this->celulas[vertice].get_tempo_descobrimento_artista();
        if(tempo_descobrimento_atual >= this->celulas[this->idx_camarim].get_tempo_descobrimento_fas())
            break; // Interrompendo a procura já que os próximos vértices terão tempo maior ou igual ao atual, mas este já é inviável

        int *lista_adj = this->movimentos->get_adjacentes(vertice); // Obtendo células alcançáveis (adjacentes)
        for(int i = 0; lista_adj[i] != VAZIO; i++) { // Percorrendo vértices vizinhos
            int celula_vizinha = lista_adj[i];

            // Verificando se a simulação atual alcança a célula mais rápido do que as demais (até o momento)
            // OU alcança NO MESMO TEMPO (permite repetição de vértices visitados para a computação de soluções alternativas)
            if(this->existe_caminho_minimo_e_seguro(celula_vizinha, tempo_descobrimento_atual)) { 
                // Aumentando a quantidade de caminhos seguros (mínimos) encontrados até a célula
                this->celulas[celula_vizinha].incrementar_qtd_caminhos_seguros(this->celulas[vertice].get_qtd_caminhos_seguros());

                // Adiciona na fila de visitações somente quando é uma rota estritamente mais curta até a célula descoberta
                // (Garante que a visitação será única por vértice)
                if(this->celulas[celula_vizinha].get_tempo_descobrimento_artista() > tempo_descobrimento_atual) {
                    this->celulas[celula_vizinha].set_tempo_descobrimento_artista(tempo_descobrimento_atual);
                    proximas_visitas.enfileirar(celula_vizinha); 
                }
            }
        }
    }
}

int Mapa::get_qtd_minima_movimentos_ate_o_camarim() {
    return this->celulas[this->idx_camarim].get_tempo_descobrimento_artista();
}

int Mapa::get_qtd_caminhos_minimos_ate_o_camarim() {
    return this->celulas[this->idx_camarim].get_qtd_caminhos_seguros();
}
