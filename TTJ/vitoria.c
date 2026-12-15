#include "pilha.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <stdbool.h>
#include <unistd.h>
#include "pilha.c"

varre_matriz(pilha *** matriz, int tam, usuario *p1){
  int i=0;, int j=0; int n;
  for(i=0;i<=tam;i++){
    for(j=0;j<tam;j++){
        for(n=0;n<10;n++){
        a=jogada_valida(i,j,n,tam,matriz)
        if(a==13){//há, pelo menos uma jogada válida;
             if((*matriz[i][j]->cor==p1.opcode))// se é uma casa que ele pode mover
            p1.status=true;
        return 13;

        }
        else{
            p1.status=false; //se não, continuo rodando vendo se tme algo, mas considere como falso
   
    }
        
}}}
if(pi.status==false)
return -10;
}
    
  

//-----




