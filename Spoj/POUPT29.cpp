#include <stdio.h>

int buscaProfundidade(int vet[1000], int grafo[1000][1000], int n){
    int cont = 0;
    for(int i=0; i<n; i++){
        if(vet[i] == 0){
            cont++;
            profundidade(i, vet, grafo, n);
        }
    }
    return cont;
}

void profundidade(int i, int vet[1000], int grafo[1000][1000], int n){
    vet[i] = 1;
    for(int w=0; w<n; w++){
        if(grafo[i][w] == 1 && vet[w] == 0){
            profundidade(w, vet, grafo, n);
        }
    }
}


int main(){

    int n; //numero ilhas
    int m; //qnt pontes
    int cont = 0;
    int mat[5000][2];
    int grafo[1000][1000];
    int vet[1000];
    int num;
    int num2;

    scanf("%d %d", &n, &m);

    for(int i=0; i<n; i++){
        vet[i] = 0;
    }

    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            grafo[i][j] = -1;
        }
    }
    
    for(int i=0; i<m; i++){
        for(int j=0; j<2; j++){
            scanf("%d", &num);
            mat[i][j] = num;
        }
    }
    
    for(int i=0; i<n; i++){
        for(int j=0; j<1; j++){
            grafo[mat[i][j]-1][mat[i][j+1]-1] = 1;  
            grafo[mat[i][j+1]-1][mat[i][j]-1] = 1;
        }
    }
    
    cont = buscaProfundidade(vet, grafo, n);
    printf("%d\n", cont);
    
    return 0;
}