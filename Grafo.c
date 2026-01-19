#include "Grafo.h"

char** criaMatriz(int linhas, int colunas){//cria uma matriz MxN 
    char **matriz = (char**)malloc(sizeof(char*) * linhas);

    for (int i = 0; i < linhas; i++)
        matriz[i] = (char*)malloc(sizeof(char) * colunas);

    return matriz;
}

int calcula_indice(int i, int j, int colunas){ //calcula a posicao da lista no qual corresponde as posicoes i, j da matriz
    return (i * colunas) + j;
}

void adicionaVertice(Nodo_grafo **lista_adj, int vertice, int vizinho){//coloca um vizinho no inicio da lista encadeada do vertice
    Nodo_grafo *novo = (Nodo_grafo*)malloc(sizeof(Nodo_grafo));

    novo->vertices = vizinho;

    novo->prox = lista_adj[vertice];
    lista_adj[vertice] = novo;
}

int testaPosicao(int i, int j, int linhas, int colunas){//verifica se i e j sao coordenadas que existem na matriz
    if(i >= 0 && i < linhas && j >= 0 && j < colunas)
        return 1;

    return 0;
}

void coloca_vizinhos(char **mapa, Nodo_grafo **lista_adj, int linhas, int colunas, int i, int j){//adiciona os vertices que tem arestas com ele
    if(mapa[i][j] == '.'){

        int vertice = calcula_indice(i, j, colunas);

        if(testaPosicao(i - 1, j, linhas, colunas) && mapa[i - 1][j] != 'x')//posicao acima
            adicionaVertice(lista_adj, vertice, calcula_indice(i - 1, j, colunas));

        if(testaPosicao(i + 1, j, linhas, colunas) && mapa[i + 1][j] != 'x')//posicao abaixo
            adicionaVertice(lista_adj, vertice, calcula_indice(i + 1, j, colunas));

        if(testaPosicao(i, j - 1, linhas, colunas) && mapa[i][j - 1] != 'x')//posicao a esquerda
            adicionaVertice(lista_adj, vertice, calcula_indice(i, j - 1, colunas));

        if(testaPosicao(i, j + 1, linhas, colunas) && mapa[i][j + 1] != 'x')//posica a direita
            adicionaVertice(lista_adj, vertice, calcula_indice(i, j + 1, colunas));
    }
}

Nodo_grafo** criaListaAdj(int total_vertice){// aloca memoria para a lista de adjacencia e inicia suas posiçoes com NULL
    Nodo_grafo **lista = (Nodo_grafo**)malloc(sizeof(Nodo_grafo*) * total_vertice);

    for(int i = 0; i < total_vertice; i++)//coloca NULL em todas suas posicoes
        lista[i] = NULL;

    return lista;
}

void preencheLista(char **mapa, Nodo_grafo **lista_adj, int linhas, int colunas){//adiciona todos os possiveis vertices a lista de adjacencia
    for(int i = 0; i < linhas; i ++)                                               
        for(int j = 0; j < colunas; j++)
            coloca_vizinhos(mapa, lista_adj, linhas, colunas, i, j);
}


void libera_memoria_vertice(Nodo_grafo *lista){//libera memoria de toda a lista de um determinado vertice
    if(lista == NULL)
        return;
    libera_memoria_vertice(lista->prox);
    free(lista);
}

void libera_vertice(Nodo_grafo **lista_adj, int vertice){//retira sua lista e inicia ele com NULL
    libera_memoria_vertice(lista_adj[vertice]);
    lista_adj[vertice] = NULL;
}

void retira_vertice(Nodo_grafo **lista_adj, int remover, int vertice){//retira um vertice de uma lista 
    Nodo_grafo *atual = lista_adj[vertice];
    Nodo_grafo *anterior = NULL; // como o atual e o primeiro o anterior ainda nao existe

    while(atual->vertices != remover){//achar o vertice que vai ser removido
        anterior = atual;
        atual = atual->prox;
    }

    if(anterior == NULL)//primeiro elemento
        lista_adj[vertice] = atual->prox;
    else 
        anterior->prox = atual->prox;// caso nao seja o primeiro so troca os ponteiros
    
    free(atual);
}


