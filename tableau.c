#include<stdio.h>

int main(){
    int i;
    char tab[20];
    for(i=0;i<=20;i++,tab[i]=i) printf("%d ",tab[i]);
}