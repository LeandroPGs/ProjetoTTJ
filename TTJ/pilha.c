
#include "Pilha.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <stdbool.h>
#include <unistd.h>

struct elemento
{
    char cor; //Optei representar a cor da peça por meio de um char (A - Azul; B - Branco; L - Laranja; V - Vermelho)
    struct elemento * prox;
};

void Cor(int texto, int fundo) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(console, texto | (fundo << 4));
}

int tamanhopilha (pilha * p)//**Leandro - Retorna o tamanho da pilha
{
    if (p == NULL) return 0;

    int tam = 0;
    pilha aux;
    aux = *p;

    while(aux != NULL){
        tam++;
        aux = aux->prox;
    }
    return tam;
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
   int letra = 64 + tam; //64 é A maiúsculo na tabela ASCII, então somando com tam, obtemos a última letra a ser exibida
    if(tabuleiro == NULL)
    {
        printf("ERRO AO EXIBIR TABULEIRO: PONTEIRO PARA O TABULEIRO VAZIO");
        return;
    }
    printf("   ");
    if(tam == 10) putchar(' ');
    for (int i = 64; i < letra; i++) //exibir tabuleiro
    {
        printf("  %c   ", i + 1);
    }
    putchar('\n');

    for (int i = 0; i < tam; i++)
    {
        printf(" %d ", i + 1);
        if(tam >= 10)
        {
            putchar(' ');
            if(i >= 9)
            {
                putchar('\b');
            }
        }
        for (int j = 0; j < tam; j++)
        {

            if(*(tabuleiro[i][j]) != NULL)
            {
                int tam = tamanhopilha(tabuleiro[i][j]);
                switch((*tabuleiro[i][j])->cor) //a v b l
                {
                    case 'A':
                        putchar('[');
                        Cor(15, 1);
                        if(tam > 1)
                            printf(" %d ", tam);
                        else
                            printf(" %c ", (*tabuleiro[i][j])->cor);
                        break;
                    case 'V':
                        putchar('[');
                        Cor(15, 4);
                        if(tam > 1)
                            printf(" %d ", tam);
                        else
                            printf(" %c ", (*tabuleiro[i][j])->cor);
                        break;
                    case 'B':
                        putchar('[');
                        Cor(0, 15);
                        if(tam > 1)
                            printf(" %d ", tam);
                        else
                            printf(" %c ", (*tabuleiro[i][j])->cor);
                        break;
                    case 'L':
                        putchar('[');
                        Cor(15, 6);
                        if(tam > 1)
                            printf(" %d ", tam);
                        else
                            printf(" %c ", (*tabuleiro[i][j])->cor);
                        break;
                }
                        Cor(7, 0);
                        printf("] ");
            }
            else
            {
                printf("[   ] ");
            }
        }
        putchar('\n');
    }

    return;
}

void imprimirpecacolorida (pilha * p) //**Leandro
{
    if (p == NULL) return;
    switch((*p)->cor)
                {
                    case 'A':
                        putchar('[');
                        Cor(15, 1);
                        printf(" %c ", (*p)->cor);
                        break;
                    case 'V':
                        putchar('[');
                        Cor(15, 4);
                        printf(" %c ", (*p)->cor);
                        break;
                    case 'B':
                        putchar('[');
                        Cor(0, 15);
                        printf(" %c ", (*p)->cor);
                        break;
                    case 'L':
                        putchar('[');
                        Cor(15, 6);
                        printf(" %c ", (*p)->cor);
                        break;
                }
                        Cor(7, 0);
                        printf("]");
            return;
}

