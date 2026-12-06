# TP1 - Fuga ate o Camarim

## Objetivo

Um artista precisa atravessar um mapa retangular e chegar ao camarim sem ser encontrado por grupos de fas. O mapa pode conter paredes, corredores, a posicao inicial do artista, o ponto de partida dos fas e o camarim.

Os fas ocupam todas as celulas livres atingiveis a partir de suas origens. A propagacao avanca uma celula por segundo. O artista se move com uma velocidade fixa: ele atravessa `V` celulas por segundo e nao pode ficar parado. Apos ser encontrada, uma celula permanece congestionada, mas o artista pode atravesa-la se chegar antes dos fas.

O objetivo da atividade e determinar:

- se existe um caminho seguro ate o camarim;
- o menor numero de movimentos desse caminho;
- quantos caminhos minimos distintos existem.

Se nao houver caminho seguro, a resposta e `-1 0`.

## Modelagem

O mapa pode ser interpretado como um grafo em grade:

- cada celula livre ou marcada como `A`, `F` ou `C` corresponde a um vertice;
- duas celulas sao ligadas quando compartilham um lado;
- paredes nao produzem vertices acessiveis;
- movimentos diagonais nao sao permitidos.

A primeira etapa e calcular a que instante os fas chegam a cada celula. Depois, a posicao do artista deve ser buscada no grafo levando em conta o tempo em que ele chega a cada vertice. Como o movimento do artista ocupa `T / V` segundos, a chegada em uma adjacente e sempre mais longa ou igual ao tempo previsto pela velocidade informada.

Ao contar caminhos, o menor numero de movimentos deve ser separado do menor tempo fisico: todas as respostas contam a mesma sequencia de vertices e consideram a chegada antes da expansao dos fas. Caminhos com a mesma sequencia de celulas sao contabilizados uma unica vez.

## Entrada

A entrada possui um unico caso.

```text
L C V
<L linhas do mapa>
```

- `2 <= L, C <= 100`;
- `1 <= V <= 5`;
- `L * C <= 10000`;
- os caracteres validos sao `.` (corredor), `#` (parede), `A` (artista), `F` (fas) e `C` (camarim);
- existe exatamente um `A`, exatamente um `C` e ao menos um `F`.

## Saida

Quando existe uma rota segura, imprima:

```text
T Q
```

`T` e o menor numero de movimentos do artista ate o camarim e `Q` e a quantidade de caminhos com exatamente `T` movimentos. Essa quantidade deve ser reduzida modulo `1 000 000 007`.

Caso contrario, imprima `-1 0`.

## Requisitos

- Implementacao em C ou C++;
- bibliotecas padrao;
- leitura pela entrada padrao e escrita pela saida padrao;
- compilacao por meio de `make`;
- a execucao deve gerar o executavel `tp01`.

```sh
make
./tp01 < casoTeste.txt
make clean
```

## Entregas

O trabalho deve incluir uma documentacao em PDF de ate cinco paginas explicando a modelagem do mapa como grafo, os algoritmos e estruturas utilizados, suas justificativas e a complexidade da solucao. A implementacao deve conter os arquivos-fonte e o Makefile necessarios.
