#ifndef FILA_H
#define FILA_H

#include <stdio.h>
#include <stdlib.h>

typedef struct nodo_fila{
    int info;
    struct nodo_fila *prox;
}Nodo_fila;

typedef struct fila{
    Nodo_fila *inicio;
    Nodo_fila *fim;
}Fila;

Fila *criaFila(); // aloca memoria pra fila

void push_fila(Fila *fila, int vertice); //enfilera um elemento na fila

int pop_fila(Fila *fila);// retira um elemento da fila

int vazia_fila(Fila *fila); // retorna 1 se a fila esta vazia

#endif