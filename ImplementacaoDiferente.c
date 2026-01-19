#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct nodo_grafo{
    int vertice;
    struct nodo_grafo *prox;
}nodo_grafo;

char** cria_mapa(int i, int j){
    char **linhas = (char**)malloc(sizeof(char*) * i);

    for(int x = 0; x < i; x++)
        linhas[x] = (char*)malloc(sizeof(char) * j);

    return linhas;
}

nodo_grafo** cria_listaAdj(int totalVertice){
    nodo_grafo **lista = (nodo_grafo**)malloc(sizeof(nodo_grafo*) * totalVertice);
    
    for(int i = 0; i < totalVertice; i++)
        lista[i] = NULL;

    return lista;
}

int valida_posicao(int linhas, int colunas, int i, int j){
    if(i >= 0 && i < linhas && j >=0 && j < colunas)
        return 1;
    return 0;
}

int calcula_vertice(int i, int j, int colunas){
    return (i * colunas) + j;
}

void add_vertice(nodo_grafo **listaAdj, int vertice, int vizinho){
    nodo_grafo *novo = (nodo_grafo*)malloc(sizeof(nodo_grafo));

    novo->vertice = vizinho;

    novo->prox = listaAdj[vertice];
    listaAdj[vertice] = novo;
}

void coloca_vizinhos(char **mapa, nodo_grafo **lista_Adj, int linha, int coluna, int i, int j){
    if(valida_posicao(linha, coluna, i - 1, j) && mapa[i - 1][j] != 'x')
        add_vertice(lista_Adj, calcula_vertice(i, j, coluna), calcula_vertice(i - 1, j, coluna));

    if(valida_posicao(linha, coluna, i + 1, j) && mapa[i + 1][j] != 'x')
        add_vertice(lista_Adj, calcula_vertice(i, j, coluna), calcula_vertice(i + 1, j, coluna));

    if(valida_posicao(linha, coluna, i, j - 1) && mapa[i][j - 1] != 'x')
        add_vertice(lista_Adj, calcula_vertice(i, j, coluna), calcula_vertice(i, j - 1, coluna));

    if(valida_posicao(linha, coluna, i, j + 1) && mapa[i][j + 1] != 'x') 
        add_vertice(lista_Adj, calcula_vertice(i, j, coluna), calcula_vertice(i, j + 1, coluna)); 

}

void preenche_Lista(char **mapa, nodo_grafo **lista_Adj, int linha, int coluna){
    for(int i = 0; i < linha; i++)
        for(int j = 0; j < coluna; j++)
            if(mapa[i][j] != 'x')
                coloca_vizinhos(mapa, lista_Adj, linha, coluna, i, j);
}

void retira_vertice(nodo_grafo **lista_Adj, int vertice, int remover){
    nodo_grafo *atual = lista_Adj[vertice];
    nodo_grafo *anterior = NULL;

    while(atual != NULL && atual->vertice != remover){
        anterior = atual;
        atual = atual->prox;
    }
    if(atual == NULL)//caso nao ache o vertice na lista
        return;

    if(anterior == NULL)
        lista_Adj[vertice] = atual->prox;
    else   
        anterior->prox = atual->prox;
    
    free(atual);
}

void libera_lista(nodo_grafo *lista){
    if(lista == NULL)
        return;
        
    libera_lista(lista->prox);
    free(lista);
}

void destroi_lista(nodo_grafo **lista_adj, int vertice){
    libera_lista(lista_adj[vertice]);
    lista_adj[vertice] = NULL;
}

int* cria_vet(int tamanho, int valor){ //cria um vet de um tamanho especifico e preeenche com um valor especificado
    int *vet = (int*)malloc(sizeof(int) * tamanho);
    for(int i = 0; i < tamanho; i++)
        vet[i] = valor;

    return vet;
}

void pega_vizinhos(int *vet, nodo_grafo *lista){
    nodo_grafo *aux = lista;
    int i = 0;
    while(aux != NULL){
        vet[i] = aux->vertice;
        aux = aux->prox;
        i++;
    }
}

void atualiza_mapa(char **mapa, char op, int i, int j){
    mapa[i][j] = op;
}

void preenche_mapa(char **mapa, int linhas, int colunas){
    for(int i = 0; i < linhas; i++)
        for(int j = 0; j < colunas; j++)
            scanf(" %c", &mapa[i][j]);
}

void printalista_Adj(nodo_grafo **lista_Adj,int tamanho){
    nodo_grafo *aux;
    for(int i = 0; i < tamanho; i++){
        aux = lista_Adj[i];
        printf("vetice %d:", i);
        while(aux != NULL){
            printf(" %d", aux->vertice);
            aux = aux->prox;
        }
        printf("\n");
    }      
}

void mapinha(char **mapa, int linhas, int colunas){
    for(int i = 0; i < linhas; i++){
        for(int j = 0; j < colunas; j++)
            printf("%c", mapa[i][j]);

        printf("\n");
    }
}
//--------FILA-----
typedef struct nodo_fila{
    int valor;
    struct nodo_fila *prox;
}nodo_fila;
typedef struct{
    nodo_fila *inicio, *fim;
}Fila;
Fila* cria_fila(){
    Fila *fila  = (Fila*)malloc(sizeof(Fila));
    fila->inicio = fila->fim = NULL;
    return fila;
}
void push(Fila *fila, int x){
    nodo_fila *novo = (nodo_fila*)malloc(sizeof(nodo_fila));
    novo->valor = x;
    novo->prox = NULL;

    if(fila->fim != NULL)
        fila->fim->prox = novo;
    else
        fila->inicio = novo;
    
    fila->fim = novo;      
}
int pop(Fila *fila){
    nodo_fila *remover = fila->inicio;
    int aux = remover->valor;

    if(fila->inicio == fila->fim)
        fila->fim = NULL;
    
    fila->inicio = remover->prox;

    free(remover);
    return aux;
}
int vazia_fila(Fila *f){
    return f->fim == NULL? 1 : 0;
}
//-----------FILA--------------

