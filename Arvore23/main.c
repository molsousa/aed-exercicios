#include <stdio.h>
#include "include/arvore23.h"

int main()
{
    arvore23 r = criar_arvore();

    r = inserir(r, 5);
    r = inserir(r, 7);
    r = inserir(r, 16);
    r = inserir(r, 32);
    r = inserir(r, 42);
    r = inserir(r, 52);
    r = inserir(r, 22);
    r = inserir(r, 14);
    r = inserir(r, 28);
    r = inserir(r, 12);
    r = inserir(r, 39);

    printf("Total de nos: %d\n", conta_nos(r));

    printf("Minimo: %d\n", minimo(r));

    printf("Maximo: %d\n\n", maximo(r));

    imprimir_niveis(r);
    printf("\n");

    in_ordem(r);

    return 0;
}
