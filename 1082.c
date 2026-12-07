/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 07/12/2026
Objetivo    : Descobrir quais vértices estão ligados entre si e separá-los em grupos
Dificuldade : Praticamente o código inteiro.A lógica do DFS é a parte mais tranquila
Uso de IA   : Utilizei como tutor para ir densenvolvendo a maior parte do código
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

// visitado  -> visitado[x] = 1 se a busca já passou por x
void dfs(int **G, int n, int v, int *visitado){
    visitado[v] = 1;
    for(int i = 0; i < n; i++){
        if(G[v][i] && !visitado[i]){
            dfs(G, n, i, visitado);
        }
    }
}


int main()
{
    int quantidadeCasos;
    scanf("%d", &quantidadeCasos);

    for (int caso = 1; caso <= quantidadeCasos; caso++) {

        int n;                  // quantidade de vértices
        int quantidadeArestas;
        scanf("%d %d", &n, &quantidadeArestas);

        // Cria a matriz G com n linhas e n colunas, toda zerada.
        int **G = malloc(n * sizeof(int *));
        for (int i = 0; i < n; i++) {
            G[i] = calloc(n, sizeof(int));
        }

        // Vetores de controle
        int *visitado = calloc(n, sizeof(int));  // preenchido pela dfs
        int *impresso = calloc(n, sizeof(int));  // marca quem já foi impresso

        // Lê as arestas.
        for (int i = 0; i < quantidadeArestas; i++) {
            char letra1, letra2;
            scanf(" %c %c", &letra1, &letra2);   // o espaço antes de %c pula quebras de linha

            int vertice1 = letra1 - 'a';   // transforma a letra em número
            int vertice2 = letra2 - 'a';

            // A aresta vale nos dois sentidos.
            G[vertice1][vertice2] = 1;
            G[vertice2][vertice1] = 1;
        }

        printf("Case #%d:\n", caso);

        int quantidadeComponentes = 0;

        // Passa pelos vértices em ordem alfabética.
        // Se um vértice ainda não foi visitado, ele começa um grupo novo.
        for (int v = 0; v < n; v++) {
            if (!visitado[v]) {

                dfs(G, n, v, visitado);

                // A dfs marcou como visitado todo mundo do grupo de v.
                // Os vértices do grupo são os que estão visitados
                // mas ainda não foram impressos.
                // Como o for vai de 0 até n-1, eles já saem em ordem alfabética.
                for (int i = 0; i < n; i++) {
                    if (visitado[i] && !impresso[i]) {
                        printf("%c,", i + 'a');   // transforma o número de volta em letra
                        impresso[i] = 1;
                    }
                }
                printf("\n");

                quantidadeComponentes++;
            }
        }

        printf("%d connected components\n", quantidadeComponentes);
        printf("\n"); 

        
        for (int i = 0; i < n; i++) {
            free(G[i]);
        }
        free(G);
        free(visitado);
        free(impresso);
    }

    return 0;
}
