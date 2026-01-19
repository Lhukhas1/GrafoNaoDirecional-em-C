#ifndef GRAFO_H
#define GRAFO_H

#include <stdio.h>
#include <stdlib.h>

#include "Fila.h"

typedef struct nodo_grafo{
    int vertices;
    struct nodo_grafo *prox;
}Nodo_grafo;

char** criaMatriz(int linhas, int colunas);// Cria uma memoria M x N

int calcula_indice(int i, int j, int colunas);// calcula a posicao M x N na lista de adjacencia

void adicionaVertice(Nodo_grafo **lista_adj, int vertice, int vizinho);//inclui um vertice na lista de adjacencia de um vertice

int testaPosicao(int i, int j, int linhas, int colunas);//verifica se a posicao existe na matriz

void coloca_vizinhos(char **mapa, Nodo_grafo **lista_adj, int linhas, int colunas, int i, int j);// verifica as 4 posicoes possiveis e add um vertice a lista se for possivel

Nodo_grafo** criaListaAdj(int total_vertice);//cria a lista de adjacencia

void preencheLista(char **mapa, Nodo_grafo **lista_adj, int linhas, int colunas);//"preenche" pela primeira vez a lista de adjacencia

void libera_memoria_vertice(Nodo_grafo *lista);//libera toda a lista do vertice

void libera_vertice(Nodo_grafo **lista_adj, int vertice);//chama libera_memoria_vertice e em seguida coloca NULL no vertice

void retira_vertice(Nodo_grafo **lista_adj, int remover, int vertice);//percorre uma lista e retira um determinado vertice

void imprimeMapa(char **mapa, int linhas, int colunas);// imprime o mapa 

void libera_mapa(char **mapa, int linhas);// libera a memoria alocada para o mapa

void atualiza_mapa(char **mapa, int i, int j, char opcao);// coloca um '.' ou 'x' em uma posicao do mapa

int* cria_vetor(int total_vertices);//aloca memoria para um vetor de inteiros

int quant_comp(char **mapa, Nodo_grafo **lista_adj, int linhas, int colunas);//conta a quantidade de componentes conexas do grafo

int bfs(Nodo_grafo** lista_adj, int vertice_origem, int vertice_destino, int total_vertices); 

int dfs(Nodo_grafo **lista_adj, int *visitado, int vertice);

int tamanho(Nodo_grafo **lista_adj, int total_vertices);//conta o tamanho da maior componente conexa

void vertices(Nodo_grafo **lista_adj, int vertice, Fila *fila);//pega todos os vertices que estao em uma lista de adjacencia e coloca em uma fila

#endif