#include<stdio.h>
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define cin(i) scanf("%d",&i)
#define cout(i) printf("%d",&i)
int main(){
    int n,t;
    cin(n);
    F(n-1){
        printf("M");
        cin(t);
        F(t) printf("_");
    }
    printf("M\n");
    return 0;
}