/* Program 9a: Breadth-first traversal of a graph (adjacency matrix) */
#include <stdio.h>
#define MAXV 20

int main(void) {
    int n, adj[MAXV][MAXV], seen[MAXV] = {0}, queue[MAXV], qh = 0, qt = 0, start;

    printf("Number of vertices: ");
    scanf("%d", &n);
    printf("Adjacency matrix (%d x %d):\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) scanf("%d", &adj[i][j]);
    printf("Start vertex (0-%d): ", n - 1);
    scanf("%d", &start);

    seen[start] = 1;
    queue[qt++] = start;
    printf("BFS order: ");
    while (qh < qt) {
        int u = queue[qh++];
        printf("%d ", u);
        for (int v = 0; v < n; v++)
            if (adj[u][v] && !seen[v]) { seen[v] = 1; queue[qt++] = v; }
    }
    printf("\n");

    if (qt < n) {
        printf("Not reachable from %d: ", start);
        for (int v = 0; v < n; v++) if (!seen[v]) printf("%d ", v);
        printf("\n");
    }
    return 0;
}
