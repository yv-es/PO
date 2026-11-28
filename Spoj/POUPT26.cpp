    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
 
 
    struct noAbb{
        int pontuacao;
        int id;
        struct noAbb *dir;
        struct noAbb *esq;
        struct noAbb *pai;
    };
    typedef struct noAbb NoABB;
 
    NoABB *criaNoABB(int id, int pontuacao){
        NoABB *novo = (NoABB*) malloc(sizeof(NoABB));
        novo->id = id;
        novo->pontuacao = pontuacao;
        novo->dir = NULL;
        novo->esq = NULL;
        return novo;
    }
 
    void InsereArvore(NoABB **arvore, int id, int pontuacao){
        if(*arvore == NULL)
            *arvore = criaNoABB(id, pontuacao);
        else if((*arvore)->pontuacao >= pontuacao && (*arvore)->esq == NULL)
            (*arvore)->esq = criaNoABB(id, pontuacao);
        else if((*arvore)->pontuacao <= pontuacao && (*arvore)->dir == NULL)
            (*arvore)->dir = criaNoABB(id, pontuacao);
        else if((*arvore)->pontuacao >= pontuacao)
            InsereArvore(&(*arvore)->esq, id, pontuacao);
        else if((*arvore)->pontuacao < pontuacao)
            InsereArvore(&(*arvore)->dir, id, pontuacao);
    }
 
    void emOrdem(NoABB *arvore){
        if(arvore != NULL){
            emOrdem(arvore->esq);
            printf("['id:%d pontuacao:%d']", arvore->id, arvore->pontuacao);
            emOrdem(arvore->dir);
        }
    }
 

NoABB * sucessor(NoABB *no_remover)
{

    // por sucessor
    NoABB *suc = no_remover->dir;

    while (suc->esq != NULL)
    {
        suc = suc->esq;
    }

    return suc;
}

NoABB* antecessor(NoABB *no_remover)
{

    // por sucessor
    NoABB *ant = no_remover->esq;

    while (ant->dir != NULL)
    {
        ant = ant->dir;
    }

    return ant;
}

NoABB *removeNo(NoABB *raiz, int chave)
{

    NoABB *no_remover = raiz;
    NoABB *pai_no_remover = NULL;
    NoABB *copia = NULL;

    while (no_remover != NULL && no_remover->id != chave)
    {
        if (no_remover->id < chave)
            no_remover = no_remover->dir;
        else
            no_remover = no_remover->esq;
    }

    while (no_remover != NULL) 
    {
        if (no_remover->esq == NULL && no_remover->dir == NULL)
        {
            if (raiz == no_remover)
            {
                free(raiz);
                no_remover = raiz = NULL;
            }
            else
            {
                if (no_remover->pai->esq->id == chave)
                no_remover->pai->esq = NULL;
                else
                no_remover->pai->dir = NULL;

                free(no_remover);
                no_remover = NULL;
            }
        }
        else
        {

            if (no_remover->dir != NULL)
                copia = sucessor(no_remover);
            else
                copia = antecessor(no_remover);
            no_remover->id = copia->id;            
            no_remover = copia;
            chave = copia->id;
        }
        
    }
    return raiz;
}
 
    void procuraPosicao(NoABB *arvore, int vet[], int *i){
        if(arvore != NULL){
            procuraPosicao(arvore->dir, vet, i);
            vet[*i] = arvore->id;
            (*i)++;
            procuraPosicao(arvore->esq, vet, i);
        }
    }
 
    void range(NoABB *arvore, int range1, int range2, int *qntRange){
        if(arvore != NULL){
            if(arvore->pontuacao >= range1 && arvore->pontuacao <= range2){
                printf("%d ", arvore->id);
                (*qntRange)++;
            }
            range(arvore->dir, range1, range2, qntRange);
            range(arvore->esq, range1, range2, qntRange);
        }
    }
 
    void countAbove(NoABB *arvore, int qnt, int *qnt1){
        if(arvore != NULL){
            if(arvore->pontuacao > qnt)
                (*qnt1)++;
            countAbove(arvore->dir, qnt, &(*qnt1));
            countAbove(arvore->esq, qnt, &(*qnt1));
        }
    }
    void countBelow(NoABB *arvore, int qnt, int *qnt12){
        if(arvore != NULL){
            if(arvore->pontuacao < qnt)
                (*qnt12)++;
            countBelow(arvore->dir, qnt, &(*qnt12));
            countBelow(arvore->esq, qnt, &(*qnt12));
        }
    }
 
    int procuraMaior(NoABB *arvore){
        if(arvore != NULL){
            NoABB *aux = arvore;
            NoABB *auxPai = arvore;
            while(aux != NULL){
                auxPai = aux;
                aux = aux->dir;
            }
            return auxPai->id;
        }
        else
            return 0;
 
    }
 
    int procuraMenor(NoABB *arvore){
        if(arvore != NULL){
            NoABB *aux = arvore;
            NoABB *auxPai = arvore;
 
            while(aux != NULL){
                auxPai = aux;
                aux = aux->esq;
            }
            return auxPai->id;
        }
        else
            return 0;
 
    }
 
 
