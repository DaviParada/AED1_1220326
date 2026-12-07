/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 07/12/2026
Objetivo    : a partir do percurso prefixo e do infixo de uma árvore binária, imprimir o percurso pós-fixo.
Dificuldade : perceber que a raiz é a primeira letra do prefixo e que a posição dela no infixo separa a subárvore esquerda da direita, e então aplicar isso recursivamente.
Uso de IA   : Utilizei para reconstruir e salvar árvores a partir dos percursos
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char letra;
    struct No *esq, *dir;
} No;

char pre[30], in[30];
int pos; //próxima letra do prefixo a ser usada como raiz


No* construir(int ini, int fim) {
    if (ini > fim) return NULL;              // subárvore vazia

    No *raiz = malloc(sizeof(No));
    raiz->letra = pre[pos++];                // raiz = próxima letra do prefixo

    int i = ini;                            
    while (in[i] != raiz->letra) i++;

    raiz->esq = construir(ini, i - 1);
    raiz->dir = construir(i + 1, fim); 
    return raiz;
}

// só imprime: esquerda, direita, raiz
void posfixa(No *raiz) {
    if (raiz == NULL) return;
    posfixa(raiz->esq);
    posfixa(raiz->dir);
    printf("%c", raiz->letra);
}

void liberar(No *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    free(raiz);
}

int main() {
    while (scanf("%s %s", pre, in) == 2) {
        pos = 0;
        No *arvore = construir(0, strlen(in) - 1);
        posfixa(arvore);
        printf("\n");
        liberar(arvore);
    }
    return 0;
}
