
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
#include <math.h>
#include <direct.h>

#include "grafo.h"
#include "bfs.h"
#include "dfs.h"
#include "dijkstra.h"
#include "bellman_ford.h"
#include "floyd_warshall.h"
#include "estudos_caso.h"

#define QUANTIDADE_GRAFOS 6

const char *arquivos[QUANTIDADE_GRAFOS] = {
    "grafo_W_1.txt",
    "grafo_W_2.txt",
    "grafo_W_3.txt",
    "grafo_W_4.txt",
    "grafo_W_5.txt",
    "grafo_teste.txt"
};

const char *nomes_algoritmos[] = {
    "BFS",
    "DFS",
    "Dijkstra",
    "BellmanFord",
    "FloydWarshall"
};

int ler_opcao(void) {
    int opcao;
    int resultado = scanf("%d", &opcao);
    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF);

    if (resultado != 1) {
        return -1;
    }

    return opcao;
}

int ler_vertice(const char *mensagem, int quantidade) {
    int vertice;

    printf("%s", mensagem);
    vertice = ler_opcao();

    if (vertice < 1 || vertice > quantidade) {
        printf("Vertice invalido.\n");
        return -1;
    }

    return vertice - 1;
}

void saida_dupla(FILE *arquivo, const char *formato, ...) {
    va_list argumentos;
    va_list copia;

    va_start(argumentos, formato);
    va_copy(copia, argumentos);

    vprintf(formato, argumentos);
    vfprintf(arquivo, formato, copia);

    va_end(copia);
    va_end(argumentos);
}

void imprimir_distancia(FILE *arquivo, double distancia) {
    if (isinf(distancia) && distancia < 0) {
        saida_dupla(arquivo, "%10s", "-INF");
    } else if (isinf(distancia)) {
        saida_dupla(arquivo, "%10s", "INF");
    } else {
        saida_dupla(arquivo, "%10.2f", distancia);
    }
}

FILE *criar_relatorio(
    int indice_grafo,
    int algoritmo,
    char *nome_arquivo,
    size_t tamanho
) {
    char caminho[256];

    _mkdir("Resultados");

    for (int numero = 1; numero <= 9999; numero++) {
        snprintf(
            nome_arquivo,
            tamanho,
            "Grafo_W_%d_%s_%03d.txt",
            indice_grafo + 1,
            nomes_algoritmos[algoritmo - 1],
            numero
        );

        snprintf(
            caminho,
            sizeof(caminho),
            "Resultados/%s",
            nome_arquivo
        );

        FILE *teste = fopen(caminho, "r");

        if (teste == NULL) {
            return fopen(caminho, "w");
        }

        fclose(teste);
    }

    return NULL;
}

static void imprimir_caminho_floyd(
    FILE *relatorio,
    int n,
    const int *pais,
    int origem,
    int destino
) {
    int *caminho = malloc((size_t)(n + 1) * sizeof(int));

    if (caminho == NULL) {
        fprintf(relatorio, "caminho indisponivel");
        return;
    }

    int quantidade = 0;
    int atual = destino;

    caminho[quantidade++] = atual;

    while (atual != origem && quantidade <= n) {
        atual = pais[(size_t)origem * n + atual];

        if (atual < 0 || atual >= n) {
            break;
        }

        caminho[quantidade++] = atual;
    }

    if (atual != origem) {
        fprintf(relatorio, "inalcancavel");
    } else {
        for (int i = quantidade - 1; i >= 0; i--) {
            fprintf(relatorio, "%d", caminho[i] + 1);

            if (i > 0) {
                fprintf(relatorio, " -> ");
            }
        }
    }

    free(caminho);
}

void menu_grafos(void) {
    printf("\n====================================\n");
    printf("       SELECIONE O GRAFO\n");
    printf("====================================\n\n");

    for (int i = 0; i < QUANTIDADE_GRAFOS; i++) {
        printf("%d - %s\n", i + 1, arquivos[i]);
    }

    printf("0 - Cancelar\n\n");
    printf("Opcao: ");
}

void menu_direcionamento(void) {
    printf("\n====================================\n");
    printf("       TIPO DO GRAFO\n");
    printf("====================================\n\n");

    printf("1 - Direcionado\n");
    printf("2 - Nao direcionado\n");
    printf("\nOpcao: ");
}

void menu_algoritmos(int indice_grafo, const Grafo *grafo) {
    printf("\n====================================\n");
    printf("       TRABALHO DE GRAFOS - P3\n");
    printf("====================================\n");

    printf("\nGrafo atual: %s\n", arquivos[indice_grafo]);
    printf("Tipo: %s\n",
        grafo->direcionado ? "Direcionado" : "Nao direcionado");

    printf("\nSelecione o algoritmo:\n\n");
    printf("1 - Busca em Largura (BFS)\n");
    printf("2 - Busca em Profundidade (DFS)\n");
    printf("3 - Dijkstra\n");
    printf("4 - Bellman-Ford\n");
    printf("5 - Floyd-Warshall\n");
    printf("6 - Estudos de caso\n");
    printf("7 - Atualizar/trocar grafo\n");
    printf("0 - Sair\n\n");
    printf("Opcao: ");
}