void em_ordem(NoABB *raiz)
{
    if (raiz != NULL)
    {
        em_ordem(raiz->esq);
        printf("%d", raiz->pontuacao);
        em_ordem(raiz->dir);
    }
}
 
    int main(){
        int n = 0;
        int id = 0;
        int pontuacao = 0;
        char leitura[50];
        int certo = 0;
        int vet[100000];
        int i = 0;
 
        NoABB *arvore = NULL;
        scanf("%d", &n);
 
        for(int j=0; j<n; j++){
        	scanf("%s", leitura);
 
            if(!strcmp(leitura, "REGISTER")){
                scanf("%d %d", &id, &pontuacao);
                InsereArvore(&arvore, id, pontuacao); 
            }
            
            else if(!strcmp(leitura, "UPDATE")){
                scanf("%d %d", &id, &pontuacao);
                removeNo(arvore, id);
                InsereArvore(&arvore, id, pontuacao);
            }
 
            else if(!strcmp(leitura, "POSITION")){ 
                getchar();
                scanf("%d", &id); 
                procuraPosicao(arvore, vet, &i);
                int flag = 1;
                int posicao = 1;
                for(int j = 0; j < i && flag == 1; j++){
                    if(vet[j] == id)
                        flag = 0;
                    else
                        posicao++;
                }
                flag = 1;
                if(arvore != NULL)
                    printf("%d\n", posicao);
                else
                    printf("NOT_FOUND\n");
                posicao = 1;
 
                for(int j = 0; j < i; j++)
                    vet[j] = 0;
                i = 0;
            }
        
            else if(!strcmp(leitura, "RANGE")){
                int intervalo1;
                int intervalo2;
                int qntRange;
                getchar();
                scanf("%d %d", &intervalo1, &intervalo2);
                range(arvore, intervalo1, intervalo2, &qntRange);
                if(qntRange != 0)
                    printf("\n");
                if(qntRange == 0)
                    printf("EMPTY\n");
                qntRange = 0;
            }
 
            else if(!strcmp(leitura, "TOP")){
                int maior = procuraMaior(arvore);
                if(maior != 0){
                    printf("%d\n", maior);
                }
                else
                    printf("EMPTY\n");
            }
            
            else if(!strcmp(leitura, "BOTTOM")){
                int menor = procuraMenor(arvore);
                if(menor != 0)
                    printf("%d\n", menor);
                if(menor == 0)
                    printf("EMPTY\n");
 
            }
 
            else if(!strcmp(leitura, "COUNT_ABOVE")){
                int qnt = 0;
                int qnt2 = 0;
                scanf("%d", &qnt);
                countAbove(arvore, qnt, &qnt2);
                printf("%d\n", qnt2);
                qnt2 = 0;
            }
 
            else if(!strcmp(leitura, "COUNT_BELOW")){
                int qnt = 0;
                int qnt2 = 0;
                scanf("%d", &qnt);
                countBelow(arvore, qnt, &qnt2);
                printf("%d\n", qnt2);
                qnt2 = 0;
            }
            
        }
        return 0;
    } 