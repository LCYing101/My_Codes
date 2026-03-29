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
int map[25][25];
int dx[] = {0, 1, 1, 1}, dy[] = {1, 0, -1, 1};
//
bool check(int i, int j) // 合法1
{
    if (i > 0 && i < 20 && j > 0 && j < 20)
        return 1;
    return 0;
}
void solve()
{
    F3(i, 1, 19)
    F3(j, 1, 19)
    map[i][j] = qread();

    F3(i, 1, 19)
    {
        F3(j, 1, 19)
        {
            if (!map[i][j])
                continue;
            
            int ctu, crt_x, crt_y;
            F3(d, 0, 3)
            {
                ctu = 0, crt_x = i, crt_y = j;
                while (ctu < 4 && check(crt_x, crt_y) && map[crt_x][crt_y] == map[i][j])
                {
                    crt_x += dx[d], crt_y += dy[d], ctu++;
                }

                if (ctu == 4 && ((check(i - dx[d], j - dy[d]) && !map[i - dx[d]][j - dy[d]]) || (check(i + 4 * dx[d], j + 4 * dy[d]) && !map[i + 4 * dx[d]][j + 4 * dy[d]])))
                {
                    printf("%d:%d,%d\n", map[i][j], i, j);
                    return;
                }
            }
        }
    }
    printf("No\n");
}
int main()
{
    solve();
    return 0;
}