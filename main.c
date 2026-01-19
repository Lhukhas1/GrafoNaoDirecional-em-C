#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Fila.h"
#include "Grafo.h"

int main(){
    int linhas, colunas, i, j, i1, j1, indice;
    char opcao[10];

    Fila *fila = criaFila(); //cria uma fila

    scanf("%d%d", &linhas, &colunas);

    char **mapa = criaMatriz(linhas, colunas);//cria o mapa e preenche ele
    for (int i = 0; i < linhas; i++)
        for (int j = 0; j < colunas; j++)
            scanf(" %c", &mapa[i][j]);

    Nodo_grafo **lista_adj = criaListaAdj(linhas * colunas);//cria a lista de adjacencia

    preencheLista(mapa, lista_adj, linhas, colunas); //preenche a lista de adjacencia com base no mapa pela primeira vez

    do{
        scanf(" %s", opcao);

        if(!strcmp(opcao, "regioes"))   
            printf("%d regioes; a maior tem area %d\n", quant_comp(mapa, lista_adj, linhas, colunas), tamanho(lista_adj, (linhas * colunas)));
        
        else if(!strcmp(opcao, "cam")){
            scanf(" %d %d %d %d", &i, &j, &i1, &j1);

            int *visitados = cria_vetor((linhas * colunas));

            dfs(lista_adj, visitados, calcula_indice(i, j, colunas));
            //faz a dfs e se ambos foram marcados como visitados por ela tem caminho

            if(visitados[calcula_indice(i1, j1, colunas)] != 1)
                printf("Nao ha caminho de (%d,%d) para (%d,%d)\n", i, j, i1, j1);

            else                                                                       
                printf("De (%d,%d) para (%d,%d) em %d passos\n",i, j, i1, j1, bfs(lista_adj, calcula_indice(i, j, colunas), calcula_indice(i1, j1, colunas), (linhas * colunas)));
            
            free(visitados);//libera o vetor de visitados
        }

        else if(!strcmp(opcao, "x")){
            scanf(" %d %d", &i, &j);
            
            atualiza_mapa(mapa, i, j, 'x');//atualiza mapa colacando a estalactite

            indice = calcula_indice(i, j, colunas);//pega a posiçao que agr nem existe mais

            vertices(lista_adj, indice, fila);//como agr ele é uma estalactite ele esta em outras listas do vertices
                                              //entao pegamos os vertices que ele tem aresta, pra poder retirar ele

            while(!vazia_fila(fila))
                retira_vertice(lista_adj, indice, pop_fila(fila));//tira o vertice com estalictite das listas
            
            libera_vertice(lista_adj, indice);//libera sua do antigo vertice

            imprimeMapa(mapa, linhas, colunas);//imprime o mapa
        }

        else if(!strcmp(opcao, ".")){
            scanf(" %d %d", &i, &j);

            atualiza_mapa(mapa, i, j, '.');// tira a estalactite do mapa

            indice = calcula_indice(i, j, colunas);// pega a posicao dele na lista de adj

            coloca_vizinhos(mapa, lista_adj, linhas, colunas, i, j);//colocar os vizinhos possiveis nele

            vertices(lista_adj, indice, fila);//pega os vertices que ele pode ir agora

            while(!vazia_fila(fila))
                adicionaVertice(lista_adj, pop_fila(fila), indice);//adiciona ele nas lista dos outros ja que agora ele tem aresta

            imprimeMapa(mapa, linhas, colunas);//imprime o mapa
        }

    }while(strcmp(opcao, "F"));

    //fila sempre vai ta vazia dps do ".", "x"
    free(fila);//memoria da fila;
    
    libera_mapa(mapa, linhas);//memoria da matriz

    for(int i = 0; i < (linhas * colunas); i++){//memoria dos vertices da lista
        if(lista_adj[i] != NULL)
            libera_memoria_vertice(lista_adj[i]);            
    }
    free(lista_adj);
    
    return 0;
}