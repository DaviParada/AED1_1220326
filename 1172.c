/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 04/12/2026
Objetivo    : Percorrer uma lista usando ponteiros
Dificuldade : Manipular ponteiros
Uso de IA   : Utilizei para entender aritmética de ponteiros
-------------------------------------------------------------------------- */
#include <stdio.h>

int main() {
    int x[10];
    int *p;

    for (p = x; p < x + 10; p++) {
        scanf("%d", p);          // p já é o endereço, não precisa de &
        if (*p <= 0) *p = 1;     // nulo ou negativo vira 1
    }

    for (p = x; p < x + 10; p++)
        printf("X[%ld] = %d\n", p - x, *p);   // p - x dá o índice

    return 0;
}
