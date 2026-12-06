#include "Mapa.hpp"
#include <iostream>
#include <cassert>

// OBS: Id's das células criados de modo a facilitar a formação de subgrafos que representam uma subgrade
// gerada selecionando um intervalo de colunas contíguas da grade original (id's em um mesmo subgrafo serão contíguos)
int Mapa::calcular_id(int linha, int coluna) {
    return coluna * this->num_linhas + linha; // Cálculo do id considerando percurso por colunas da matriz de entrada 
}

Mapa::Mapa() {
    std::cin >> this->num_linhas >> this->num_colunas;
    this->num_celulas = this->num_linhas * this->num_colunas;

    // Armazenando custos recebidos
    this->custos.resize(this->num_celulas);
    for(int i = 0; i < this->num_linhas; i++) {
        for(int j = 0; j < this->num_colunas; j++) {
            std::cin >> this->custos[this->calcular_id(i, j)]; // Associando custo ao id correto
        }
    }

    this->grafo = std::make_unique<Grafo>(this->num_celulas, 4, this->custos);
    // Inicializando adjacências do grafo
    // OBS: Percorrendo matriz POR COLUNA!
    int id_vertice = 0;
    for(int j = 0; j < this->num_colunas; j++) {
        for(int i = 0; i < this->num_linhas; i++) {
            std::vector<int> &lista_adj = grafo->get_adjacentes(id_vertice);
            int contagem_vizinhos = 0;

            if(i > 0) // Verificando acessibilidade à célula acima
            {
                lista_adj[contagem_vizinhos++] = this->calcular_id(i - 1, j); // Registrando id do vizinho
            }
            if(i < this->num_linhas - 1) // Verificando acessibilidade à célula abaixo
            {
                lista_adj[contagem_vizinhos++] = this->calcular_id(i + 1, j); // Registrando id do vizinho
            }
            if(j > 0) // Verificando acessibilidade à célula esquerda
            {
                lista_adj[contagem_vizinhos++] = this->calcular_id(i, j - 1); // Registrando id do vizinho
            }
            if(j < this->num_colunas - 1) // Verificando acessibilidade à célula direita
            {
                lista_adj[contagem_vizinhos++] = this->calcular_id(i, j + 1); // Registrando id do vizinho
            }

            id_vertice++;
        }
    }
}

int Mapa::get_num_linhas() {
    return this->num_linhas;
}

int Mapa::get_num_colunas() {
    return this->num_colunas;
}

void Mapa::particionar_consultas(std::vector<Consulta> &consultas, int consultas_esq, int consultas_dir, int col_meio, int &i, int &j, int &k, int &l) {
    i = consultas_esq, j = consultas_dir;
    while(i <= j) {
        // Avança até encontrar uma inversão (coluna_origem > col_meio)
        while(i <= consultas_dir && consultas[i].get_coluna_origem() <= col_meio) { i++; }
        // Avança até encontrar uma inversão (coluna_origem <= col_meio)
        while(j >= consultas_esq && consultas[j].get_coluna_origem() > col_meio) { j--; }
    
        if(i <= j) {
            std::swap(consultas[i], consultas[j]);
            i++; j--;
        }
    }
    
    k = consultas_esq; l = j;
    while(k <= l) {
        // Avança até encontrar uma inversão (coluna_destino >= col_meio)
        while(k <= j && consultas[k].get_coluna_destino() < col_meio) { k++; }
        // Avança até encontrar uma inversão (coluna_destino < col_meio)
        while(l >= consultas_esq && consultas[l].get_coluna_destino() >= col_meio) { l--; }
    
        if(k <= l) {
            std::swap(consultas[l], consultas[k]);
            k++; l--;
        }
    }
    // RESULTADO: 
    // consultas[consultas_esq:l] contém todas as consultas em que coluna_origem <= coluna_destino < col_meio
    // consultas[k:j] contém todas as consultas em que coluna_origem <= col_meio <= coluna_destino
    // consultas[i:consultas_dir] contém todas as consultas em que col_meio < coluna_origem (<= coluna_destino, por construção das consultas)
}


