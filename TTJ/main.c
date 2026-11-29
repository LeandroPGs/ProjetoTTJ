#include <stdio.h>
#include <stdlib.h>
#include "Pilha.h"
#include "Regras.h"

int main() //testes das funções criadas
{
    pilha ** tabuleiro;

    int njogadores = 2;
    int tamtb = 5;

    tabuleiro = criartabuleiro(tamtb, njogadores);
    exibirtabuleiro(tabuleiro, tamtb);
    return 0;
}
