#include <stdio.h>
#include <stdbool.h>
#include <stdbool.h>
typedef struct elemento * pilha;

struct usuario{
    char opcode;
    bool status;
};
typedef struct usuario usuario;

pilha *** criartabuleiro(int tam, int njogadores); //cria um tabuleiro tam x tam e com as peças randomizadas a depender da quantidade de jogadores (njogadores)
void exibirtabuleiro(pilha ***tabuleiro, int tam); //função temporária para testar o tabuleiro
int empilhar(pilha * P1, pilha * P2); //função que empilha P1 em cima de P2, ao final P1 fica vazia
int empilhar_no_tabulerio(pilha* cima , pilha *baixo);//r
int converte_cordenada(int* num, char* letra,int *novo, int tamanho);//r
int jogada_valida(int i, int j,int jogada, int tamanho, pilha***matriz);//r
void exibirtabuleiroepilhaatual(pilha ***tabuleiro, int posx, int posy);
int movimento(int linha , int coluna , int destino ,pilha ***matriz, int tamanho);
int cor_do_topo(pilha ***matriz, int i, int j, usuario jogador);
void exibirpilhafinal (pilha ***tabuleiro, int njogadores, int tam);
int tamp (pilha *p);//r
int tamanhopilha (pilha * p);//**Leandr
int varre_matriz(pilha *** matriz, int tam, usuario *p1);//rr
