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

boolean underflow(arvoreB r)
{
    if(!vazia(r) && r->num_chaves < MIN_CHAVES)
        return true;

    return false;
}

arvoreB remover(arvoreB r, int chave)
{
    if(vazia(r))
        return r;

    int pos;
    int achou = busca_pos(r, chave, &pos);
    int i;

    if(achou){
        if(eh_folha(r)){
            for(i = pos; i < r->num_chaves - 1; i++)
                r->chave[i] = r->chave[i + 1];

            r->num_chaves--;
        }
        else{
            arvoreB predecessor = r->filho[pos];
            while(!eh_folha(predecessor))
                predecessor = predecessor->filho[predecessor->num_chaves];

            int chave_predecessor = predecessor->chave[predecessor->num_chaves - 1];
            r->chave[pos] = chave_predecessor;
            r->filho[pos] = remover(r->filho[pos], chave_predecessor);

            if(underflow(r->filho[pos]))
                r = tratar_underflow(r, pos);
        }
    }
    else{
        r->filho[pos] = remover(r->filho[pos], chave);

        if(underflow(r->filho[pos]))
            r = tratar_underflow(r, pos);
    }

    if(r->num_chaves == 0){
        arvoreB nova_raiz = r->filho[0];
        free(r);
        return nova_raiz;
    }

    return r;
}

arvoreB tratar_underflow(arvoreB r, int pos)
{
    arvoreB no_underflow = r->filho[pos];
    int i;

    if(pos > 0 && r->filho[pos - 1]->num_chaves > MIN_CHAVES){
        arvoreB irmao_esq = r->filho[pos - 1];

        for(i = no_underflow->num_chaves; i > 0; i--)
            no_underflow->chave[i] = no_underflow->chave[i - 1];

        no_underflow->chave[0] = r->chave[pos - 1];
        no_underflow->num_chaves++;

        r->chave[pos - 1] = irmao_esq->chave[irmao_esq->num_chaves - 1];

        if(!eh_folha(no_underflow)){
            for(i = no_underflow->num_chaves; i > 0; i--)
                no_underflow->filho[i] = no_underflow->filho[i - 1];

            no_underflow->filho[0] = irmao_esq->filho[irmao_esq->num_chaves];
        }

        irmao_esq->num_chaves--;
    }
    else if(pos < r->num_chaves && r->filho[pos + 1]->num_chaves > MIN_CHAVES){
        arvoreB irmao_dir = r->filho[pos + 1];

        no_underflow->chave[no_underflow->num_chaves] = r->chave[pos];
        no_underflow->num_chaves++;

        r->chave[pos] = irmao_dir->chave[0];

        if(!eh_folha(no_underflow))
            no_underflow->filho[no_underflow->num_chaves] = irmao_dir->filho[0];

        for(i = 0; i < irmao_dir->num_chaves - 1; i++)
            irmao_dir->chave[i] = irmao_dir->chave[i + 1];

        if(!eh_folha(irmao_dir))
            for(i = 0; i < irmao_dir->num_chaves; i++)
                irmao_dir->filho[i] = irmao_dir->filho[i + 1];

        irmao_dir->num_chaves--;
    }
    else{
        if(pos > 0){
            arvoreB irmao_esq = r->filho[pos - 1];

            irmao_esq->chave[irmao_esq->num_chaves] = r->chave[pos - 1];
            irmao_esq->num_chaves++;

            for(i = 0; i < no_underflow->num_chaves; i++)
                irmao_esq->chave[irmao_esq->num_chaves+i] = no_underflow->chave[i];

            if(!eh_folha(no_underflow))
                for(i = 0; i <= no_underflow->num_chaves; i++)
                    irmao_esq->filho[irmao_esq->num_chaves+i] = no_underflow->filho[i];

            irmao_esq->num_chaves += no_underflow->num_chaves;

            for(i = pos - 1; i < r->num_chaves - 1; i++)
                r->chave[i] = r->chave[i+1];

            for(i = pos; i < r->num_chaves; i++)
                r->filho[i] = r->filho[i+1];

            r->num_chaves--;

            if(eh_folha(irmao_esq)){
                for(i = irmao_esq->num_chaves - ((ORDEM-1)/2); i < ORDEM; i++)
                    irmao_esq->filho[i] = NULL;
            }
            free(no_underflow);
        }
        else{
            arvoreB irmao_dir = r->filho[pos+1];

            no_underflow->chave[no_underflow->num_chaves] = r->chave[pos];
            no_underflow->num_chaves++;

            for(i = 0; i < irmao_dir->num_chaves; i++)
                no_underflow->chave[no_underflow->num_chaves+i] = irmao_dir->chave[i];

            if(!eh_folha(no_underflow))
                for(i = 0; i <= irmao_dir->num_chaves; i++)
                    no_underflow->filho[no_underflow->num_chaves+i] = irmao_dir->filho[i];

            no_underflow->num_chaves += irmao_dir->num_chaves;

            for(i = pos; i < r->num_chaves - 1; i++)
                r->chave[i] = r->chave[i+1];

            for(i = pos + 1; i < r->num_chaves; i++)
                r->filho[i] = r->filho[i+1];

            r->num_chaves--;
            free(irmao_dir);
        }
    }

    return r;
}

int maximo(arvoreB r)
{
    if(vazia(r))
        return 0;

    if(eh_folha(r))
        return r->chave[r->num_chaves-1];

    return maximo(r->filho[r->num_chaves]);
}

int minimo(arvoreB r)
{
    if(vazia(r))
        return 0;

    if(eh_folha(r))
        return r->chave[0];

    return minimo(r->filho[0]);
}

static void conta_nos_minimo_aux(arvoreB r, int* total)
{
    if(vazia(r))
        return;

    int i;

    if(r->num_chaves == MIN_CHAVES)
        ++*total;

    for(i = 0; i <= r->num_chaves; i++){
        conta_nos_minimo_aux(r->filho[i], total);
    }
}

int conta_nos_minimo_chaves(arvoreB r)
{
    if(vazia(r))
        return 0;

    int total = 0;

    conta_nos_minimo_aux(r, &total);

    return total;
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

            for(j = 0; j <= atual->num_chaves; j++){
                if(atual->filho[j] != NULL)
                    aux[fim++] = atual->filho[j];
            }
        }
        printf("\n");
    }
}

