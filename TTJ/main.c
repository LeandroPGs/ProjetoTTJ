#include <stdio.h>
#include <stdlib.h>
#include "Pilha.h"
#include <stdbool.h>
#include <locale.h>

int main() //testes das funções criadas
{
    setlocale(LC_ALL, "pt_BR.UTF-8");
    pilha *** tabuleiro;

    usuario teste;
    teste.opcode = 0;
    teste.status = 1;
   int turno;
    int njogadores;
    int tamtb = 7;

    //------------------numero de jogadores ncompletos , vai dar erro se for != int----------------------
    do{
    printf("\n-------------- INFORME O NÚMERO DE JOGADORES---------------------\n");
    scanf("%d",&njogadores);
    if(njogadores<2||njogadores>5)
    printf("\n------ERRO--------\n a quantidade de jogadores deve ser maior que 1, menor que 6)");
    }while(njogadores < 2 || njogadores>5);
    turno=njogadores;
//-----------criar tabuleiro---------------------
   tabuleiro = criartabuleiro(tamtb, njogadores);
    exibirtabuleiro(tabuleiro, tamtb);
    //-------------------------------------
    struct usuario jogador1;
    jogador1.status=true;
    jogador1.opcode='V';
    //-------------------------------------

    struct usuario jogador2;
    jogador2.status=true;
    jogador2.opcode='B';

    //-------------------------------------
    struct usuario jogador3;
    jogador3.status=false;
     if(njogadores>=3){
    jogador3.status=true;}
    jogador3.opcode='R';
    //------------------------------
    struct usuario jogador4;
    jogador4.status=false;
    if(njogadores==4){
    jogador4.status=true;}
    jogador4.opcode='A';
    //------------------------------
      struct usuario atual;
    atual.status=false;
    if(njogadores==4){
    atual.status=true;}
    atual.opcode='A';
//----------------------------------------
    int parar=1,cordenada1,cordenada2,jogada,a;
    char cha;
    do{
        if(jogador1.status==true||jogador2.status==true||jogador3.status==true||jogador4.status==true)
        {
        if(turno ==1 && jogador1.status==true){
        printf("\n Vez do jogador  número 1 ");
        atual=jogador1;}
        if(turno ==2 && jogador2.status==true){
        printf("\n Vez do jogador  número 2 ");
        atual=jogador2;}
        if(turno ==3 && jogador3.status==true){
        printf("\n Vez do jogador  número 3 ");
        atual=jogador3;}
        if(turno ==4 && jogador4.status==true){
        printf("\n Vez do jogador  número 4 ");
        atual=jogador4;}
        }
        else
        break;


            do{
        printf("\nDigite uma letra\n");
        scanf(" %c",&cha);
        printf(" e um numero\n");
          scanf("%d",&cordenada1);


    }
     converte_cordenada( &cordenada1,&cha,&cordenada2,tamtb);
    a=cor_do_topo(tabuleiro,  cordenada1,  cordenada2, atual);
    if(a!=13)
        printf("\nEssa peça não é sua\n");
    }while(a!=13); //ate ter uma cordenada correta
do{
    printf("\n");
    exibirtabuleiroepilhaatual(tabuleiro, cordenada1, cordenada2);
    printf("\n");

     printf("informe direção\n");
     scanf("%d",&jogada);

     a=jogada_valida( cordenada1,  cordenada2,jogada,  tamtb, tabuleiro);
     if(a!=13){
        printf("ERRO NA JOGADA\n");
     }
     while(a!=13);

 movimento( cordenada1,cordenada2, jogada,tabuleiro,tamtb);
  exibirtabuleiro(tabuleiro, tamtb);
        printf("\nparar?\n");
scanf("%d",&parar);
if(turno==njogadores)
turno++;
turno=1;
//verificaçoes
if(jogador1.status==true)
varre_matriz( matriz, tam, jogador1);
if(jogador2.status==true)
varre_matriz( matriz, tam, jogador2);
if(jogador3.status==true)
varre_matriz( matriz, tam, jogador3);
if(jogador4.status==true)
varre_matriz( matriz, tam, jogador4);
    }while(parar!=0);
    exibirpilhafinal(tabuleiro, njogadores, tamtb);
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
