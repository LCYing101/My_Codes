#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int flag = 1, t[70], pos; // 1正 -1负
ll n;
void init()
{
    scanf("%lld", &n);
    if (n < 0)
        flag = -1, n = -n;
    int cnt = 0;
    while (n > 0)
    {
        t[cnt++] = n & 1;
        n >>= 1;
    }
}
void solve()
{
    int ctn = 0;
    for (int i = 0; i <= 65; i++)
    {
        t[i + 1] += t[i] / 2, t[i] %= 2; // 进位
        if (t[i])
        {
            ctn++;
            pos = i;
        }
        else
        {
            if (ctn >= 2)
            { // t[i-ctn] ~ t[i-1] = 1
                t[i - ctn] = -1;
                F3(j, i - ctn + 1, i - 1) t[j] = 0;
                t[i]++;
                ctn = 1;
                pos = i;
            }
            else ctn=0;
        }
    }
}
int main()
{
    init();
    solve();
    F3(i,0,pos){
        printf("%d ",flag*t[i]);
    }
    printf("\n");
    return 0;
}