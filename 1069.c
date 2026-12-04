/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Davi de Oliveira Parada
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 04/12/2026
Objetivo    : Encontrar o numero de "diamantes" formados
Dificuldade : Aplicação da pilha
Uso de IA   : Relembrar a estrutura da pilha
-------------------------------------------------------------------------- */
#include <stdio.h>

int main(){
    int n;
    scanf("%d", &n);

    while(n--){
        char linha[10001];
        scanf("%s", linha);

        int abertos = 0, diamantes = 0;
        for(int i = 0; linha[i] != '\0'; i++){
            if(linha[i] == '<'){
                abertos++;
            } else if(linha[i] == '>' && abertos > 0){
                abertos--;
                diamantes++;
            }
        }
        printf("%d\n", diamantes);
    }
    return 0;

}
