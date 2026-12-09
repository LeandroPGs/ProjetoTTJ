#include "pilha.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <stdbool.h>
#include <unistd.h>
#include "pilha.c"

varre_matriz(pilha *** matriz, int tam, usuario *p1, usuario *p2, usuario *p3, usuario *p4){
  int i=0;, int j=0;
  for(i=0;i<=tam;i++){
    for(j=0;j<tam;j++){
        for(n=0;n<10;n++){
        a=jogada_valida(i,j,n,tam,matriz)
        if(a==13){//há, pelo menos uma jogada válida;
             if((*matriz[i][j]->cor==p1.opcode))
            p1.status=true;
        if((*matriz[i][j]->cor==p2.opcode))
            p2.status=true;
        if((*matriz[i][j]->cor==p3.opcode))
            p3.status=true;
        if((*matriz[i][j]->cor==p4.opcode))
            p4.status=true;
         continue;

        }
        else{
            if((*matriz[i][j]->cor==p1.opcode))
            p1.status=false;
        if((*matriz[i][j]->cor==p2.opcode))
            p2.status=false;
        if((*matriz[i][j]->cor==p3.opcode))
            p3.status=false;
        if((*matriz[i][j]->cor==p4.opcode))
            p4.status=false;

        }
    }
        
     
    }
  }

//-----
int jogada_valida(int i, int j,int jogada, int tamanho, pilha***matriz)

for(i=1;i<10;i++){

}
if(podejogar1==0){
    *p1.status=false;
}
if(podejogar2==0){
    *p2.status=false;
}
if(podejogar3==0){
    *p3.status=false;
}
if(podejogar4==0){
    *p4.status=false;
}



}