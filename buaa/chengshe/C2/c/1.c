#include<stdio.h>
const double pi=3.14159265358979;
int main(){
    int n;
    double r;
    scanf("%d",&n);
    while(n--){
        scanf("%lf",&r);
        printf("%.4lf\n",2*pi*r);
    }
    return 0;
}