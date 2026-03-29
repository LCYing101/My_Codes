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
int n, m, t;
int diff[(int)1e6 + 5], flag[(int)1e6 + 5];
void init()
{
    scanf("%d%d%d", &n, &m, &t); // ans_last <= t
    int l, r;
    F(n)
    {
        scanf("%d%d", &l, &r);
        diff[l]++, diff[r]--;
    }
    int curr = 0;
    F3(i, 0, t)
    {
        curr += diff[i];
        // printf("curr[%d]=%d ",i,curr);
        if (curr > m)
            flag[i] = 1;
    }
    // printf("\n");
    // F(t) printf("flag[%d]=%d ",i,flag[i]);
    // printf("\n");
    int ctu = 0, ans = 0x7f7f7f7f, _max = 0;
    F3(i, 0, t)
    {
        if (!flag[i])
        {
            ctu++;
        }
        else
        {
            if (ctu > _max)
            {
                _max = ctu;
                ans = i - ctu;
                ctu = 0;
            }
        }
    }
    if (ctu > _max)
    {
        _max = ctu;
        ans = t + 1 - ctu;
        ctu = 0;
    }
    printf("%d\n", ans);
}
int main()
{
    init();
    return 0;
}