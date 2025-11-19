#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main(){
    srand((unsigned int)time(NULL));
    int tab1[20],tab2[20],i,j,n,exist;

    for(i=0;i<=20;tab1[i]=i,i++) printf("%d ",tab1[i]);

    printf("\n");

    for(i=0;i<21;i++){
        do{
            n=rand()%21+0;
            exist=0;

            for(j=0;j<i;j++){
                if(tab2[j]==n){exist=1;break;}
            }

        }while(exist==1);

        tab2[i]=n;
        printf("%d ",n);
    }
}