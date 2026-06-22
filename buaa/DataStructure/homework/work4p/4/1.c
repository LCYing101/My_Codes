#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll qread()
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
// 定义全局变量

//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
typedef struct
{
    int dir;
    int cnt;
} pace;
pace stack[1050];
int sta_cnt = 0;
bool the_same(int x, int y)
{
    if (((x == 1 || x == 2) && (y == 1 || y == 2)) || ((x == 3 || x == 4) && (y == 3 || y == 4)))
        return true;
    return false;
}
int rev(int a)
{
    if (a == 1)
        return 2;
    else if (a == 2)
        return 1;
    else if (a == 3)
        return 4;
    return 3;
}
void solve()
{
    int dir, cnt;
    while (scanf("%d-%d", &dir, &cnt))
    {
        if (!dir && !cnt)
            break;
        // dir 12 34
        if (!sta_cnt)
            stack[++sta_cnt].dir = dir, stack[sta_cnt].cnt = cnt;
        else
        {
            pace top = stack[sta_cnt];
            if (!the_same(top.dir, dir))
                stack[++sta_cnt].dir = dir, stack[sta_cnt].cnt = cnt;
            else
            {
                --sta_cnt;
                if (dir == top.dir)
                    top.cnt += cnt, stack[++sta_cnt] = top;
                else if (top.cnt == cnt)
                    continue;
                else if (top.cnt > cnt)
                    top.cnt -= cnt, stack[++sta_cnt] = top;
                else if (top.cnt < cnt)
                    stack[++sta_cnt].dir = dir, stack[sta_cnt].cnt = cnt - top.cnt;
            }
        }
    }
    rof(i, sta_cnt, 1)
        printf("%d-%d ", rev(stack[i].dir), stack[i].cnt);
    endl;
}
int main()
{
    solve();
    return 0;
}