void exibirpilhafinal (pilha ***tabuleiro, int njogadores, int tam)
{
    pilha j1 = NULL;
    pilha j2 = NULL;
    pilha j3 = NULL;
    pilha j4 = NULL;

    for (int i = 0; i < tam; i++)
    {
        for (int j = 0; j < tam; j++)
        {
            if((*tabuleiro[i][j]) != NULL)
            {
                switch ((*tabuleiro[i][j])->cor)
                {
                    case 'A':
                        empilhar(tabuleiro[i][j], &j1);
                        break;
                    case 'V':
                        empilhar(tabuleiro[i][j], &j2);
                        break;
                    case 'B':
                        empilhar(tabuleiro[i][j], &j3);
                        break;
                    case 'L':
                        empilhar(tabuleiro[i][j], &j4);
                        break;
                }
            }
        }
    }

        int t1 = tamanhopilha(&j1);
        int t2 = tamanhopilha(&j2);
        int t3 = tamanhopilha(&j3);
        int t4 = tamanhopilha(&j4);
        int count1 = t1;
        int count2 = t2;
        int count3 = t3;
        int count4 = t4;
        bool empate = 0;

        int tammaior, vencedor;

        if(t1 >= t2 && t1 >= t3 && t1 >= t4)
        {
            tammaior = t1;
            vencedor = 1;
            if(tammaior == t2 || tammaior == t3 || tammaior == t4) empate = 1;

        }
        else if (t2 >= t1 && t2 >= t3 && t2 >= t4)
        {
            tammaior = t2;
            vencedor = 2;
            if(tammaior == t1 || tammaior == t3 || tammaior == t4) empate = 1;
        }
        else if (t3 >= t1 && t3 >= t2 && t3 >= t4)
        {
            tammaior = t3;
            vencedor = 3;
            if(tammaior == t1 || tammaior == t2 || tammaior == t4) empate = 1;
        }
        else
        {
            tammaior = t4;
            vencedor = 4;
            if(tammaior == t1 || tammaior == t2 || tammaior == t3) empate = 1;
        }

        int meiotam = (tammaior / 2) + 1;

        while (tammaior > 0)
        {
            if(tammaior == count1)
            {
                imprimirpecacolorida(&j1);
                j1 = j1->prox;
                count1--;
            }
            else printf("     ");

            printf("  ");

            if(tammaior == count2)
            {
                imprimirpecacolorida(&j2);
                j2 = j2->prox;
                count2--;
            }
            else printf("     ");

            printf("  ");

            if(tammaior == count3)
            {
                imprimirpecacolorida(&j3);
                j3 = j3->prox;
                count3--;
            }
            else printf("     ");

            printf("  ");

            if(tammaior == count4)
            {
                imprimirpecacolorida(&j4);
                j4 = j4->prox;
                count4--;
            }
            else printf("     ");

            if(tammaior == meiotam + 2)
            {
                printf("     PLACAR DE PONTOS");
            }
            if(tammaior == meiotam)
            {
                printf("     JOGADOR 1: %d", t1);
            }
            else if(tammaior == meiotam - 1)
            {
                printf("     JOGADOR 2: %d", t2);
            }
            else if(tammaior == meiotam - 2)
            {
                printf("     JOGADOR 3: %d", t3);
            }
            else if(tammaior == meiotam - 3)
            {
                printf("     JOGADOR 4: %d", t4);
            }
            else if(tammaior == meiotam - 5)
            {
                if(empate == 0)
                    printf("     JOGADOR %d VENCEU, PARABÉNS!", vencedor);
                else
                    printf("     EMPATE!");
            }

            printf("  ");
            putchar('\n');
            usleep(95000);
            tammaior--;
        }
        printf("  J      J      J      J\n  1      2      3      4 ");
        return;

}

int empilhar(pilha *P1, pilha *P2) {
    if (P1 == NULL || P2 == NULL || *P1 == NULL) return -1;

    pilha aux = *P1;
    while (aux->prox != NULL) {
        aux = aux->prox;
    }

    aux->prox = *P2;
    *P2 = *P1;

    return 1;
}

int empilhar_no_tabulerio(pilha* cima , pilha *baixo){
    if(cima == NULL || baixo == NULL)
     return -1;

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

    if (tamanho1 < tamanho2){
        printf("Jogada inválida \n");
        return -2;}


        aux=*cima;
    while(aux->prox!=NULL){
        aux=aux->prox;
    }
    aux->prox= *baixo;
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

  if(*letra=='C'|| *letra == 'c')
     *novo=2;

      if(*letra=='D'|| *letra == 'd')
     *novo=3;

       if(*letra=='E'|| *letra == 'e')
     *novo=4;
    //------------------------------------------------------
    if(tamanho<5)// se o tabuleiro tem so 5 casas
    return -5;
    //---------------------------------------------------

      if(*letra=='F'|| *letra == 'f')
    *novo=5;

    //-----------------------------------------------------
     if (tamanho<6)// se o tabulerio tem so 6 casas
      return -6;
    //-------------------------------------------------


       if(*letra=='G'|| *letra == 'g')
     *novo=6;

     //-----------------------------------------------------
     if (tamanho<7)// se o tabulerio tem so 7 casas
      return -7;
    //-------------------------------------------------


       if(*letra=='H'|| *letra == 'h')
     *novo=7;

     return 10;


}

