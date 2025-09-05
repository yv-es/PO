#include <stdio.h>
#include <stdlib.h>

struct no_ABB{
    int info;
    struct no_ABB *direita;
    struct no_ABB *esquerda;
};
typedef struct no_ABB No_ABB;

struct no_P{
    struct no_ABB *info;
    struct no_P *prox;
};
typedef struct no_P No_P;

No_P *cria_NoP(No_ABB *info){
    No_P *novo = (No_P*) malloc(sizeof(No_P));
    if(novo != NULL){
        novo->info = info;
        novo->prox = NULL;
    }
    return novo;
}

No_ABB *cria_noA(int info){
    No_ABB *novo = (No_ABB*) malloc(sizeof(No_ABB));
    if(novo != NULL){
        novo->info = info;
        novo->esquerda = NULL;
        novo->direita = NULL;
    }
    return novo;    
}

void Insere_arvore_recursiva(No_ABB **arvore, int num){
    if(*arvore == NULL) 
        *arvore = cria_noA(num);
    else if((*arvore)->info > num && (*arvore)->esquerda == NULL)
        (*arvore)->esquerda = cria_noA(num);
    else if((*arvore)->info < num && (*arvore)->direita == NULL)
        (*arvore)->direita = cria_noA(num);
    else if((*arvore)->info > num)
        Insere_arvore_recursiva(&(*arvore)->esquerda, num);
    else if((*arvore)->info < num)
        Insere_arvore_recursiva(&(*arvore)->direita, num);
}   

No_P *empilha(No_P *pilha, No_ABB *info){
    No_P *novo = cria_NoP(info);
    if(pilha != NULL)
        novo->prox = pilha;
    pilha = novo;
    return pilha;
}

No_P *desempilha(No_P *pilha){
    No_P *desempilhado = NULL;
    
    if(pilha != NULL){
        desempilhado = pilha;
        pilha = pilha->prox;   
        free(desempilhado); 
    }
    return pilha;
}


void pre_ordem_interativo(No_ABB *arvore){
    if(arvore != NULL){
        No_P *pilha = empilha(pilha, arvore);
        
        while(pilha!= NULL){
            No_ABB* topo = pilha->info;
            printf("['%d']", topo->info);
            
            pilha = desempilha(pilha);
            if(topo->direita != NULL)
                pilha = empilha(pilha, topo->direita);

            if(topo->esquerda != NULL)
                pilha = empilha(pilha, topo->esquerda);
        }
    }
}


int main(){

    No_ABB *arvore = NULL;
    Insere_arvore_recursiva(&arvore, 30);
    Insere_arvore_recursiva(&arvore, 25);
    Insere_arvore_recursiva(&arvore, 42);
    Insere_arvore_recursiva(&arvore, 49);
    Insere_arvore_recursiva(&arvore, 22);
    Insere_arvore_recursiva(&arvore, 59);
    Insere_arvore_recursiva(&arvore, 41);

    pre_ordem_interativo(arvore);
    
    return 0;
}