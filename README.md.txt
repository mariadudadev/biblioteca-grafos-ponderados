# Biblioteca de Grafos com Pesos

Projeto desenvolvido em linguagem C para a disciplina de Teoria dos Grafos, da Universidade Federal de Viçosa – Campus Rio Paranaíba.

O trabalho consiste no desenvolvimento de uma biblioteca de grafos capaz de realizar operações sobre grafos direcionados e não direcionados, com arestas ponderadas, utilizando algoritmos de busca e de caminhos mínimos.

## Integrantes

- Maria Eduarda Gonçalves
- Diego Reis Evangelista Junior

## Funcionalidades

A biblioteca implementa os seguintes algoritmos:

- **BFS (Busca em Largura):** percorre os vértices de um grafo explorando primeiro os vizinhos mais próximos.
- **DFS (Busca em Profundidade):** realiza a exploração dos vértices seguindo os caminhos disponíveis em profundidade.
- **Dijkstra:** calcula caminhos mínimos em grafos com pesos não negativos.
- **Bellman-Ford:** calcula caminhos mínimos, permitindo a presença de arestas com pesos negativos e identificando ciclos negativos.
- **Floyd-Warshall:** calcula os caminhos mínimos entre todos os pares de vértices.

Também foram implementados mecanismos para carregamento e liberação de grafos, utilização de heap e execução de estudos de caso.

## Estrutura do projeto

```text
Biblioteca-Grafos-Com-Pesos/
│
├── src/
│   ├── main.c
│   ├── grafo.c
│   ├── grafo.h
│   ├── bfs.c
│   ├── bfs.h
│   ├── dfs.c
│   ├── dfs.h
│   ├── dijkstra.c
│   ├── dijkstra.h
│   ├── bellman_ford.c
│   ├── bellman_ford.h
│   ├── floyd_warshall.c
│   ├── floyd_warshall.h
│   ├── heap.c
│   ├── heap.h
│   ├── estudos_caso.c
│   └── estudos_caso.h
│
├── relatorio/
│   └── Trabalho_3.pdf
│
├── README.md
└── .gitignore
```

## Estruturas utilizadas

A representação dos grafos utiliza listas de adjacência, armazenando os vértices de destino e os respectivos pesos das arestas.

Essa estrutura permite o armazenamento eficiente das conexões, principalmente em grafos esparsos.

Para os algoritmos de caminhos mínimos, são utilizados vetores de distâncias e predecessores, permitindo armazenar os menores custos encontrados e reconstruir os caminhos.

## Experimentos

Foram realizados estudos de caso utilizando cinco grafos direcionados e ponderados, identificados como W1, W2, W3, W4 e W5.

Os experimentos avaliaram o comportamento do algoritmo Bellman-Ford em diferentes dimensões de grafos, considerando:

- Quantidade de vértices e arestas;
- Presença de ciclos negativos;
- Distâncias entre vértices selecionados;
- Tempo médio de execução.

Cada experimento foi executado dez vezes, utilizando a média dos tempos obtidos.

### Resultados do Bellman-Ford

| Grafo | Vértices | Arestas | Tempo médio |
|---|---:|---:|---:|
| W1 | 25.000 | 549.953 | 69,9774 s |
| W2 | 25.000 | 824.964 | 0,0500 s |
| W3 | 100.000 | 6.099.941 | 0,4219 s |
| W4 | 1.000.000 | 30.999.978 | 4,8469 s |
| W5 | 10.000.000 | 39.999.995 | 14,0501 s |

O grafo W1 apresentou um ciclo negativo que afetou os caminhos até o destino analisado, resultando em distâncias negativas ilimitadas.

Os resultados completos estão disponíveis no relatório do projeto.

## Limitações computacionais

Durante o desenvolvimento, foram observadas limitações relacionadas à execução do Floyd-Warshall em grafos de grandes dimensões.

O algoritmo possui complexidade de tempo O(V³) e espaço O(V²), tornando sua execução e seu consumo de memória elevados conforme aumenta a quantidade de vértices.

Por esse motivo, os experimentos com grafos maiores não foram realizados para esse algoritmo, embora sua implementação tenha sido testada em um grafo menor.

## Tecnologias utilizadas

- Linguagem C
- GCC / MinGW
- Listas de adjacência
- Estruturas de dados dinâmicas

## Observação sobre os arquivos de entrada

Os arquivos de entrada dos grafos utilizados nos experimentos não estão incluídos neste repositório devido ao seu tamanho.

O código espera os seguintes arquivos no diretório de execução:

- `grafo_W_1.txt`
- `grafo_W_2.txt`
- `grafo_W_3.txt`
- `grafo_W_4.txt`
- `grafo_W_5.txt`
- `grafo_teste.txt`

Portanto, para executar o programa, é necessário disponibilizar esses arquivos separadamente.

## Relatório

O relatório completo apresenta a metodologia de implementação, os experimentos realizados, os resultados obtidos e as conclusões do trabalho.

Consulte o arquivo `relatorio/Trabalho_3.pdf`.

---

**Universidade Federal de Viçosa – Campus Rio Paranaíba**

Sistemas de Informação | 2026