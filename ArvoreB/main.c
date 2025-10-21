#include <stdio.h>
#include "include/arvoreb.h"

int main()
{
    arvoreB r = criar_arvore();

    r = inserir(r, 25);
    r = inserir(r, 20);
    r = inserir(r, 15);
    r = inserir(r, 10);
    r = inserir(r, 5);
    r = inserir(r, 30);
    r = inserir(r, 40);
    r = inserir(r, 35);
    r = inserir(r, 1);
    r = inserir(r, 45);
    r = inserir(r, 52);
    r = inserir(r, 21);
    r = inserir(r, 17);
    r = inserir(r, 19);
    r = inserir(r, 32);
    r = inserir(r, 42);
    r = inserir(r, 39);
    r = inserir(r, 28);
    r = inserir(r, 11);
    r = inserir(r, 7);
    r = inserir(r, 2);
    r = inserir(r, 91);
    r = inserir(r, 73);
    r = inserir(r, 54);
    r = inserir(r, 27);
    r = inserir(r, 65);
    r = inserir(r, 61);
    r = inserir(r, 92);
    r = inserir(r, 24);
    r = inserir(r, 16);
    r = inserir(r, 3);

    //r = remover(r, 39);
    //r = remover(r, 61);
    //r = remover(r, 24);

    imprimir_niveis(r);

    printf("%d\n", conta_nos_minimo_chaves(r));

    return 0;
}
