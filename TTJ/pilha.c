#include "Pilha.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <stdbool.h>

struct elemento
{
    char cor; //Optei representar a cor da peça por meio de um char (A - Azul; B - Branco; L - Laranja; V - Vermelho)
    struct elemento * prox;
};

void Cor(int texto, int fundo) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(console, texto | (fundo << 4));
}

pilha *** criartabuleiro(int tam, int njogadores)
{
    if(tam < 5 || tam > 10 || njogadores < 2 || njogadores > 4) //verifica se o tamanho do tabuleiro está dentro do limite permitido
    {
        return NULL;
    }

    pilha *** novatb = (pilha***)malloc(tam * sizeof(pilha**)); //aloco um vetor de pilhas de tamanho tam

    for (int i = 0; i < tam; i++) //cada ponteiro do vetor aponta para outro vetor de tamanho tam, formando assim uma matriz
    {
        novatb[i] = (pilha**)malloc(tam * sizeof(pilha*));
    }

    bool meiovazio = false;
    if((tam*tam) % njogadores != 0) //verifica se o meio do tabuleiro será vazio através da verificação do resto entre o número de peças e o nº de jogadores (se != 0 o meio é vazio para equilibrar)
    {
        meiovazio = true;
    }

    int j1 = 0, j2 = 0, j3 = 0, j4 = 0; //variáveis que salvam o número de peças de cada cor/jogador já salvas no tabuleiro até o momento
    int limp = (tam*tam) / njogadores; //determina o nº máximo de peças de cada jogador/cor no tabuleiro
    int p; //peça randomizada que será colocada na posição
    srand(time(NULL)); //função que randomiza números

    for (int i = 0; i < tam; i++)
    {

        for (int j = 0; j < tam; j++)
        {
            novatb[i][j] = (pilha*)malloc(sizeof(pilha)); //aloca pilha da posição do tabuleiro
            if(meiovazio && i == tam/2 && j == tam/2) //verifica se a posição atual é o meio, se verdadeiro e meiovazio também verdadeiro, posição será vazia.
            {
                *(novatb[i][j]) = NULL;
                continue;
            }
            gerarnovapeca: //label utilizada para a instrução goto: regera a cor da peça da posição atual caso a cor anterior ultrapasse sua quantidade máxima (limp)
            p = rand() % njogadores; //rand() gera valores inteiros aleatórios, então para estar dentro do limite de valores (0 até 3 quando 4 jogadores, por exemplo) é feito o resto com nº de jogadores do tabuleiro.

            if(p == 0)
            {
                if(j1 >= limp) goto gerarnovapeca; //se peça atual já chegou ao limite permitido, retorne para gerarnovapeca(label) e gere outra cor/jogador aleatório
                j1++;
                (*novatb[i][j]) = (struct elemento*)malloc(sizeof(struct elemento));
                (*novatb[i][j])->cor = 'A';
                (*novatb[i][j])->prox = NULL;
            }
            else if(p == 1)
            {
                if(j2 >= limp) goto gerarnovapeca;
                j2++;
                (*novatb[i][j]) = (struct elemento*)malloc(sizeof(struct elemento));
                (*novatb[i][j])->cor = 'V';
                (*novatb[i][j])->prox = NULL;
            }
            else if(p == 2)
            {
                if(j3 >= limp) goto gerarnovapeca;
                j3++;
                (*novatb[i][j]) = (struct elemento*)malloc(sizeof(struct elemento));
                (*novatb[i][j])->cor = 'B';
                (*novatb[i][j])->prox = NULL;
            }
            else if(p == 3)
            {
                if(j4 >= limp) goto gerarnovapeca;
                j4++;
                (*novatb[i][j]) = (struct elemento*)malloc(sizeof(struct elemento));
                (*novatb[i][j])->cor = 'L';
                (*novatb[i][j])->prox = NULL;
            }
        }
    }

    return novatb;
}

void exibirtabuleiro(pilha ***tabuleiro, int tam) //essa função é temporária e com certeza não ficará assim por muito tempo
{
    if(tabuleiro == NULL)
    {
        printf("ERRO AO EXIBIR TABULEIRO: PONTEIRO PARA O TABULEIRO VAZIO");
        return;
    }



    printf("%s", stringcab);

    for (int i = 0; i < tam; i++)
    {
        for (int j = 0; j < tam; j++)
        {

            if(*(tabuleiro[i][j]) != NULL)
            {
                printf("[%c] ", (*tabuleiro[i][j])->cor);
            }
            else
            {
                printf("[ ] ");
            }
        }
        putchar('\n');
    }

    return;
}

int empilhar(pilha * P1, pilha * P2){

    if(P1 == NULL || P2 == NULL) return -1;

    pilha * aux;
    pilha P1INVERTIDA = NULL;
    aux = &P1INVERTIDA;

    while ((*P1) != NULL)
    {
        *aux = (*P1);
        (*aux)->prox = NULL;
        aux = &(*aux)->prox;
        (*P1) = (*P1)->prox;
    }

    pilha prox;

    while (P1INVERTIDA != NULL)
    {
        prox = P1INVERTIDA->prox;
        P1INVERTIDA->prox = (*P2);
        (*P2) = P1INVERTIDA;
        P1INVERTIDA = prox;
    }

    return 1;

}

int empilhar_no_tabulerio(pilha* cima , pilha *baixo, usuario jogador){
    if(cima == NULL || baixo == NULL) 
     return 1;

    int tamanho1=0;
    pilha aux;
    aux=*cima;
    while(aux!=NULL){
        tamanho1++;
        aux=aux->prox;
    }
    
    int tamanho2=0;

    aux=*baixo;
     while(aux!=NULL){
        tamanho2++;
        aux=aux->prox;
    }
   
    if (tamanho1 < tamanho2)
        printf("Jogada inválida \n");
        return -2;
     
    if(jogador.opcode != (*cima)->cor)//tentar mecher em uma peça que não é sua
        printf("Jogada inválida \n");
        return -3;

        aux=*cima;
    while(aux->prox!=NULL){
        aux=aux->prox;
    }
    aux->prox= baixo;
    *baixo=*cima;
    *cima=NULL;
    return 2;

}

int converte_cordenada(int *num, char *letra, int *novo, int tamanho){
   if(tamanho>10){
    printf("Tamanho inválido");
    return -3;
   }

  ( *num)--;

   if (*num < 0 || *num >= tamanho) {
        printf("Jogada Invalida\n");
          return -4; 

   }
  if (*letra == 'A' || *letra == 'a') 
      *novo = 0;
  
  if (*letra=='B' || *letra== 'b' )
      *novo=1;

  if(*letra=='C'|| *letra = 'c')
     *novo=2;

      if(*letra=='D'|| *letra = 'd')
     *novo=3;

       if(*letra=='E'|| *letra = 'e')
     *novo=4;
    //------------------------------------------------------
    if(tamanho<5)// se o tabuleiro tem so 5 casas
    return -5;
    //---------------------------------------------------
     
      if(*letra=='F'|| *letra = 'f')
    *novo=5;

    //-----------------------------------------------------
     if (tamanho<6)// se o tabulerio tem so 6 casas
      return -6;
    //-------------------------------------------------


       if(*letra=='G'|| *letra = 'g')
     *novo=6;

     //-----------------------------------------------------
     if (*tamanho<7)// se o tabulerio tem so 7 casas
      return -7;
    //-------------------------------------------------


       if(*letra=='H'|| *letra = 'h')
     *novo=7;

     return 10;


}