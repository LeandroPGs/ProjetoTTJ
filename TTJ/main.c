#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"
#include <stdbool.h>
#include "pilha.c"


int main() //testes das funções criadas
{
    pilha *** tabuleiro;

    usuario teste;
    teste.opcode = 0;
    teste.status = 1;

    int njogadores = 4;
    int tamtb = 7;

   tabuleiro = criartabuleiro(tamtb, njogadores);
    exibirtabuleiro(tabuleiro, tamtb);
    struct usuario jogador1;
    jogador1.status=true;
    jogador1.opcode='V';
    int parar=1,cordenada1,cordenada2,jogada,a;
    char cha;
    do{
        printf("\nDigite uma letra e um numero\n");
        scanf("%c %d",&cha,&cordenada1);
     converte_cordenada( &cordenada1,&cha,&cordenada2,tamtb);
     printf("informe direção\n");
     scanf("%d",&jogada);
     a=jogada_valida( cordenada1,  cordenada2,jogada,  tamtb, tabuleiro);
     if(a!=13){
        printf("ERRO");
        continue;
     }

 movimento( cordenada1,cordenada2, jogada,tabuleiro,tamtb);
  exibirtabuleiro(tabuleiro, tamtb);
        printf("\nparar?\n");
scanf("%d",&parar);
    }while(parar!=0);
   /*/ exibirtabuleiroepilhaatual(tabuleiro, 2, 2);
    putchar('\n');
    empilhar(tabuleiro[1][1], tabuleiro[2][2]);
    exibirtabuleiro(tabuleiro, tamtb);
    exibirtabuleiroepilhaatual(tabuleiro, 2, 2);
    putchar('\n');
    empilhar(tabuleiro[0][0], tabuleiro[2][2]);
    putchar('\n');
    exibirtabuleiro(tabuleiro, tamtb);
    putchar('\n');
    exibirtabuleiroepilhaatual(tabuleiro, 2, 2);*//**/
    return 0;
}