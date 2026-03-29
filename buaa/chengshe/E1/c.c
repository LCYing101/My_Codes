#include<stdio.h>
int main(){
    int x0,y0,vx,vy,t;
    scanf("%d%d%d%d%d",&x0,&y0,&vx,&vy,&t);
    printf("%d %d\n",x0+t*vx,y0+t*vy);
}