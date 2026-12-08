/* -------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 08/12/2026
Objetivo    : alocar dinamicamente uma matriz N x N em que cada posição [i][j] vale 2^(i+j) e imprimir com todos os números alinhados à direita.
Dificuldade : calcular a largura T a partir do maior valor da matriz e não deixar espaço depois do último número de cada linha.
Uso de IA   : Utilizei para descobrir a sintaxe do printf com largura variável e da alocação dinâmica da matriz.
------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(){
    int n;

    while(scanf("%d", &n) == 1 && n != 0){
        int **M = (int **) malloc(n * sizeof(int *));
        for(int i = 0; i < n; i++){
            M[i] = (int *) malloc(n * sizeof(int));
        }

        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                M[i][j] = 1 << (i + j);  // 2 elevado a (i + j)
            }
        }

        // o maior número fica no canto de baixo à direita
        int maior = M[n - 1][n - 1];
        int t = 0;
        while(maior > 0){
            t++;
            maior = maior / 10;
        }

        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                if(j > 0) printf(" ");
                printf("%*d", t, M[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        for(int i = 0; i < n; i++){
            free(M[i]);
        }
        free(M);
    }

    return 0;
}
