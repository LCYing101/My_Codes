
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int t;
// int dx[]={1,1,-1,-1},dy[]={1,-1,1,-1};
char m[10000][10000];
int p3[10];
void p(int x, int y)
{
    m[x][y] = 'x';
    m[x - 1][y - 1] = m[x + 1][y + 1] = '\\';
    m[x - 1][y + 1] = m[x + 1][y - 1] = '/';
}
void d(int s, int x, int y)
{ // x,y左上角坐标
    if (s == 2)
    {
        p(x + 1, y + 1), p(x + 4, y + 4), p(x + 7, y + 7), p(x + 1, y + 7), p(x + 7, y + 1);
        return;
    }
    d(s - 1, x, y);
    d(s - 1, x + 2 * p3[s - 1], y);
    d(s - 1, x + p3[s - 1], y + p3[s - 1]);
    d(s - 1, x, y + 2 * p3[s - 1]);
    d(s - 1, x + 2 * p3[s - 1], y + 2 * p3[s - 1]);
}
int main()
{
    scanf("%d", &t);
    p3[0] = 1;
    F3(i, 1, 10)
    {
        p3[i] = p3[i - 1] * 3;
        // printf("p3[%d]=%d\n", i, p3[i]);
    }

    if (t == 0)
    {
       putchar('x');
        return 0;
    }
    if (t > 1)
        d(t, 1, 1);
    else
        p(2, 2);
    F3(i, 1, p3[t])
    {
        F3(j, 1, p3[t])
        {
            if (m[i][j] == 0)
                putchar(' ');
            else
                putchar(m[i][j]);
        }
        printf("\n");
    }
    return 0;
}