#include <stdio.h>   
#include <stdbool.h> 
#include <limits.h>   

#define N_VERTICES 10 
#define INFINITO INT_MAX 

int encontrarMinimaDistancia(int dist[], bool visitado[]) {
    int min = INFINITO;
    int indiceMin = -1;

    for (int v = 0; v < N_VERTICES; v++) {
        if (!visitado[v] && dist[v] <= min) {
            min = dist[v];
            indiceMin = v;
        }
    }
    return indiceMin;
}

void imprimirCaminho(int pai[], int destino) {
    if (pai[destino] == -1) {
        printf("%d", destino);
        return;
    }

    imprimirCaminho(pai, pai[destino]);
    printf(" -> %d", destino); 
}

void dijkstra(int grafo[N_VERTICES][N_VERTICES], int origem, int destino) {
    int dist[N_VERTICES];  
    bool visitado[N_VERTICES]; 
    int pai[N_VERTICES];    

    for (int i = 0; i < N_VERTICES; i++) {
        dist[i] = INFINITO;
        visitado[i] = false;
        pai[i] = -1; 
    }

    dist[origem] = 0;

    for (int count = 0; count < N_VERTICES - 1; count++) {
        int u = encontrarMinimaDistancia(dist, visitado);

        if (u == -1 || dist[u] == INFINITO) {
            break;
        }

        visitado[u] = true;

        for (int v = 0; v < N_VERTICES; v++) {
            if (!visitado[v] && grafo[u][v] != 0 && dist[u] != INFINITO &&
                dist[u] + grafo[u][v] < dist[v]) {
                dist[v] = dist[u] + grafo[u][v]; 
                pai[v] = u; 
            }
        }
    }

    printf("\n--- Resultado do Menor Caminho ---\n");

    if (dist[destino] == INFINITO) {
        printf("Nao foi possivel alcancar o vertice %d a partir do vertice %d.\n", destino, origem);
    } else {
        printf("Menor caminho de %d para %d: ", origem, destino);
        imprimirCaminho(pai, destino); 
        printf("\nCusto total do caminho: %d\n", dist[destino]);
    }
}

int main() {
    int grafo[N_VERTICES][N_VERTICES] = {
        {0, 4, 0, 0, 0, 0, 0, 8, 0, 0}, 
        {4, 0, 8, 0, 0, 0, 0, 11, 0, 0},
        {0, 8, 0, 7, 0, 4, 0, 0, 2, 0}, 
        {0, 0, 7, 0, 9, 14, 0, 0, 0, 0},
        {0, 0, 0, 9, 0, 10, 0, 0, 0, 0},
        {0, 0, 4, 14, 10, 0, 2, 0, 0, 0},
        {0, 0, 0, 0, 0, 2, 0, 1, 6, 0}, 
        {8, 11, 0, 0, 0, 0, 1, 0, 7, 0},
        {0, 0, 2, 0, 0, 0, 6, 7, 0, 0}, 
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}  
    };

    int origem, destino;

    printf("--- Algoritmo de Menor Caminho em Grafos (Dijkstra) ---\n");
    printf("O grafo possui %d vertices (0 a %d).\n\n", N_VERTICES, N_VERTICES - 1);

    do {
        printf("Digite o vertice de origem (0 a %d): ", N_VERTICES - 1);
        scanf("%d", &origem);
    } while (origem < 0 || origem >= N_VERTICES);

    do {
        printf("Digite o vertice de destino (0 a %d): ", N_VERTICES - 1);
        scanf("%d", &destino);
    } while (destino < 0 || destino >= N_VERTICES);

    dijkstra(grafo, origem, destino);

    printf("\n--- Aplicacoes Praticas ---\n");
    printf("Este algoritmo eh fundamental em diversos cenarios:\n");
    printf("- **Sistemas de Navegacao (GPS):** Encontrar a rota mais curta ou rapida entre dois pontos.\n");
    printf("- **Redes de Computadores:** Roteadores usam principios similares para enviar pacotes pela rota com menor latencia.\n");
    printf("- **Ciencia de Dados e IA:** Analise de redes sociais (conexoes entre pessoas), recomendacao de produtos (caminhos entre itens/usuarios).\n");

    return 0; 
}