#ifndef _ARVORE_B_H_INCLUDED
#define _ARVORE_B_H_INCLUDED
#define ORDEM 7
#define MIN_CHAVES ((ORDEM-1)/2)

typedef struct noB* arvoreB;
typedef enum{false = 0, true = 1}boolean;

arvoreB criar_arvore();

boolean vazia(arvoreB);

arvoreB split(arvoreB, int*);

boolean busca_pos(arvoreB, int, int*);

boolean eh_folha(arvoreB);

boolean overflow(arvoreB);

void adicionar_direita(arvoreB, int, int, arvoreB);

arvoreB inserir(arvoreB, int);

void inserir_aux(arvoreB, int);

boolean underflow(arvoreB);

arvoreB remover(arvoreB, int);

arvoreB tratar_underflow(arvoreB, int);

int maximo(arvoreB);

int minimo(arvoreB);

int conta_nos_minimo_chaves(arvoreB);

void imprimir_niveis(arvoreB);

#endif // _ARVORE_B_H_INCLUDED