int Bfs(nodo_grafo **lista_Adj, int tamanho, int vertice, int busca){
    int *enfilerado = cria_vet(tamanho, 0);
    int *nivel = cria_vet(tamanho, 0);

    Fila *fila = cria_fila();

    push(fila, vertice);
    enfilerado[vertice] = 1;
    nivel[vertice] = 0;

    while(!vazia_fila(fila)){
        int vertice_atual = pop(fila);
        nodo_grafo *atual = lista_Adj[vertice_atual];

        while(atual != NULL){
            if(enfilerado[atual->vertice] == 0){
                push(fila, atual->vertice);
                enfilerado[atual->vertice] = 1;
                nivel[atual->vertice] = nivel[vertice_atual] + 1;
            }
            atual = atual->prox;
        }
    }

    int aux = nivel[busca];
    free(fila);
    free(enfilerado);
    free(nivel);
    return aux;
}

int Dfs(nodo_grafo **lista_Adj, int vertice, int *visitados){
    visitados[vertice] = 1;

    int tamanho = 1;

    nodo_grafo *atual = lista_Adj[vertice];

    while(atual != NULL){
        if(visitados[atual->vertice] == 0)
            tamanho += Dfs(lista_Adj, atual->vertice, visitados);
        
        atual = atual->prox;
    }

    return tamanho;
}

int maiorComponente(nodo_grafo **lista_Adj, char **mapa, int linhas, int colunas, int *quant_componentes){
    int *visitados = cria_vet((linhas * colunas), 0);

    (*quant_componentes) = 0;

    int maior = 0, aux = 0;

    for(int i = 0; i < linhas; i++){
        for(int j = 0; j < colunas; j++){
            if(!visitados[calcula_vertice(i, j, colunas)] && mapa[i][j] != 'x'){
                aux = Dfs(lista_Adj, calcula_vertice(i, j, colunas), visitados);
                (*quant_componentes) ++;
            }
        
            if(aux > maior)
                maior = aux;
        }
    }
    return maior;
}

int main(){
    int linhas, colunas, i, j, i1, j1, *vet, x, remover, adicionar, maiorCcs, aux;
    scanf(" %d %d", &linhas, &colunas);
    char **mapa = cria_mapa(linhas, colunas);
    preenche_mapa(mapa, linhas, colunas);

    nodo_grafo **lista_Adj = cria_listaAdj((linhas * colunas));
    preenche_Lista(mapa, lista_Adj, linhas, colunas);

    char opcao[10];
    do{
        scanf(" %s", opcao);
        
        if(!strcmp(opcao, "regioes")){
            maiorCcs = maiorComponente(lista_Adj, mapa, linhas, colunas, &aux);
            printf("%d regioes; a maior tem area %d\n", aux, maiorCcs);
        }

        else if(!strcmp(opcao, "cam")){
            scanf(" %d %d %d %d", &i, &j, &i1, &j1);

            vet = cria_vet((linhas * colunas), 0);
            aux = Dfs(lista_Adj, calcula_vertice(i, j, colunas), vet);//so pra pegar o retorno

            if(vet[calcula_vertice(i1, j1, colunas)] == 1)
                printf("De (%d,%d) para (%d,%d) em %d passos\n", i, j, i1, j1, Bfs(lista_Adj, (linhas * colunas), calcula_vertice(i, j, colunas), calcula_vertice(i1, j1, colunas)));
            else    
                printf("Nao ha caminho de (%d,%d) para (%d,%d)\n", i, j, i1, j1);
        }

        else if(!strcmp(opcao, ".")){
            scanf(" %d %d", &i, &j);
            atualiza_mapa(mapa, '.', i, j);

            adicionar = calcula_vertice(i, j, colunas);

            coloca_vizinhos(mapa, lista_Adj, linhas, colunas, i, j);

            vet = cria_vet(4, -1);//no max 4 vizinhos
            
            pega_vizinhos(vet, lista_Adj[adicionar]);

            x = 0;
            while(vet[x] != -1){
                add_vertice(lista_Adj, vet[x], adicionar);
                x++;
            }

            mapinha(mapa, linhas, colunas);
            free(vet);
            
        }
        else if(!strcmp(opcao, "x")){
            scanf(" %d %d", &i, &j);
            remover = calcula_vertice(i, j, colunas);
            vet = cria_vet(4, -1);//no max 4 vizinhos
            printf("1\n");
            pega_vizinhos(vet, lista_Adj[remover]);

            printf("2\n");
            x = 0;
            while(vet[x] != -1){
                retira_vertice(lista_Adj, vet[x], remover);
                x++;
            }

            destroi_lista(lista_Adj, calcula_vertice(i, j, colunas));

            atualiza_mapa(mapa, 'x', i, j);
            free(vet);
            mapinha(mapa, linhas, colunas);
        }        
    }while(strcmp(opcao, "F") != 0);

    return 0;
}