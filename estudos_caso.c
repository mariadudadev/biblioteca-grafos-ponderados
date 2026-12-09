
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <direct.h>

#include "estudos_caso.h"
#include "bellman_ford.h"

#define QUANTIDADE_EXECUCOES 10
#define QUANTIDADE_DESTINOS_AMOSTRA 10

static void imprimir_distancia(FILE *arquivo, double distancia) {
    if (isinf(distancia) && distancia < 0) {
        printf("%10s", "-INF");
        fprintf(arquivo, "%10s", "-INF");
    } else if (isinf(distancia)) {
        printf("%10s", "INF");
        fprintf(arquivo, "%10s", "INF");
    } else {
        printf("%10.2f", distancia);
        fprintf(arquivo, "%10.2f", distancia);
    }
}

static FILE *criar_relatorio_estudo(
    int indice_grafo,
    char *nome,
    size_t tamanho
) {
    char caminho[256];

    _mkdir("Resultados");

    for (int numero = 1; numero <= 9999; numero++) {
        snprintf(
            nome,
            tamanho,
            "Estudo_BellmanFord_Grafo_W_%d_%03d.txt",
            indice_grafo + 1,
            numero
        );

        snprintf(
            caminho,
            sizeof(caminho),
            "Resultados/%s",
            nome
        );

        FILE *teste = fopen(caminho, "r");

        if (teste == NULL) {
            return fopen(caminho, "w");
        }

        fclose(teste);
    }

    return NULL;
}

