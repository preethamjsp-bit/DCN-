
#include <stdio.h>
#define INF 9999

void printPath(int parent[], int v) {
    if (parent[v] != -1) {
        printPath(parent, parent[v]);
        printf(" -> ");
    }
    printf("%d", v);
}

int main() {
    int n, src, g[20][20], dist[20], parent[20];

    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter cost matrix (0 if no edge):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &g[i][j]);
    printf("Enter source (0 to %d): ", n - 1);
    scanf("%d", &src);

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    /* relax all edges n-1 times */
    for (int k = 1; k < n; k++)
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (g[u][v] && dist[u] != INF && dist[u] + g[u][v] < dist[v]) {
                    dist[v] = dist[u] + g[u][v];
                    parent[v] = u;
                }

    /* one more pass finds a negative cycle */
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++)
            if (g[u][v] && dist[u] != INF && dist[u] + g[u][v] < dist[v]) {
                printf("Negative weight cycle found\n");
                return 0;
            }

    for (int i = 0; i < n; i++) {
        if (dist[i] == INF)
            printf("Vertex %d: not reachable\n", i);
        else {
            printf("Vertex %d: cost %d, path ", i, dist[i]);
            printPath(parent, i);
            printf("\n");
        }
    }
    return 0;
}