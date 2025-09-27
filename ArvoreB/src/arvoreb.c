#include <stdio.h>
#include <stdlib.h>
#include "../include/arvoreb.h"

struct noB{
    int chave[ORDEM];
    struct noB* filho[ORDEM+1];
    int num_chaves;
};

arvoreB criar_arvore()
{
    return NULL;
}

boolean vazia(arvoreB r)
{
    if(r == NULL)
        return true;

    return false;
}

arvoreB split(arvoreB no, int* m)
{
    arvoreB y = malloc(sizeof(struct noB));
    int q = no->num_chaves/2;
    y->num_chaves = no->num_chaves - q - 1;
    no->num_chaves = q;
    *m = no->chave[q];

    int i = 0;
    y->filho[0] = no->filho[q+1];

    while(i < y->num_chaves){
        y->chave[i] = no->chave[q+i+1];
        y->filho[i+1] = no->filho[q+i+2];
        i++;
    }
    return y;
}

boolean busca_pos(arvoreB r, int info, int* pos)
{
    for(*pos = 0; *pos < r->num_chaves; ++*pos)
        if(info == r->chave[(*pos)])
            return true;
        else if(info < r->chave[(*pos)])
            break;

    return false;
}

boolean eh_folha(arvoreB r)
{
    if(r->filho[0] == NULL)
        return true;

    return false;
}

boolean overflow(arvoreB r)
{
    if(r->num_chaves == ORDEM)
        return true;

    return false;
}

void adicionar_direita(arvoreB r, int pos, int k, arvoreB p)
{
    register int i;

    for(i = r->num_chaves; i > pos; i--){
        r->chave[i] = r->chave[i-1];
        r->filho[i+1] = r->filho[i];
    }

    r->chave[pos] = k;
    r->filho[pos+1] = p;
    r->num_chaves++;
}

arvoreB inserir(arvoreB r, int info)
{
    if(vazia(r)){
        int i;
        r = malloc(sizeof(struct noB));
        r->chave[0] = info;
        for(i = 0; i < ORDEM; i++)
            r->filho[i] = NULL;
        r->num_chaves = 1;
    }

    else{
        inserir_aux(r, info);
        if(overflow(r)){
            int m;
            int i;
            arvoreB x = split(r, &m);
            arvoreB nova_raiz = malloc(sizeof(struct noB));

            nova_raiz->chave[0] = m;
            nova_raiz->filho[0] = r;
            nova_raiz->filho[1] = x;

            for(i = (((int) ORDEM/2)+1); i < ORDEM; i++)
                r->filho[i] = NULL;

            nova_raiz->num_chaves = 1;
            return nova_raiz;
        }
    }
    return r;
}

void inserir_aux(arvoreB r, int info)
{
    int pos;

    if(!busca_pos(r, info, &pos)){
        if(eh_folha(r))
            adicionar_direita(r, pos, info, NULL);
        else{
            inserir_aux(r->filho[pos], info);
            if(overflow(r->filho[pos])){
                int m;
                arvoreB aux = split(r->filho[pos], &m);
                adicionar_direita(r, pos, m, aux);
            }
        }
    }
}

void imprimir_niveis(arvoreB r)
{
    if(vazia(r))
        return;

    arvoreB aux[10000];
    int inicio, fim, cont, i, j;

    inicio = fim = 0;
    aux[fim++] = r;

    while(inicio < fim){
        cont = fim - inicio;

        for(i = 0; i < cont; i++){
            arvoreB atual = aux[inicio++];
            printf("[");

            for(j = 0; j < atual->num_chaves; j++){
                printf("%d", atual->chave[j]);
                if(j < atual->num_chaves-1)
                    printf(",");
            }
            printf("] ");

            for(j = 0; j <= atual->num_chaves; j++)
                if(atual->filho[j] != NULL)
                    aux[fim++] = atual->filho[j];
        }
        printf("\n");
    }
}