int selecionar_grafo(void) {
    menu_grafos();

    int opcao = ler_opcao();

    if (opcao < 1 || opcao > QUANTIDADE_GRAFOS) {
        return -1;
    }

    return opcao - 1;
}

int selecionar_direcionamento(void) {
    while (1) {
        menu_direcionamento();

        int opcao = ler_opcao();

        if (opcao == 1) {
            return 1;
        }

        if (opcao == 2) {
            return 0;
        }

        printf("\nOpcao invalida. Digite 1 ou 2.\n");
    }
}

int carregar_grafo(
    int indice,
    Grafo *grafo,
    int direcionado
) {
    char erro[256] = {0};

    printf("\nCarregando %s...\n", arquivos[indice]);

    if (!grafo_carregar(
        arquivos[indice],
        grafo,
        direcionado,
        erro,
        sizeof(erro)
    )) {
        printf("Erro ao carregar o grafo: %s\n", erro);
        return 0;
    }

    printf("\nGrafo carregado com sucesso!\n");
    printf("Tipo: %s\n",
        grafo->direcionado ? "Direcionado" : "Nao direcionado");
    printf("Vertices: %d\n", grafo->num_vertices);
    printf("Arestas: %zu\n", grafo->num_arestas);
    printf("Arcos: %zu\n", grafo->num_arcos);

    return 1;
}

