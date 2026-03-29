#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;     
int cnt;   
int n,k; 
char curr[150];
void bt(int pos, int l_used, int r_used) {
    if (cnt >= k) return;
    if (pos == 2 * n) {
        F3(i,0,2*n-1) printf("%c",curr[i]);
        printf("\n");
        cnt++;
        return;
    }
    if (l_used < n) {
        curr[pos] = '(';
        bt(pos + 1, l_used + 1, r_used);
    }
    if (r_used < l_used) { 
        curr[pos] = ')';
        bt(pos + 1, l_used, r_used + 1);
    }
}
int main() {
    scanf("%d %d", &n, &k);
    bt(0, 0, 0);
    return 0;
}