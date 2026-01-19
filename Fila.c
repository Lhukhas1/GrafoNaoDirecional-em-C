#include "Fila.h"

Fila* criaFila() {
    Fila* fila = (Fila*)malloc(sizeof(Fila));
    fila->inicio = fila->fim = NULL;
    return fila;
}

void push_fila(Fila *fila, int vertice){
    Nodo_fila *novo = (Nodo_fila*)malloc(sizeof(Nodo_fila));

    novo->info = vertice;
    novo->prox = NULL;

    if(fila->fim != NULL) 
        fila->fim->prox = novo;
    else 
        fila->inicio = novo;

    fila->fim = novo;
}

int pop_fila(Fila* fila) {
    int aux = fila->inicio->info;
    Nodo_fila *prox = fila->inicio->prox;

    if(fila->inicio == fila->fim)
        fila->fim = NULL;
    
    free(fila->inicio);
    fila->inicio = prox;

    return aux;
}

int vazia_fila(Fila* fila) {
    return fila->fim == NULL ? 1 : 0;
}

