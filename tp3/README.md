# TP3 - A Rota de Entrega

## Objetivo

Um entregador deve visitar varios enderecos em um plano e retornar ao ponto de partida seguindo uma rota bitonica.

Os enderecos sao numerados de oeste para leste pela coordenada `x`. O percurso comeca no endereco mais a oeste, avanca sempre para leste ate o endereco mais a leste e depois avanca sempre para oeste ate o ponto inicial. Nao pode haver outra inversao de sentido: o endereco mais a leste e o unico ponto em que a direcao muda.

Cada endereco recebe exatamente uma visita, seja na ida seja na volta. A tarefa e encontrar:

- o menor comprimento total da rota bitonica;
- quantas sequencias diferentes possuem esse comprimento.

A ida e a volta contam como rotas distintas quando produzem sequencias diferentes. Percorrer a mesma rota no sentido oposto tambem conta como uma rota separada.

## Modelagem

Cada trecho entre dois enderecos usa a distancia de Manhattan:

```text
|x1 - x2| + |y1 - y2|
```

O comprimento total soma todas as distancias percorridas, incluindo o trecho final do ultimo endereco da volta ate o ponto de partida.

Como os enderecos sao ordenados pela coordenada `x`, o estado da rota pode ser construido por meio dos indices dos dois lados da viagem. A programacao dinamica combina os menores caminhos ja conhecidos para decidir qual endereco sera acrescentado e quantas maneiras atingem cada custo.

Nao se deve guardar apenas o menor custo: tambem e necessario acumular o numero de rotas que o atingem, pois resultados parciais diferentes podem formar o mesmo comprimento final.

## Entrada

A entrada possui um unico caso:

```text
N
x1 y1
x2 y2
...
xN yN
```

- `2 <= N <= 64`;
- `-10^9 <= xi, yi <= 10^9`;
- todas as coordenadas `x` sao diferentes;
- os enderecos podem ser informados fora de ordem.

## Saida

Imprima uma linha:

```text
C Q
```

`C` e o menor comprimento da rota bitonica e `Q` e o numero de rotas que atingem esse comprimento. Os dois valores cabem em inteiro de 64 bits.

## Variante NP-completa

A restricao de sentido unico torna o problema bitonico adequado a programacao dinamica. Nao se pede implementar uma variante mais geral chamada Rota Livre, mas a documentacao deve discutir por que ela deixa de ser tratavel da mesma forma.

Em Rota Livre, o entregador pode visitar os enderecos em qualquer ordem, os custos podem ser arbitrarios para cada par de vertices e simetricos entre si, e existe um limite `K`. A pergunta e se existe um ciclo que visita todos os enderecos com custo total no maximo `K`.

A documentacao deve:

1. mostrar que Rota Livre pertence a NP e explicar um certificado verificavel;
2. apresentar uma reducao polinomial a partir de um problema conhecido, como o ciclo hamiltoniano em grafos nao direcionados;
3. explicar a construcao da entrada e provar a corretude nos dois sentidos;
4. justificar que a transformacao usa tempo polinomial.

Essa variante nao deve ser implementada.

## Implementacao

- C ou C++;
- bibliotecas padrao;
- entrada pela entrada padrao e saida pela saida padrao;
- compilacao por meio de `make`;
- executavel chamado `tp03`.

```sh
make
./tp03 < casoTeste.txt
make clean
```

## Entregas

O trabalho deve incluir uma documentacao em PDF de ate seis paginas com modelagem da rota, recorrencia, estruturas de dados, complexidade e a demonstracao da NP-completude pedida. A entrega tambem deve conter os arquivos-fonte e o Makefile.
