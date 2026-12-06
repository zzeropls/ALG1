# TP2 - Rotas na Mina

## Objetivo

Uma mina e representada por uma grade retangular com poucas linhas e muitas colunas. Cada celula possui um custo nao negativo de travessia. A central recebe varias consultas entre pares de posicoes e precisa informar o menor custo de um caminho entre cada par.

Um caminho pode percorrer celulas adjacentes na horizontal ou na vertical. O custo inclui a celula inicial e a celula final; assim, uma consulta com origem igual ao destino tem custo igual ao valor dessa celula.

O trabalho exige duas implementacoes corretas para o mesmo problema:

- uma solucao gulosa, usada como referencia;
- uma solucao baseada em divisao e conquista, projetada para lidar melhor com muitas consultas.

## Modelagem

A grade pode ser vista como um grafo com um vertice por celula. Vertices adjacentes na horizontal ou vertical estao ligados por uma aresta nao direcionada. Como o custo esta associado aos vertices, o custo de um caminho e a soma dos custos de todas as celulas visitadas.

As consultas sao conhecidas antes do processamento e nao alteram a grade. Por isso, as duas implementacoes devem reutilizar ou combinar informacoes da instancia em vez de resolver cada pergunta isoladamente.

### Solucao gulosa

A solucao gulosa toma decisoes locais segundo um criterio de custo. Deve manter explicitamente a estrategia adotada e servir tambem como referencia para comparar os resultados das duas abordagens.

### Solucao com divisao e conquista

A solucao com divisao e conquista separa o conjunto de consultas ou a estrutura do problema em partes menores. Cada parte e resolvida e os resultados sao combinados para produzir todas as respostas.

A documentacao deve tornar explicitos os subproblemas considerados, o caso-base, a etapa de combinacao e a justificativa de corretude.

## Entrada

A entrada possui uma grade e uma lista de consultas:

```text
H W
<H linhas com W custos>
Q
r1 c1 r2 c2
...
```

- `2 <= H <= 5`;
- `2 <= W <= 10000`;
- cada custo esta entre `0` e `10^6`;
- `1 <= Q <= 50000`;
- as coordenadas sao validas e comecam em 1.

O mesmo par pode aparecer varias vezes e a origem pode ser igual ao destino.

## Saida

Para cada consulta, imprima uma unica linha com o menor custo encontrado, na mesma ordem da entrada. As respostas devem usar inteiro de 64 bits.

## Analise experimental

A documentacao deve comparar as duas abordagens em funcao de `H`, `W` e, principalmente, `Q`. Os experimentos devem manter `H` pequeno e variar o numero de colunas e consultas.

Para cada configuracao, recomenda-se repetir as execucoes e registrar uma medida representativa, como a mediana do tempo e da memoria. As medicoes podem ser feitas por ferramenta externa ou pela saida de erro, mas nao podem contaminar a saida padrao dos programas.

## Compilacao

Os dois programas sao produzidos pelo Makefile desta pasta:

- `tp02-guloso`: solucao gulosa;
- `tp02-divconq`: solucao com divisao e conquista.

```sh
make
./tp02-guloso < casoTeste.txt
./tp02-divconq < casoTeste.txt
make clean
```

## Entregas

O trabalho deve incluir uma documentacao em PDF de ate seis paginas com identificacao, modelagem da grade, descricao das duas solucoes, demonstracao de corretude, complexidades de tempo e espaco e resultados experimentais. A entrega tambem deve conter os arquivos-fonte, o Makefile e instrucoes dos experimentos.
