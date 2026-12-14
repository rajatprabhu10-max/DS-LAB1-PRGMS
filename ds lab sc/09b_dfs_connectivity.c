/* Program 9b: Check whether an undirected graph is connected using DFS */
#include <stdio.h>
#define MAXV 20

static int n, adj[MAXV][MAXV], seen[MAXV];

static void dfs(int u) {
    seen[u] = 1;
    for (int v = 0; v < n; v++)
        if (adj[u][v] && !seen[v]) dfs(v);
}

int main(void) {
    printf("Number of vertices: ");
    scanf("%d", &n);
    printf("Adjacency matrix (%d x %d):\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) scanf("%d", &adj[i][j]);

    dfs(0);

    int reached = 0;
    for (int i = 0; i < n; i++) reached += seen[i];
    if (reached == n) printf("The graph is connected.\n");
    else printf("The graph is NOT connected (%d of %d vertices reached from 0).\n", reached, n);
    return 0;
}
