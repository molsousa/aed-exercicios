#ifndef _ARVORE_23_H_INCLUDED
#define _ARVORE_23_H_INCLUDED

typedef struct no23* arvore23;
typedef enum{false = 0, true = 1}boolean;

arvore23 criar_arvore();

int vazia(arvore23 r);

arvore23 busca(arvore23 r, int chave);

arvore23 inserir_aux(arvore23 r, int chave, int* chave_promovida);

arvore23 split(arvore23 p, int chave, arvore23 subarvore, int* chave_promovida);

void adiciona_chave(arvore23 r, int chave, arvore23 p);

int eh_folha(arvore23 p);

arvore23 cria_no(int chave_esq, int chave_dir, arvore23 esq, arvore23 meio, arvore23 dir, int num_chaves);

arvore23 inserir(arvore23 r, int chave);

arvore23 encontrar_menor(arvore23 r);

arvore23 tratar_underflow(arvore23 pai, int pos_filho);

arvore23 redistribuir(arvore23 pai, int pos_filho);

arvore23 merge(arvore23 pai, int pos_filho);

arvore23 remover_aux(arvore23 r, int chave);

arvore23 remover(arvore23 r, int chave);

int minimo(arvore23 r);

int maximo(arvore23 r);

int conta_nos(arvore23 r);

void in_ordem(arvore23 r);

void imprimir_niveis(arvore23 r);

#endif // _ARVORE_23_H_INCLUDED
