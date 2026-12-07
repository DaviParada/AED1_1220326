/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1062
Data        : 07/12/2026
Objetivo    : Colocar os vagões em uma ordem diferente usando pilha
Dificuldade : Lógica dos vagões desejados e os que existem
Uso de IA   : Utilizei para entender como fazer a lógica dos vagões
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdbool.h>

#define MAX_VAGOES 1000

typedef struct{
    int itens[MAX_VAGOES];
    int tamanho;
} Pilha;

void inicializar(Pilha *p){
    p->tamanho = 0;
}

bool vazia(Pilha *p){
   return p->tamanho == 0;
}

void empilhar(Pilha *p, int valor){
    p->itens[p->tamanho] = valor;
    p->tamanho++;
}

void desempilhar(Pilha *p){
    p->tamanho--;
}

int topo(Pilha *p){
    return p->itens[p->tamanho - 1];
}

/* retorna true se da pra tirar os vagoes na ordem certa */
bool ordemPossivel(int ordemDesejada[], int n){
    Pilha estacao;
    inicializar(&estacao);

    int proximoDeA = 1;  /* proximo vagao que vai chegar pela direção A*/

    for(int i = 0; i < n; i++){
        int vagaoQueremos = ordemDesejada[i];

        /* Traz vagões de A para a estação até o que queremos ficar no topo */
        while(proximoDeA <= vagaoQueremos && (vazia(&estacao) || topo(&estacao) != vagaoQueremos)){
            empilhar(&estacao, proximoDeA);
            proximoDeA++;
        }

        /* Se o vagão que queremos está no topo da estação, desempilha ele.Senão está preso em baixo do outro*/
        if(!vazia(&estacao) && topo(&estacao) == vagaoQueremos){
            desempilhar(&estacao);
        }else{
            return false;
        }
    }
}

int main(){
    int n;
    int ordemDesejada[MAX_VAGOES];

    /* Cada bloco começa com N, N = 0 encerra a entrada */
    while(scanf("%d", &n) && n != 0){
        
        while(scanf("%d", &ordemDesejada[0]) == 1 && ordemDesejada[0] != 0){
            for(int i = 1; i < n; i++){
                scanf("%d", &ordemDesejada[i]);               
            }

            if(ordemPossivel(ordemDesejada, n)){
                printf("Yes\n");
            }else{
                printf("No\n");
            }
        }

        printf("\n");

    }

    return 0;
}
