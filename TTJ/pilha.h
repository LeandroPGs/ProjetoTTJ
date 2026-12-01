typedef struct elemento * pilha;

struct usuario{
    char opcode;
    bool status;
};

pilha *** criartabuleiro(int tam, int njogadores); //cria um tabuleiro tam x tam e com as peças randomizadas a depender da quantidade de jogadores (njogadores)
void exibirtabuleiro(pilha ***tabuleiro, int tam); //função temporária para testar o tabuleiro
int empilhar(pilha * P1, pilha * P2); //função que empilha P1 em cima de P2, ao final P1 fica vazia
int empilhar_no_tabulerio(pilha* cima , pilha *baixo, usuario jogador);
int converte_cordenada(int num, char letra, pilha** matriz);
>>>>>>> df19bde1ac1bfa0be9d84de75adca8d516c087e8