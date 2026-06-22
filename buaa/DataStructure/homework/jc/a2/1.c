#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll q_read()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
typedef struct point
{
    ll x, y;
} P;
P a[3], b[3];
void solve()
{
    F3(i,1,2)
    a[i].x = q_read(), a[i].y = q_read();
    F3(i,1,2)
    b[i].x = q_read(), b[i].y = q_read();
    int ax_min = min(a[1].x, a[2].x), ay_min = min(a[1].y, a[2].y);
    int ax_max = max(a[1].x, a[2].x), ay_max = max(a[1].y, a[2].y);
    int bx_min = min(b[1].x, b[2].x), by_min = min(b[1].y, b[2].y);
    int bx_max = max(b[1].x, b[2].x), by_max = max(b[1].y, b[2].y);
    // a[1].x = ax_min, a[1].y = ay_min, a[2].x = ax_max, a[2].y = ay_max;
    // b[1].x = bx_min, b[1].y = by_min, b[2].x = bx_max, b[2].y = by_max;
    int upper = min(ay_max,by_max),lower = max(ay_min,by_min);
    int left = max(ax_min,bx_min),right = min(ax_max,bx_max);
    if(lower >= upper || left >= right){
        printf("0\n");
        return;
    }
    printf("%d\n",(upper-lower)*(right-left));

}
int main()
{
    solve();
    return 0;
}