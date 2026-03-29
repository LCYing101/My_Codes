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
char a[2005], b[2005];
int cmp(int la, int ra, int lb, int rb)
{
    if (la == ra)
        return a[la] == b[lb];
    if ((ra - la + 1) % 2)
    {
        int flag = 1;
        F3(i, 0, ra - la)
        if (a[la + i] != b[lb + i])
            flag = 0;
        return flag;
    }
    return (cmp(la, (la + ra) / 2, lb, (lb + rb) / 2) && cmp((la + ra) / 2 + 1, ra, (lb + rb) / 2 + 1, rb)) || (cmp(la, (la + ra) / 2, (lb + rb) / 2 + 1, rb) && cmp((la + ra) / 2 + 1, ra, lb, (lb + rb) / 2));
}
void solve()
{
    scanf("%s\n%s", a, b);
    int len_a = strlen(a), len_b = strlen(b);
    int len = len_a;
    if (len_a != len_b)
    {
        printf("qaq\n");
        return;
    }
    if (cmp(0, len - 1, 0, len - 1))
        printf("Mocha Parfait!\n");
    else
        printf("qaq\n");
}
int main()
{
    int tt;
    scanf("%d", &tt);
    while (tt--)
    {
        solve();
    }
    return 0;
}