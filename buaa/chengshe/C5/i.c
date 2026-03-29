#include <stdio.h>
#define ll long long
int main() {
    int M;
    scanf("%d", &M);
    int n = M - 2;
    
    ll catalan[30];
    catalan[0] = 1;
    for (int i = 1; i <= n; i++) {
        catalan[i] = catalan[i-1] * (4*i - 2) / (i + 1);
    }
    
    printf("%lld\n", catalan[n]);
    
    return 0;
}