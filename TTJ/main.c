#include <stdio.h>
#include <stdlib.h>
#include "Pilha.h"
#include "Regras.h"

int main() //testes das funções criadas
{
    pilha *** tabuleiro;

    int njogadores = 3;
    int tamtb = 6;

    tabuleiro = criartabuleiro(tamtb, njogadores);
    exibirtabuleiro(tabuleiro, tamtb);
    return 0;
}
