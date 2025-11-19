#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main(){
    srand((unsigned int)time(NULL));
    int tab[20],i,j,n,exist;

    for(i=0;i<21;i++){
        do{
            n=rand()%21+0;
            exist=0;

            for(j=0;j<i;j++){
                if(tab[j]==n){exist=1;break;}
            }

        }while(exist==1);

        tab[i]=n;
        printf("%d ",n);
    }
}