/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 07/12/2026
Objetivo    : Implementar uma árvore binária de busca com inserção, busca, remoção e os três percursos.
Dificuldade : Fazer a função remover nó
Uso de IA   : Utilizei para entender e fazer a função remover nó e arrumar os espaços do printf
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No{
    int valor;
    struct No *esq;
    struct No *dir;
} No;

typedef No *arvore;

int primeiro = 1;

void imprime(int v){
    if(!primeiro) printf(" ");
    printf("%d", v);
    primeiro = 0;
}

void inserir(No **raiz, int valor){
    if(*raiz == NULL){
        arvore novo = malloc(sizeof(No));
        novo->valor = valor;
        novo->esq = NULL;
        novo->dir = NULL;
        *raiz = novo;
        return;
    }

    if(valor < (*raiz)->valor){
        inserir(&((*raiz)->esq), valor);
    } else {
        inserir(&((*raiz)->dir), valor);
    }
}

void infixa(No *raiz){
    if(raiz != NULL){
        infixa(raiz->esq);
        imprime(raiz->valor);
        infixa(raiz->dir);
    }
}

void prefixa(No *raiz){
    if(raiz != NULL){
        imprime(raiz->valor);
        prefixa(raiz->esq);
        prefixa(raiz->dir);
    }
}

void posfixa(No *raiz){
    if(raiz != NULL){
        posfixa(raiz->esq);
        posfixa(raiz->dir);
        imprime(raiz->valor);
    }
}

int buscar(No *raiz, int valor){
    if(raiz == NULL) return 0;
    if(valor == raiz->valor) return 1;

    if(valor < raiz->valor){
        return buscar(raiz->esq, valor);
    } else {
        return buscar(raiz->dir, valor);
    }
}

int maior(No *raiz){
    while(raiz->dir != NULL){
        raiz = raiz->dir;
    }
    return raiz->valor;
}

void remover(No **raiz, int valor){
    if(*raiz == NULL) return; // não existe, não faz nada

    if(valor < (*raiz)->valor){
        remover(&((*raiz)->esq), valor);
    } else if(valor > (*raiz)->valor){
        remover(&((*raiz)->dir), valor);
    } else {
        // achou o nó
        if((*raiz)->esq != NULL && (*raiz)->dir != NULL){
            // dois filhos: o antecessor ocupa o lugar
            int ant = maior((*raiz)->esq);
            (*raiz)->valor = ant;
            remover(&((*raiz)->esq), ant);
        } else {
            // zero ou um filho
            No *aux = *raiz;
            if((*raiz)->esq != NULL){
                *raiz = (*raiz)->esq;
            } else {
                *raiz = (*raiz)->dir; // vira NULL se for folha
            }
            free(aux);
        }
    }
}

int main(){
    No *raiz = NULL;
    char cmd[10];
    int n;

    while(scanf("%s", cmd) != EOF){
        if(strcmp(cmd, "I") == 0){
            scanf("%d", &n);
            inserir(&raiz, n);
        } else if(strcmp(cmd, "R") == 0){
            scanf("%d", &n);
            remover(&raiz, n);
        } else if(strcmp(cmd, "P") == 0){
            scanf("%d", &n);
            if(buscar(raiz, n)) printf("%d existe\n", n);
            else printf("%d nao existe\n", n);
        } else if(strcmp(cmd, "INFIXA") == 0){
            primeiro = 1;
            infixa(raiz);
            printf("\n");
        } else if(strcmp(cmd, "PREFIXA") == 0){
            primeiro = 1;
            prefixa(raiz);
            printf("\n");
        } else if(strcmp(cmd, "POSFIXA") == 0){
            primeiro = 1;
            posfixa(raiz);
            printf("\n");
        }
    }
    return 0;
}
