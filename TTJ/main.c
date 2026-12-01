#include <stdio.h>
#include <stdlib.h>
#include "Pilha.h"
#include "Regras.h"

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
    exibirtabuleiroepilhaatual(tabuleiro, 2, 2);
    putchar('\n');
    empilhar(tabuleiro[1][1], tabuleiro[2][2]);
    exibirtabuleiro(tabuleiro, tamtb);
    exibirtabuleiroepilhaatual(tabuleiro, 2, 2);
    putchar('\n');
    empilhar(tabuleiro[0][0], tabuleiro[2][2]);
    putchar('\n');
    exibirtabuleiro(tabuleiro, tamtb);
    putchar('\n');
    exibirtabuleiroepilhaatual(tabuleiro, 2, 2);
    return 0;
}