int executar_estudo_bellman_ford(
    const char *arquivo_grafo,
    int indice_grafo
) {
    Grafo grafo = {0};
    char erro[256] = {0};

    printf("\nCarregando grafo direcionado para o estudo de caso...\n");

    if (!grafo_carregar(
        arquivo_grafo,
        &grafo,
        1,
        erro,
        sizeof(erro)
    )) {
        printf("Erro ao carregar grafo: %s\n", erro);
        return 0;
    }

    if (grafo.num_vertices < 100) {
        printf(
            "O estudo exige pelo menos 100 vertices. "
            "Este grafo possui %d.\n",
            grafo.num_vertices
        );

        grafo_liberar(&grafo);
        return 0;
    }

    double *distancias = malloc(
        (size_t)grafo.num_vertices * sizeof(double)
    );

    int *proximos = malloc(
        (size_t)grafo.num_vertices * sizeof(int)
    );

    if (distancias == NULL || proximos == NULL) {
        printf("Erro ao alocar memoria.\n");

        free(distancias);
        free(proximos);
        grafo_liberar(&grafo);

        return 0;
    }

    int destino = 99;
    int ciclo_negativo = 0;
    int sucesso = 1;

    double tempos[QUANTIDADE_EXECUCOES] = {0};
    double soma_tempos = 0.0;
    double tempo_medio = 0.0;

    printf("\nExecutando Bellman-Ford %d vezes...\n",
        QUANTIDADE_EXECUCOES);

    for (int i = 0; i < QUANTIDADE_EXECUCOES; i++) {
        double tempo = 0.0;
        int ciclo_atual = 0;

        sucesso = bellman_ford_destino(
            &grafo,
            destino,
            distancias,
            proximos,
            &ciclo_atual,
            &tempo
        );

        if (!sucesso) {
            printf(
                "\nFalha na execucao %d do Bellman-Ford.\n",
                i + 1
            );

            break;
        }

        tempos[i] = tempo;
        soma_tempos += tempo;
        ciclo_negativo = ciclo_atual;

        printf(
            "Execucao %2d: %.8f segundos\n",
            i + 1,
            tempos[i]
        );
    }

    if (!sucesso) {
        free(distancias);
        free(proximos);
        grafo_liberar(&grafo);

        return 0;
    }

    tempo_medio = soma_tempos / QUANTIDADE_EXECUCOES;

    char nome_relatorio[128];

    FILE *relatorio = criar_relatorio_estudo(
        indice_grafo,
        nome_relatorio,
        sizeof(nome_relatorio)
    );

    if (relatorio == NULL) {
        printf("Nao foi possivel criar o relatorio.\n");

        free(distancias);
        free(proximos);
        grafo_liberar(&grafo);

        return 0;
    }

    printf("\n====================================\n");
    printf("    ESTUDO DE CASO - BELLMAN-FORD\n");
    printf("====================================\n");

    printf("\nGrafo: %s\n", arquivo_grafo);
    printf("Tipo: Direcionado\n");
    printf("Vertices: %d\n", grafo.num_vertices);
    printf("Arestas: %zu\n", grafo.num_arestas);
    printf("Arcos: %zu\n", grafo.num_arcos);
    printf("Destino: 100\n\n");

    printf("%10s | %10s\n", "Origem", "Distancia");
    printf("--------------------------------\n");

    fprintf(relatorio, "ESTUDO DE CASO - BELLMAN-FORD\n\n");
    fprintf(relatorio, "Grafo: %s\n", arquivo_grafo);
    fprintf(relatorio, "Tipo: Direcionado\n");
    fprintf(relatorio, "Vertices: %d\n", grafo.num_vertices);
    fprintf(relatorio, "Arestas: %zu\n", grafo.num_arestas);
    fprintf(relatorio, "Arcos: %zu\n", grafo.num_arcos);
    fprintf(relatorio, "Destino: 100\n\n");

    fprintf(relatorio, "%10s | %10s\n", "Origem", "Distancia");
    fprintf(relatorio, "--------------------------------\n");

    int origens[] = {9, 19, 29};

    for (int i = 0; i < 3; i++) {
        int origem = origens[i];

        printf("%10d | ", origem + 1);
        fprintf(relatorio, "%10d | ", origem + 1);

        imprimir_distancia(relatorio, distancias[origem]);

        printf("\n");
        fprintf(relatorio, "\n");
    }

    printf("\nCiclo negativo: %s\n",
        ciclo_negativo ? "Sim" : "Nao");

    fprintf(relatorio, "\nCiclo negativo: %s\n",
        ciclo_negativo ? "Sim" : "Nao");

    printf("\nTEMPOS DAS EXECUCOES\n");
    fprintf(relatorio, "\nTEMPOS DAS EXECUCOES\n");

    for (int i = 0; i < QUANTIDADE_EXECUCOES; i++) {
        printf(
            "Execucao %2d: %.8f segundos\n",
            i + 1,
            tempos[i]
        );

        fprintf(
            relatorio,
            "Execucao %2d: %.8f segundos\n",
            i + 1,
            tempos[i]
        );
    }

    printf("\nTempo medio: %.8f segundos\n", tempo_medio);

    fprintf(
        relatorio,
        "\nTempo medio: %.8f segundos\n",
        tempo_medio
    );

    /* ESTIMATIVA DO BELLMAN-FORD PARA TODOS OS PARES */

    int destinos_amostra[QUANTIDADE_DESTINOS_AMOSTRA] = {
        9, 19, 29, 39, 49, 59, 69, 79, 89, 99
    };

    double soma_amostra = 0.0;
    double media_amostra = 0.0;
    double estimativa_todos_pares = 0.0;

    printf("\n====================================\n");
    printf(" ESTIMATIVA - TODOS OS PARES\n");
    printf("====================================\n");

    printf("\nExecutando amostra de %d destinos...\n",
        QUANTIDADE_DESTINOS_AMOSTRA);

    for (int rodada = 0; rodada < QUANTIDADE_EXECUCOES; rodada++) {
        double tempo_rodada = 0.0;

        for (int i = 0; i < QUANTIDADE_DESTINOS_AMOSTRA; i++) {
            int ciclo_atual = 0;
            double tempo_execucao = 0.0;

            sucesso = bellman_ford_destino(
                &grafo,
                destinos_amostra[i],
                distancias,
                proximos,
                &ciclo_atual,
                &tempo_execucao
            );

            if (!sucesso) {
                printf(
                    "\nFalha na rodada %d, destino %d.\n",
                    rodada + 1,
                    destinos_amostra[i] + 1
                );

                fclose(relatorio);
                free(distancias);
                free(proximos);
                grafo_liberar(&grafo);

                return 0;
            }

            tempo_rodada += tempo_execucao;
        }

        soma_amostra += tempo_rodada;

        printf(
            "Rodada %2d: %.8f segundos\n",
            rodada + 1,
            tempo_rodada
        );

        fprintf(
            relatorio,
            "Rodada %2d: %.8f segundos\n",
            rodada + 1,
            tempo_rodada
        );
    }

    media_amostra = soma_amostra / QUANTIDADE_EXECUCOES;

    estimativa_todos_pares =
        media_amostra * grafo.num_vertices /
        QUANTIDADE_DESTINOS_AMOSTRA;

    printf("\nMedia da amostra: %.8f segundos\n", media_amostra);

    printf(
        "Estimativa para todos os pares: %.8f segundos\n",
        estimativa_todos_pares
    );

    fprintf(
        relatorio,
        "\nMedia da amostra: %.8f segundos\n",
        media_amostra
    );

    fprintf(
        relatorio,
        "Destinos avaliados: %d\n",
        QUANTIDADE_DESTINOS_AMOSTRA
    );

    fprintf(
        relatorio,
        "Rodadas: %d\n",
        QUANTIDADE_EXECUCOES
    );

    fprintf(
        relatorio,
        "Estimativa para todos os pares: %.8f segundos\n",
        estimativa_todos_pares
    );

    fprintf(
        relatorio,
        "\nObservacao: o tempo para todos os pares e uma estimativa "
        "proporcional ao numero de vertices, baseada na amostra "
        "de 10 destinos. Nao representa uma medicao completa.\n"
    );

    fclose(relatorio);

    printf("\nRelatorio salvo em: Resultados/%s\n", nome_relatorio);

    free(distancias);
    free(proximos);
    grafo_liberar(&grafo);

    return 1;
}
