#include <stdio.h>
#include <stdlib.h>

struct noAVL{
    int info;
    int fb;
    struct noAVL *pai;
    struct noAVL *dir;
    struct noAVL *esq;
};
typedef struct noAVL NoAVL;

NoAVL *criaNoAVL(int info){
    NoAVL *novo = (NoAVL*) malloc(sizeof(NoAVL));
    novo->info = info;
    novo->dir = NULL;
    novo->esq = NULL;
    novo->pai = NULL;
    novo->fb = 0;
    return novo;
}

void recalculaFb(NoAVL *candidato, int chave){
    if(candidato != NULL){
        while(candidato->info != chave){
            if(chave < candidato->info){
                candidato->fb++;
                candidato = candidato->esq;
            }else{
                candidato->fb--;
                candidato = candidato->dir;
            }
        }
    }
}

NoAVL *rotacaoDireita(NoAVL *candidato){
    NoAVL *filho = candidato->esq;
    NoAVL *neto = filho->dir;

    filho->dir = candidato;
    candidato->esq = neto;

    if(neto != NULL)
        neto->pai = candidato;

    filho->pai = candidato->pai;
    candidato->pai = filho;
    candidato->fb = 0;
    filho->fb = 0;

    return filho;
}

NoAVL *rotacaoEsquerda(NoAVL *candidato){
    NoAVL *filho = candidato->dir;
    NoAVL *neto = filho->esq;

    filho->esq = candidato;
    candidato->dir = neto;

    if(neto != NULL)
        neto->pai = candidato;

    filho->pai = candidato->pai;
    candidato->pai = filho;
    candidato->fb = 0;
    filho->fb = 0;

    return filho;
}

NoAVL *rotacaoDireitaEsquerda(NoAVL *candidato){
    NoAVL *filho = candidato->dir;
    NoAVL *neto = filho->esq;

    candidato->dir = rotacaoDireita(filho);
    filho = rotacaoEsquerda(candidato);

    filho->fb = 0;
    if(neto->fb == 1)
        candidato->fb = -1;
    else{
        if(neto->fb == -1)
            filho->fb = 1;
        candidato->fb = 0;
    }
    neto->fb = 0;

    return filho;
}

NoAVL *rotacaoEsquerdaDireita(NoAVL *candidato){
    NoAVL *filho = candidato->esq;
    NoAVL *neto = filho->dir;

    candidato->esq = rotacaoEsquerda(filho);
    filho = rotacaoDireita(candidato);
    
    filho->fb = 0;
    if(neto->fb == 1)
        candidato->fb = -1;
    else{
        if(neto->fb == -1)
            filho->fb = 1;
        candidato->fb = 0;
    }
    neto->fb = 0;
}


NoAVL *rotacaoGeral(NoAVL *candidato){
    NoAVL *novaRaiz;
    if(candidato->fb == 2){
        if(candidato->esq->fb == -1)//rotacao dupla
            novaRaiz = rotacaoEsquerdaDireita(candidato);
        else
            novaRaiz = rotacaoDireita(candidato);
    }else{ // -2
        if(candidato->dir->fb == -1)
            novaRaiz = rotacaoEsquerda(candidato);
        else
            novaRaiz = rotacaoDireitaEsquerda(candidato);
    }
    return novaRaiz;
}

NoAVL *insereArvore(NoAVL *arvore, int num, NoAVL **candidato){
    NoAVL *novo = criaNoAVL(num);
    if(arvore == NULL)
        arvore = criaNoAVL(num);
    else{
        NoAVL *aux = arvore;
        NoAVL *aux2 = NULL;
        while(aux != NULL){
            if(aux->fb != 0)
                *candidato = aux;
            aux2 = aux;
            if(aux->info > num) //menor anda pra esquerda
                aux = aux->esq;
            else //maior pra direita
                aux = aux->dir;
        }
        if(aux2->info > num)//se for maior bota na esq
            aux2->esq = novo;
        else if(aux2->info < num)
            aux2->dir = novo;
    }
    return arvore;

}


NoAVL *insereAVL(NoAVL *arvoreAVL, int info){
    NoAVL *candidato = arvoreAVL;
    if(arvoreAVL == NULL)
        arvoreAVL = criaNoAVL(info);
    else{
        arvoreAVL = insereArvore(arvoreAVL, info, &candidato);
        recalculaFb(arvoreAVL, info);
        if(candidato->fb == 2 || candidato->fb == -2)
            if(candidato->pai == NULL)
                arvoreAVL = rotacaoGeral(candidato);
            else{
                if(candidato->pai->esq == candidato)
                    candidato->pai->esq = rotacaoGeral(candidato);
                else
                    candidato->pai->dir = rotacaoGeral(candidato);
            }
    }
    return arvoreAVL;
}


void emOrdem(NoAVL *arvoreAVL){
    if(arvoreAVL != NULL){
        emOrdem(arvoreAVL->esq);
        printf("%d ", arvoreAVL->info);
        emOrdem(arvoreAVL->dir);
    }

}

int main(){
    NoAVL *a1 = NULL;
    a1 = insereAVL(a1, 40);
    a1 = insereAVL(a1, 10);
    a1 = insereAVL(a1, 30);
    a1 = insereAVL(a1, 60);
    a1 = insereAVL(a1, 50);
    a1 = insereAVL(a1, 55);
    emOrdem(a1);
    printf("\n");

    return 0;
}