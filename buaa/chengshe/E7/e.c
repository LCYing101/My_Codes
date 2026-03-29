#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll read()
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
void write(ll x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
int next_permutation(int j[], int n)
{
    int l, r;
    for (l = n - 1; l > 0 && j[l] > j[l + 1]; l--)
        ;
    if (l == 0)
        return 0;
    for (r = n; j[r] < j[l]; r--)
        ;
    int tmp = j[l];
    j[l] = j[r];
    j[r] = tmp;
    for (l++, r = n; l < r; l++, r--)
    {
        tmp = j[l];
        j[l] = j[r];
        j[r] = tmp;
    }
    return 1;
}
int nxd(int a[], int n) // 归并排序
{
    int ans = 0;
    F3(i,1,n){
        F3(j,i+1,n){
            ans+=a[j]<a[i],ans%=2;
        }
    }
    return ans;
}
int main()
{
    int n = read(), a[10][10], J[10];
    F3(i, 1, n)
    F3(j, 1, n)
    a[i][j] = read();
    for (int i = 1; i <= n; i++)
        J[i] = i;
    ll ans = 0;

    do
    {
        ll temp = 1;
        F3(i, 1, n)
        temp *= a[i][J[i]];
        if (nxd(J,n) == 0)
            ans += temp;
        else
            ans -= temp;
    } while (next_permutation(J, n));
    write(ans), putchar('\n');
    return 0;
}