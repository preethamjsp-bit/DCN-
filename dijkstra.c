#include <stdio.h>

#define MAX 20
#define INF 999999

void printPath(int parent[], int v) {
    if (parent[v] != -1) {
        printPath(parent, parent[v]);
        printf(" -> ");
    }
    printf("%d", v);
}

int main() {
    int n, src;
    int g[MAX][MAX], parent[MAX], visited[MAX] = {0};
    int u, v;
    int dist[MAX];

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of vertices\n");
        return 0;
    }

    printf("Enter cost matrix (0 if no edge):\n");

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &g[i][j]);

    printf("Enter source vertex (0 to %d): ", n - 1);
    scanf("%d", &src);

    if (src < 0 || src >= n) {
        printf("Invalid source vertex\n");
        return 0;
    }

    // Dijkstra does not support negative edge weights
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] < 0) {
                printf("Negative edge weights are not allowed\n");
                return 0;
            }

    // Initialization
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[src] = 0;

    // Dijkstra's algorithm
    for (int k = 0; k < n; k++) {

        u = -1;

        // Find minimum distance unvisited vertex
        for (int i = 0; i < n; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        // Stop if remaining vertices are unreachable
        if (u == -1 || dist[u] == INF)
            break;

        visited[u] = 1;

        // Update adjacent vertices
        for (v = 0; v < n; v++) {
            if (g[u][v] != 0 && !visited[v] &&
                dist[u] + g[u][v] < dist[v]) {

                dist[v] = dist[u] + g[u][v];
                parent[v] = u;
            }
        }
    }

    // Display shortest paths
    printf("\nShortest paths from source %d:\n", src);

    for (int i = 0; i < n; i++) {

        if (dist[i] == INF)
            printf("Vertex %d: Not reachable\n", i);

        else {
            printf("Vertex %d: Cost = %d, Path = ", i, dist[i]);
            printPath(parent, i);
            printf("\n");
        }
    }

    return 0;
} 