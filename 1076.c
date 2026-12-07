/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 07/12/2026
Objetivo    : contar, com DFS, quantos nós estão ligados ao nó N numa árvore e devolver 2 × (nós − 1), porque cada aresta é percorrida na ida e na volta.
Dificuldade : começar a DFS em N, e não em 0, e colocar os parênteses na fórmula 2 × (alcançados − 1).
Uso de IA   : Utilizei para descobrir a fórmula e sintaxe
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

void dfs(int **G, int n, int v, int *visitado){
    visitado[v] = 1;
    for(int i = 0; i < n; i++){
        if(G[v][i] && !visitado[i]){
            dfs(G, n, i, visitado);
        }
    }
}

int main(){
    int T;
    scanf("%d", &T);

    while(T--){
        int N, V, A;
        scanf("%d", &N);
        scanf("%d %d", &V, &A);

        // Matriz de adjacência V x V zerada 
        int **G = malloc(V * sizeof(int*));
        for(int i = 0; i < V; i++){
            G[i] = calloc(V, sizeof(int));
        }

        for(int i = 0; i < A; i++){
            int u, v;
            scanf("%d %d", &u, &v);
            G[u][v] = 1;
            G[v][u] = 1;           
        }

        int *visitado = calloc(V, sizeof(int));
        dfs(G, V, N, visitado);

        int alcancados = 0;
        for(int i = 0; i < V; i++){
            if(visitado[i]) alcancados++;
        }

        printf("%d\n", 2 * (alcancados - 1));

        for(int i = 0; i < V; i++) free(G[i]);
        free(G);
        free(visitado);
    }
}