void executar_algoritmo(
    Grafo *grafo,
    int indice_grafo,
    int algoritmo
) {
    int n = grafo->num_vertices;
    int sucesso = 0;
    double tempo = 0.0;

    char nome_relatorio[128];

    FILE *relatorio = criar_relatorio(
        indice_grafo,
        algoritmo,
        nome_relatorio,
        sizeof(nome_relatorio)
    );

    if (relatorio == NULL) {
        printf("Nao foi possivel criar o relatorio.\n");
        return;
    }

    saida_dupla(relatorio,
        "\n====================================\n");
    saida_dupla(relatorio,
        "       RELATORIO DE EXECUCAO\n");
    saida_dupla(relatorio,
        "====================================\n\n");

    fprintf(relatorio, "Grafo: %s\n", arquivos[indice_grafo]);
    fprintf(relatorio, "Tipo: %s\n",
        grafo->direcionado ? "Direcionado" : "Nao direcionado");
    fprintf(relatorio, "Vertices: %d\n", grafo->num_vertices);
    fprintf(relatorio, "Arestas: %zu\n", grafo->num_arestas);
    fprintf(relatorio, "Arcos: %zu\n", grafo->num_arcos);
    fprintf(relatorio, "Algoritmo: %s\n\n", nomes_algoritmos[algoritmo - 1]);

    if (algoritmo != 5) {
        printf("Grafo: %s | Algoritmo: %s\n",
            arquivos[indice_grafo], nomes_algoritmos[algoritmo - 1]);
    }

    if (algoritmo == 1) {
        int origem = ler_vertice(
            "Informe o vertice de origem: ",
            n
        );

        if (origem != -1) {
            int *distancias = malloc((size_t)n * sizeof(int));
            int *pais = malloc((size_t)n * sizeof(int));

            if (distancias != NULL && pais != NULL) {
                sucesso = bfs(grafo, origem, distancias, pais, &tempo);

                if (sucesso) {
                    saida_dupla(relatorio,
                        "\nOrigem: %d\n\n", origem + 1);

                    for (int i = 0; i < n; i++) {
                        saida_dupla(relatorio,
                            "Vertice %d | Distancia: ", i + 1);

                        if (distancias[i] == -1) {
                            saida_dupla(relatorio, "Inalcancavel");
                        } else {
                            saida_dupla(relatorio, "%d", distancias[i]);
                        }

                        saida_dupla(relatorio, " | Pai: ");

                        if (pais[i] == -1) {
                            saida_dupla(relatorio, "-\n");
                        } else {
                            saida_dupla(relatorio, "%d\n", pais[i] + 1);
                        }
                    }
                }
            } else {
                printf("Erro ao alocar memoria.\n");
            }

            free(distancias);
            free(pais);
        }
    }

    else if (algoritmo == 2) {
        int origem = ler_vertice(
            "Informe o vertice de origem: ",
            n
        );

        if (origem != -1) {
            int *profundidades = malloc((size_t)n * sizeof(int));
            int *pais = malloc((size_t)n * sizeof(int));

            if (profundidades != NULL && pais != NULL) {
                sucesso = dfs(
                    grafo,
                    origem,
                    profundidades,
                    pais,
                    &tempo
                );

                if (sucesso) {
                    saida_dupla(relatorio,
                        "\nOrigem: %d\n\n", origem + 1);

                    for (int i = 0; i < n; i++) {
                        saida_dupla(relatorio,
                            "Vertice %d | Profundidade: ", i + 1);

                        if (profundidades[i] == -1) {
                            saida_dupla(relatorio, "Inalcancavel");
                        } else {
                            saida_dupla(relatorio, "%d",
                                profundidades[i]);
                        }

                        saida_dupla(relatorio, " | Pai: ");

                        if (pais[i] == -1) {
                            saida_dupla(relatorio, "-\n");
                        } else {
                            saida_dupla(relatorio, "%d\n", pais[i] + 1);
                        }
                    }
                }
            } else {
                printf("Erro ao alocar memoria.\n");
            }

            free(profundidades);
            free(pais);
        }
    }

    else if (algoritmo == 3) {
        int origem = ler_vertice(
            "Informe o vertice de origem: ",
            n
        );

        if (origem != -1) {
            double *distancias = malloc((size_t)n * sizeof(double));
            int *pais = malloc((size_t)n * sizeof(int));

            if (distancias != NULL && pais != NULL) {
                sucesso = dijkstra_heap(
                    grafo,
                    origem,
                    distancias,
                    pais,
                    &tempo
                );

                if (sucesso) {
                    saida_dupla(relatorio,
                        "\nOrigem: %d\n\n", origem + 1);

                    for (int i = 0; i < n; i++) {
                        saida_dupla(relatorio,
                            "Vertice %d | Distancia: ", i + 1);

                        if (isinf(distancias[i])) {
                            saida_dupla(relatorio, "Inalcancavel");
                        } else {
                            saida_dupla(relatorio, "%.2f", distancias[i]);
                        }

                        saida_dupla(relatorio, " | Pai: ");

                        if (pais[i] == -1) {
                            saida_dupla(relatorio, "-\n");
                        } else {
                            saida_dupla(relatorio, "%d\n", pais[i] + 1);
                        }
                    }
                }
            } else {
                printf("Erro ao alocar memoria.\n");
            }

            free(distancias);
            free(pais);
        }
    }

    else if (algoritmo == 4) {
        int destino = ler_vertice(
            "Informe o vertice de destino: ",
            n
        );

        if (destino != -1) {
            double *distancias = malloc((size_t)n * sizeof(double));
            int *proximos = malloc((size_t)n * sizeof(int));
            int ciclo_negativo = 0;

            if (distancias != NULL && proximos != NULL) {
                sucesso = bellman_ford_destino(
                    grafo,
                    destino,
                    distancias,
                    proximos,
                    &ciclo_negativo,
                    &tempo
                );

                if (sucesso) {
                    saida_dupla(relatorio,
                        "\nDestino: %d\n\n", destino + 1);

                    for (int i = 0; i < n; i++) {
                        saida_dupla(relatorio,
                            "Vertice %d | Distancia: ", i + 1);

                        imprimir_distancia(relatorio, distancias[i]);

                        saida_dupla(relatorio, " | Proximo: ");

                        if (proximos[i] == -1) {
                            saida_dupla(relatorio, "-\n");
                        } else {
                            saida_dupla(relatorio, "%d\n",
                                proximos[i] + 1);
                        }
                    }

                    saida_dupla(relatorio,
                        "\nCiclo negativo: %s\n",
                        ciclo_negativo ? "Sim" : "Nao");
                }
            } else {
                printf("Erro ao alocar memoria.\n");
            }

            free(distancias);
            free(proximos);
        }
    }

    else if (algoritmo == 5) {
        if ((size_t)n > SIZE_MAX / (size_t)n) {
            saida_dupla(relatorio,
                "Quantidade de vertices excede o limite.\n");
        } else {
            size_t total = (size_t)n * (size_t)n;

            if (total > SIZE_MAX / sizeof(double) ||
                total > SIZE_MAX / sizeof(int)) {
                saida_dupla(relatorio,
                    "Tamanho das matrizes excede o limite.\n");
            } else {
                double *distancias = malloc(total * sizeof(double));
                int *pais = malloc(total * sizeof(int));
                int ciclo_negativo = 0;

                if (distancias != NULL && pais != NULL) {
                    printf("\nExecutando Floyd-Warshall...\n");

                    sucesso = floyd_warshall(
                        grafo,
                        distancias,
                        pais,
                        &ciclo_negativo,
                        &tempo
                    );

                    if (sucesso) {
                        const int vertices[] = {10, 20, 30, 40, 50};
                        const int quantidade_vertices = 5;

                        fprintf(relatorio,
                            "\nDistancias e caminhos entre vertices selecionados\n");

                        printf("Floyd-Warshall concluido.\n");

                        for (int i = 0; i < quantidade_vertices; i++) {
                            int origem = vertices[i] - 1;

                            if (origem < 0 || origem >= n) {
                                continue;
                            }

                            for (int j = 0; j < quantidade_vertices; j++) {
                                int destino = vertices[j] - 1;

                                if (destino < 0 || destino >= n) {
                                    continue;
                                }

                                double distancia =
                                    distancias[(size_t)origem * n + destino];

                                fprintf(relatorio,
                                    "%d -> %d | Distancia: ",
                                    vertices[i], vertices[j]);

                                if (isinf(distancia) && distancia < 0) {
                                    fprintf(relatorio,
                                        "-INF | Caminho: afetado por ciclo negativo\n");
                                } else if (isinf(distancia)) {
                                    fprintf(relatorio,
                                        "INF | Caminho: inalcancavel\n");
                                } else {
                                    fprintf(relatorio, "%.2f | Caminho: ",
                                        distancia);

                                    imprimir_caminho_floyd(
                                        relatorio,
                                        n,
                                        pais,
                                        origem,
                                        destino
                                    );

                                    fprintf(relatorio, "\n");
                                }
                            }
                        }

                        fprintf(relatorio, "Ciclo negativo: %s\n",
                            ciclo_negativo ? "Sim" : "Nao");
                    }
                } else {
                    printf("Erro ao alocar memoria.\n");

                    saida_dupla(relatorio,
                        "Erro ao alocar as matrizes do algoritmo.\n");
                }

                free(distancias);
                free(pais);
            }
        }
    }

    if (sucesso) {
        fprintf(relatorio, "\nTempo de execucao: %.8f segundos\n", tempo);
    } else {
        fprintf(relatorio,
            "\nAlgoritmo nao executado ou execucao sem sucesso.\n");
    }

    fclose(relatorio);

    printf("Relatorio: Resultados/%s\n", nome_relatorio);
    printf("Status: %s\n", sucesso ? "concluido" : "nao executado");

    if (sucesso) {
        printf("Tempo: %.6f segundos\n", tempo);
    }
}