void Mapa::processar_consultas(std::vector<unsigned long long> &respostas, std::vector<Consulta> &consultas, 
    std::vector<std::vector<unsigned long long>> &buffer_custos_minimos_coluna, 
    int consultas_esq, int consultas_dir, int col_esq, int col_dir) {

    // ============================= ETAPA DE DIVISÃO EM SUBPROBLEMAS ============================= //

    int col_meio = col_esq + (col_dir - col_esq) / 2;
    // OBS: coluna de meio = coluna que divide as células de origem e destino entre partições no mapa (ou contém alguma delas)
    int i; // Limite inferior das consultas com coluna de meio à direita de col_meio
    int j; // Limite superior das consultas a serem definitivamente respondidas (não passam para a próxima chamada recursiva)
    int k; // Limite inferior das consultas a serem definitivamente respondidas (não passam para a próxima chamada recursiva)
    int l; // Limite superior das consultas com coluna de meio à esquerda de col_meio

    this->particionar_consultas(consultas, consultas_esq, consultas_dir, col_meio, i, j, k, l);

    // ============================= ETAPA DE CONQUISTA ============================= //

    // Processando recursivamente consultas com coluna de meio superior
    if(i <= consultas_dir) {
        assert(col_meio+1 <= col_dir); 
        processar_consultas(respostas, consultas, buffer_custos_minimos_coluna, i, consultas_dir, col_meio + 1, col_dir);
    }

    // Processando recursivamente consultas com coluna de meio inferior
    if(l >= consultas_esq) {
        assert(col_meio-1 >= col_esq); 
        processar_consultas(respostas, consultas, buffer_custos_minimos_coluna, consultas_esq, l, col_esq, col_meio - 1);
    }

    // ============================= ETAPA DE COMBINAÇÃO ============================= //

    // Encontrando faixa de id's para o subgrafo dos vértices representando células de col_esq até col_dir na matriz de entrada
    int id_minimo = this->calcular_id(0, col_esq);
    int id_maximo = this->calcular_id(this->num_linhas - 1, col_dir);
    // Obtendo custos dos caminhos mínimos partindo de cada célula da coluna col_meio
    for(int linha = 0; linha < this->num_linhas; linha++) {
        this->grafo->executar_dijkstra_subgrafo(buffer_custos_minimos_coluna[linha], id_minimo, id_maximo, this->calcular_id(linha, col_meio));
    }
    
    // OBS: consultas em [k:j] (em que col_meio está entre a célula origem e o destino) 
    // serão definitivamente respondidas (último relaxamento da resposta), pois as únicas possibilidades
    // de caminho tomado entre origem e destino incluem vértices cruzando a coluna col_meio

    // Processando todas as consultas do subgrupo das consultas em [constultas_esq:consultas_dir]
    for(int q = consultas_esq; q <= consultas_dir; q++) {
        int id_consulta = consultas[q].get_id_consulta();
        int id_origem = consultas[q].get_id_origem();
        int id_destino = consultas[q].get_id_destino();

        for(int linha = 0; linha < this->num_linhas; linha++) {
            // Custo cruzando a célula (linha, col_meio) = custo da célula até a origem + custo da célula até o destino - custo da célula
            // OBS: Desconto do custo da célula é necessário pois ele é contabilizado duas vezes nos caminhos individuais
            unsigned long long custo = buffer_custos_minimos_coluna[linha][id_origem] + buffer_custos_minimos_coluna[linha][id_destino] 
                - this->custos[this->calcular_id(linha, col_meio)];
            // Relaxamento da resposta
            if(custo < respostas[id_consulta]) {
                respostas[id_consulta] = custo;
            }
        }
    }
}

void Mapa::responder_consultas_paradigma_divconq() {
    
    // ============================= LEITURA DAS CONSULTAS ============================= //

    int num_consultas;
    std::cin >> num_consultas;
    std::vector<Consulta> consultas(num_consultas);
    
    for(int i = 0; i < num_consultas; i++) {
        int l1, c1, l2, c2;
        std::cin >> l1 >> c1 >> l2 >> c2;
        // Inicializa consulta com os valores das colunas corrigidos e os id's dos vértices correspondentes calculados
        consultas[i].inicializar(i, this->calcular_id(l1 - 1, c1 - 1), c1 - 1, this->calcular_id(l2 - 1, c2 - 1), c2 - 1);
    }

    // ============================= PROCESSAMENTO DAS CONSULTAS ============================= //


    std::vector<unsigned long long> respostas(num_consultas, CUSTO_DESCONHECIDO);
    std::vector<std::vector<unsigned long long>> buffer_custos_minimos_coluna(this->num_linhas, std::vector<unsigned long long>(this->num_celulas));
    
    this->processar_consultas(respostas, consultas, buffer_custos_minimos_coluna, 0, num_consultas - 1, 0, this->num_colunas - 1);

    // ============================= EXIBIÇÃO DE RESPOSTAS ============================= //

    for(int i = 0; i < num_consultas; i++) {
        std::cout << respostas[i] << std::endl;
    }
}