// Arquivo: Consulta.hpp
// Conteudo: Definicao do TAD Consulta

#ifndef CONSULTA_H
#define CONSULTA_H

// Descrição: TAD auxiliar para representar uma consulta recebida
class Consulta {
    private:
        int id_origem, id_destino, id_consulta;
        int coluna_origem, coluna_destino;
    public:
        Consulta();
        // Descrição: Inicializa a consulta considerando a regra de que a coluna da célula origem deve ser menor ou igual à de destino
        void inicializar(int id_consulta, int id1, int c1, int id2, int c2);
        int get_coluna_origem();
        int get_coluna_destino();
        int get_id_origem();
        int get_id_destino();
        int get_id_consulta();
};

#endif