void imprimeMapa(char **mapa, int linhas, int colunas){//imprime o mapa
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++)
            printf("%c", mapa[i][j]);

        printf("\n");
    }
}

void vertices(Nodo_grafo **lista_adj, int vertice, Fila *fila){ //coloca os vertice da lista em uma fila para nao perder seus vizinhos
    Nodo_grafo *aux = lista_adj[vertice];

    while(aux != NULL){
        int num = aux->vertices;
        push_fila(fila, num);
        aux = aux->prox;
    }
}

void libera_mapa(char **mapa, int linhas){//libera a memoria do mapa
    for(int i = 0; i < linhas; i++)
        free(mapa[i]);
    free(mapa);
}

void atualiza_mapa(char **mapa, int i, int j, char opcao){//atualiza uma posicao do mapa com o '.', 'x'
    mapa[i][j] = opcao;
}

int* cria_vetor(int total_vertices){ //cria um vetor e ja inicia suas posiçoes com 0 
    int *vet = (int*)malloc(sizeof(int) * total_vertices);
    for(int i = 0; i < total_vertices; i++)
        vet[i] = 0;
    
    return vet;
}

int quant_comp(char **mapa, Nodo_grafo **lista_adj, int linhas, int colunas){//conta a quantidade de componentes conexas
    int CCs = 0, aux;// CCs = componentes conexas

    int *visitados = cria_vetor((linhas * colunas));//cria o vetor de visitados

    for(int i = 0; i < linhas; i++){
        for(int j = 0; j < colunas; j++){
            if(mapa[i][j] != 'x'){

            aux = calcula_indice(i, j, colunas);
                if(visitados[aux] == 0){
                    aux = dfs(lista_adj, visitados, aux);//aux so pra pegar o retorno da funçao
                    CCs ++;
                }
            }
        }
    }

    free(visitados); 
    return CCs;
}

int tamanho(Nodo_grafo **lista_adj, int total_vertices){//conta o tamanho da maior compenente conexa
    int tam = 0, aux;

    int *visitados = cria_vetor(total_vertices);

    for(int i = 0; i < total_vertices; i++) {
        if(visitados[i] == 0){
            aux = dfs(lista_adj, visitados, i);

            if(tam < aux) 
                tam = aux; // muda o tamanho pra maior componente
        }
    }
    free(visitados); 
    return tam;
}

int bfs(Nodo_grafo **lista_adj, int vertice_origem, int vertice_destino, int total_vertices){
    int *visitados = cria_vetor(total_vertices);
    int *distancia = cria_vetor(total_vertices);

    Fila *fila = criaFila();

    distancia[vertice_origem] = 0;

    push_fila(fila, vertice_origem);
    visitados[vertice_origem] = 1;

    while(!vazia_fila(fila)) {
        int vertice_atual = pop_fila(fila);

        Nodo_grafo *lista = lista_adj[vertice_atual];

        while(lista != NULL) {
            int vertice = lista->vertices;

            if(visitados[vertice] == 0){

                push_fila(fila, lista->vertices);

                visitados[vertice] = 1;
                distancia[vertice] = distancia[vertice_atual] + 1;
            }

            lista = lista->prox;
        }
    }
    
    int aux = distancia[vertice_destino];

    free(visitados);
    free(distancia);
    free(fila);

    return aux;
}


int dfs(Nodo_grafo **lista_adj, int *visitado, int vertice){
    visitado[vertice] = 1;

    int tamanho_componente = 1; 

    Nodo_grafo *vertice_atual = lista_adj[vertice];

    while(vertice_atual != NULL){
        if(visitado[vertice_atual->vertices] == 0)
            tamanho_componente += dfs(lista_adj, visitado, vertice_atual->vertices);
        
        vertice_atual = vertice_atual->prox;
    }

    return tamanho_componente;
}

