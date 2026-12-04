/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 04/12/2026
Objetivo    : Implementar uma árvore binária de busca que obedece a comandos de inserir e imprimir os percursos
Dificuldade : Diferença de uma árvore com fila e pilha
Uso de IA   : Utilizei para pensar na lógica de árvore e a diferença entre uma árvore com fila e pilha
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No* esq;
    struct No* dir;
} No;

typedef No *arvore;

void inserir(arvore *raiz, int valor){
    if (*raiz == NULL){
        No *novo = (No*) malloc(sizeof(No));
        novo->valor = valor;
        novo->esq = NULL;
        novo->dir = NULL;
        *raiz = novo;
        return;
    }
    if(valor < (*raiz)->valor){
        inserir(&(*raiz)->esq, valor);
    }
    else{
        inserir(&(*raiz)->dir, valor);
    }

}

void percorrerPorNivel(arvore raiz){
    No *fila[500];          // fila de ponteiros para nós
    int inicio = 0, fim = 0;
    int primeiro = 1;       // controla o espaço entre os números

    if (raiz == NULL) return;

    fila[fim] = raiz;       // entra a raiz
    fim++;

    while (inicio < fim){   // enquanto a fila não está vazia
        No *atual = fila[inicio];   // tira o da frente
        inicio++;

        if (!primeiro) printf(" "); // espaço só antes dos demais
        printf("%d", atual->valor); // imprime
        primeiro = 0;

        if (atual->esq != NULL){    // enfileira esquerdo
            fila[fim] = atual->esq;
            fim++;
        }
        if (atual->dir != NULL){    // enfileira direito
            fila[fim] = atual->dir;
            fim++;
        }
    }
    printf("\n");           // fecha a linha da listagem
}

int main(){
    int C;
    scanf("%d", &C);

    for (int i = 1; i <= C; i++){
        int N;
        scanf("%d", &N);

        arvore raiz = NULL;          // árvore nova a cada caso
        for (int j = 0; j < N; j++){
            int x;
            scanf("%d", &x);
            inserir(&raiz, x);
        }

        printf("Case %d:\n", i);
        percorrerPorNivel(raiz);
        printf("\n");                // linha em branco após cada caso
    }
    return 0;
}
