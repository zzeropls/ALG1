#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <climits>

#define INFINITO ULLONG_MAX

unsigned long long dist_y(const std::vector<std::pair<long long, long long>> &enderecos, int i, int j) {
    long long d = enderecos[i].second - enderecos[j].second;
    d = (d < 0) ? -d : d;
    return d;
}

unsigned long long dist_x(const std::vector<std::pair<long long, long long>> &enderecos, int i, int j) {
    long long d = enderecos[i].first - enderecos[j].first;
    d = (d < 0) ? -d : d;
    return d;
}

int main() {
    int N; // Número de endereços
    std::cin >> N;

    std::vector<std::pair<long long, long long>> enderecos(N); // Pares (x, y) de coordenadas
    for(int i = 0; i < N; i++)
        std::cin >> enderecos[i].first >> enderecos[i].second;

    if(N == 2) { // Caso especial em que só existem dois endereços
        // Apenas a rota (E0, E1, E0) é possível
        std::cout << 2 * (dist_y(enderecos, 0, 1) + dist_x(enderecos, 0, 1)) << " 1\n";
    } else {
        std::sort(enderecos.begin(), enderecos.end()); // Ordenando pela coordenada x
    
        // Computando e armazenando distancias acumuladas considerando apenas o deslocamento no eixo y
        std::vector<unsigned long long> ACM(N); // Vetor de distâncias acumuladas
        ACM[0] = 0;
        for(int i = 1; i < N; i++)
            ACM[i] = ACM[i - 1] + dist_y(enderecos, i - 1, i);
    
        std::vector<unsigned long long> M(N, INFINITO); // Inicializando memória para armazenar as soluções intermediárias
        std::vector<unsigned long long> qtd_percursos_minimos(N); // Inicializando contador de percursos alternativos com custo mínimo
        M[1] = dist_y(enderecos, 0, 1); // Caso base da recorrência (custo mínimo em y das duas sequências com extremos em E1 e E0)
        qtd_percursos_minimos[1] = 1; // Caso base do contador (percursos mínimos distintos considerando os endereços até o 1)
        for(int i = 2; i < N; i++) {
            // Cálculo do custo mínimo em y e quantidade de percursos mínimos para duas sequências de endereços com extremos em Ei e Ei-1
            for(int h = 1; h < i; h++) {
                // Cálculo dos custos em y das sequências com sufixos (Eh-1, Ei) e (Eh, Eh+1, ..., Ei-2, Ei-1)
                unsigned long long dist_predita = dist_y(enderecos, h - 1, i) + M[h] + ACM[i - 1] - ACM[h];
                // Etapa de relaxamento das respostas
                if(dist_predita < M[i]) { // Novo mínimo encontrado
                    M[i] = dist_predita; // Relaxando resposta
                    // Número de sequencias alternativas corresponde ao número de possibilidades para formar, com custo mínimo,
                    // os prefixos das sequências iniciando em E0 e terminando em Eh em uma das sequências e Eh-1 na outra
                    qtd_percursos_minimos[i] = qtd_percursos_minimos[h]; 
                } else if(dist_predita == M[i]) { // Novo percurso com custo mínimo (até o momento) encontrado
                    // Incrementando o número de percursos alternativos (com custo mínimo) pelo número de percursos alternativos com os prefixos
                    // das sequências iniciando em E0 e terminando em Eh em uma das sequências e Eh-1 na outra
                    qtd_percursos_minimos[i] += qtd_percursos_minimos[h]; 
                }
            }
        }
    
        // Contabilizando o custo de conexão entre os percursos de ida e de volta (pelo eixo y) e percursos no eixo x
        unsigned long long custo_minimo = M[N - 1] + dist_y(enderecos, N - 2, N - 1) + 2 * dist_x(enderecos, 0, N - 1);
        // Contabilizando rotas equivalentes nos dois sentidos possíveis de se percorrer os percursos (cada sequência pode ser de ida ou de volta)
        unsigned long long qtd_rotas_minimas = qtd_percursos_minimos[N - 1] * 2;
        std::cout << custo_minimo << " " << qtd_rotas_minimas << "\n";
    }

    return 0;
}