int main(void) {
    int indice_grafo = selecionar_grafo();

    if (indice_grafo == -1) {
        printf("\nNenhum grafo selecionado. Encerrando.\n");
        return 0;
    }

    int direcionado = selecionar_direcionamento();

    Grafo grafo = {0};

    if (!carregar_grafo(indice_grafo, &grafo, direcionado)) {
        printf("\nNao foi possivel carregar o grafo.\n");
        return 1;
    }

    while (1) {
        menu_algoritmos(indice_grafo, &grafo);

        int opcao = ler_opcao();

        if (opcao == 0) {
            printf("\nEncerrando o programa.\n");
            break;
        }

        if (opcao >= 1 && opcao <= 5) {
            executar_algoritmo(
                &grafo,
                indice_grafo,
                opcao
            );

            printf("\nPressione ENTER para voltar ao menu...");
            getchar();
        }

        else if (opcao == 6) {
            executar_estudo_bellman_ford(
                arquivos[indice_grafo],
                indice_grafo
            );

            printf("\nPressione ENTER para voltar ao menu...");
            getchar();
        }

        else if (opcao == 7) {
            printf("\nDeseja carregar outro grafo ou atualizar o atual?\n");
            printf("1 - Escolher outro grafo\n");
            printf("2 - Recarregar o grafo atual\n");
            printf("0 - Cancelar\n");
            printf("\nOpcao: ");

            int escolha = ler_opcao();

            if (escolha == 1) {
                int novo_indice = selecionar_grafo();

                if (novo_indice != -1) {
                    int novo_direcionado = selecionar_direcionamento();
                    Grafo novo_grafo = {0};

                    if (carregar_grafo(
                        novo_indice,
                        &novo_grafo,
                        novo_direcionado
                    )) {
                        grafo_liberar(&grafo);
                        grafo = novo_grafo;
                        indice_grafo = novo_indice;
                        direcionado = novo_direcionado;
                    } else {
                        printf("O grafo anterior sera mantido.\n");
                    }
                }
            }

            else if (escolha == 2) {
                Grafo novo_grafo = {0};

                if (carregar_grafo(
                    indice_grafo,
                    &novo_grafo,
                    direcionado
                )) {
                    grafo_liberar(&grafo);
                    grafo = novo_grafo;
                } else {
                    printf("O grafo anterior sera mantido.\n");
                }
            }
        }

        else {
            printf("\nOpcao invalida.\n");
        }
    }

    grafo_liberar(&grafo);

    return 0;
}
