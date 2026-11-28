#include <stdio.h>

int main(){

   int matriz[100][100];
   int n;
   int numero;
   int soma = 0;
   scanf("%d", &n);

   for(int i=0; i<n; i++){
      for(int j=0; j<n; j++){
         scanf("%d", &numero);
         matriz[i][j] = numero;
      }
   }
   for(int i=0; i<n; i++){
      for(int j=0; j<n; j++){
         if(matriz[i][j] != -1)
            soma++;
      }
   }
   if(soma % n == 0)
      printf("sim\n");
   else
      printf("nao\n");

}