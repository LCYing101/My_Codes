#include <stdio.h>
typedef long long ll;
ll n, a[1005], d, f[1005], pos,cnt=0;
void solve()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lld", &a[i]);
        d += a[i];
    }
    if (d % 2)
    {
        printf("0\n");
        return;
    }
    d /= 2; // d为直径
    for (int i = 1; i <= n; i++)
    {
        ll sum = 0;
        for (int j = i; j <= n; j++)
        {
            sum += a[j];
            if (sum > d)
            {
                break;
            }
            if (sum == d)
            {
                f[i] = j + 1; // i与j+1是对角线
                f[j + 1] = i;
                cnt++;
                if(i == 1) {f[n+1]=j+1;cnt++;}
                break;
            }
        }
    }
    printf("cnt=%lld\n",cnt);
    printf("%lld\n",cnt*(cnt-1)/2-(cnt-1));
}
int main()
{
    solve();
    return 0;
}