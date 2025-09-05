//Determine se uma árvore é simétrica.

#include <stdio.h>
#include <stdlib.h>

struct no_ABB{
    int info;
    struct no_ABB *direita;
    struct no_ABB *esquerda;
};
typedef struct no_ABB No_ABB;

No_ABB *cria_noA(int info){
    No_ABB *novo = (No_ABB*) malloc(sizeof(No_ABB));
    if(novo != NULL){
        novo->info = info;
        novo->esquerda = NULL;
        novo->direita = NULL;
    }
    return novo;    
}


int verifica_simetria(No_ABB *a1, No_ABB *a2){
    if(a1 == NULL && a2 == NULL)
        return 1;
    if(a1 == NULL || a2 == NULL)
        return 0;
    if(a1->info != a2->info)
        return 0;
    return
        verifica_simetria(a1->esquerda, a2->direita) && verifica_simetria(a1->direita, a2->esquerda);
}

int validando_arvore(No_ABB *arvore){
    if(arvore == NULL)
        return 0;
    return verifica_simetria(arvore->esquerda, arvore->direita);
}

void em_ordem(No_ABB *arvore){
    if(arvore != NULL){
        em_ordem(arvore->esquerda);
        printf("[%d]", arvore->info);
        em_ordem(arvore->direita);
    }
}


int main(){
    No_ABB *arvore = cria_noA(25);

    arvore->esquerda = cria_noA(19);
    arvore->direita = cria_noA(19);

    arvore->esquerda->esquerda = cria_noA(17);
    arvore->esquerda->direita = cria_noA(22);
    arvore->direita->direita = cria_noA(17);
    //arvore->direita->esquerda = cria_noA(22);

    if(validando_arvore(arvore))
        printf("Simetrica\n");
    else
        printf("Nao simetrica\n");
 

    return 0;
}