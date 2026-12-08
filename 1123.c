/* -------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 08/12/2026
Objetivo    : montar o grafo das estradas e usar Dijkstra a partir da cidade K para achar o menor custo de pedágio até a cidade C-1
Dificuldade : montar as arestas certas, porque entrar na rota é permitido, mas sair dela não, e dentro da rota só vale seguir para a próxima cidade.
Uso de IA   : Utilizei para entender a lógica do Dijkstra e a sintaxe da alocação dinâmica da matriz.
------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000

int main(){
    int n, m, c, k;

    while(scanf("%d %d %d %d", &n, &m, &c, &k) == 4){
        if(n == 0 && m == 0 && c == 0 && k == 0) break;

        int **G = (int **) malloc(n * sizeof(int *));
        for(int i = 0; i < n; i++){
            G[i] = (int *) malloc(n * sizeof(int));
            for(int j = 0; j < n; j++){
                G[i][j] = INF;
            }
        }

        for(int i = 0; i < m; i++){
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            // u e v fora da rota: pode ir e voltar
            if(u >= c && v >= c){
                G[u][v] = p;
                G[v][u] = p;
            }
            // só um está na rota: só pode entrar nela
            else if(u >= c && v < c){
                G[u][v] = p;
            }
            else if(v >= c && u < c){
                G[v][u] = p;
            }
            // os dois na rota: só vale seguir para a próxima cidade
            else if(v == u + 1){
                G[u][v] = p;
            }
            else if(u == v + 1){
                G[v][u] = p;
            }
        }

        int *dist = (int *) malloc(n * sizeof(int));
        int *visitado = (int *) malloc(n * sizeof(int));
        for(int i = 0; i < n; i++){
            dist[i] = INF;
            visitado[i] = 0;
        }
        dist[k] = 0;

        for(int passo = 0; passo < n; passo++){
            int u = -1;
            for(int i = 0; i < n; i++){
                if(!visitado[i] && (u == -1 || dist[i] < dist[u])){
                    u = i;
                }
            }
            if(dist[u] == INF) break;
            visitado[u] = 1;

            for(int v = 0; v < n; v++){
                if(G[u][v] != INF && dist[u] + G[u][v] < dist[v]){
                    dist[v] = dist[u] + G[u][v];
                }
            }
        }

        printf("%d\n", dist[c - 1]);

        for(int i = 0; i < n; i++){
            free(G[i]);
        }
        free(G);
        free(dist);
        free(visitado);
    }

    return 0;
}