int jogada_valida(int i, int j,int jogada, int tamanho, pilha***matriz){

  if(jogada==5){
        printf("Não pode ficar paraddo\n");
        return -3;
    }

if(i>tamanho|| j>tamanho){
    printf("fora dos limites do tabulerio\n");
    return -8;
}

if(jogada <=0 || jogada >= 9){
printf("Posição inválida\n");
return -8;}

if(j==0) { //coluna =0 encosta pelo menos na esquerda da parede
    if(jogada == 7 || jogada ==4 || jogada==1) {// ja ta na esquerda e quer ir pra mais a esquerda
    printf("Jogada Inválida, não é possível mover para a esuqerda\n");
    return -9;
}

}

if(j==tamanho){// to na ultima coluna
    if(jogada==9||jogada==6||jogada==3){
        printf("Jogada inválida, não é possiel mover para a direita");
        return -10;

    }

}
if(i==0){// to no teto
    if(jogada==7||jogada==8||jogada==9){
        printf("Jogada inválida, não é possiel mover para cima");
        return -11;

    }
}

if(i==tamanho){//to no chão
     if(jogada==1||jogada==2||jogada==3){
        printf("Jogada inválida, não é possiel mover para baixo");
        return -12;

    }
}
//-------------------------------------------
if(jogada==1 && *matriz[i-1][j-1]==NULL){
       printf("Jogada inválida,Casa vazia\n");
        return -19;
}

//-----------------------------------------

if(jogada==2 && *matriz[i+1][j]==NULL){
       printf("Jogada inválida,Casa vazia\n");
        return -14;
}

//-----------------------------------------
if(jogada==3 && *matriz[i+1][j+1]==NULL){
       printf("Jogada inválida,Casa vazia\n");
        return -15;
}

//-----------------------------------------
if(jogada==4 && *matriz[i][j-1]==NULL){
       printf("Jogada inválida,Casa vazia\n");
        return -16;
}

//-----------------------------------------


if(jogada==6){
    if(*matriz[i][j+1]==NULL){
        printf("Jogada inválida,Casa vazia\n");
        return -14;
    }
}
//-----------------------------------------


if(jogada==7){
    if(*matriz[i-1][j-1]==NULL){
        printf("Jogada inválida,Casa vazia\n");
        return -15;
    }
}

//-----------------------------------------


if(jogada==8){
    if(*matriz[i-1][j]==NULL){
        printf("Jogada inválida,Casa vazia\n");
        return -16;
    }
}

//-----------------------------------------


if(jogada==9){
    if(*matriz[i-1][j+1]==NULL){
        printf("Jogada inválida,Casa vazia\n");
        return -17;
    }
}

return 13;
}
int movimento(int linha, int coluna, int destino, pilha ***matriz, int tamanho){
    int r = jogada_valida(linha, coluna, destino, tamanho, matriz);
     if (r != 13)
   return r;

    int origem, dest;
  origem = tamp(&matriz[linha][coluna]);      //

     if (destino == 1){
     dest = tamp(&matriz[linha+1][coluna-1]);       //
    if (origem >= dest)
            return  empilhar_no_tabulerio(matriz[linha][coluna], matriz[linha+1][coluna-1]);
        return -2;
    }
    if (destino == 2)    {
        dest = tamp(&matriz[linha+1][coluna]);
        if (origem >= dest)
               return empilhar_no_tabulerio(matriz[linha][coluna], matriz[linha+1][coluna]);
        return -2;
    }
    if (destino == 3){
        dest = tamp(&matriz[linha+1][coluna+1]);
        if (origem >= dest)
            return empilhar_no_tabulerio(matriz[linha][coluna], matriz[linha+1][coluna+1]);
    return -2;
    }
    if (destino == 4){
        dest = tamp(&matriz[linha][coluna-1]);
         if (origem >= dest)
       return empilhar_no_tabulerio(matriz[linha][coluna], matriz[linha][coluna-1]);
        return -2;
    }
    if (destino == 6){
    dest = tamp(&matriz[linha][coluna+1]);
        if (origem >= dest)
             return empilhar_no_tabulerio(matriz[linha][coluna], matriz[linha][coluna+1]);
        return -2;
    }
    if (destino == 7){
        dest = tamp(&matriz[linha-1][coluna-1]);
        if (origem >= dest)
           return empilhar_no_tabulerio(matriz[linha][coluna], matriz[linha-1][coluna-1]);
        return -2;
    }
    if (destino == 8){
        dest = tamp(&matriz[linha-1][coluna]);
         if (origem >= dest)
             return empilhar_no_tabulerio(matriz[linha][coluna], matriz[linha-1][coluna]);
        return -2;
    }
    if (destino == 9){
        dest = tamp(&matriz[linha-1][coluna+1]);
        if (origem >= dest)
            return empilhar_no_tabulerio(matriz[linha][coluna], matriz[linha-1][coluna+1]);
        return -2;
    }

    return -1;   // não deveria chegar aqui (jogada_valida já barra 5 e fora de 1 a 9)
}

int cor_do_topo(pilha ***matriz, int i, int j, usuario jogador)
{
    if (matriz == NULL || matriz[i][j] == NULL){
        printf("\n casa vazia\n");
        return -21;   // casa vazia
}
    if ((*matriz[i][j])->cor == jogador.opcode)
        return 13;    // peça é do jogador
else{

    return -20;       // peça é de outro jogador
}}

int tamp (pilha * p){
    if(p==NULL){
        printf("\n ERRO FATAL\n");
    return 0;    }
pilha aux;
aux =p;
int tam=0;
while(aux!=NULL){
    aux=aux->prox;
    tam++;
}
return tam;

}




int varre_matriz(pilha *** matriz, int tam, usuario *p1){
  int i=0; int j=0; int n; int a;
  for(i=0;i<tam;i++){
    for(j=0;j<tam;j++){
         if(*matriz[i][j] == NULL)
                 continue;
            if((*matriz[i][j])->cor != p1->opcode)
            continue;
        a=jogada_valida(i,j,n,tam,matriz);
        for(n=0;n<10;n++){

        if(a==13){//há, pelo menos uma jogada válida;
             if((*matriz)[i][j]->cor==p1->opcode)// se é uma casa que ele pode mover
            p1->status=true;
        return 13;

        }
        else{
            p1->status=false; //se não, continuo rodando vendo se tme algo, mas considere como falso

    }

}}}
if(p1->status==false)
return -10;
}

