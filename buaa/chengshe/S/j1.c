#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <stdbool.h>
typedef long long ll;

int n, k;
ll a[200010], b[200010];

int need[200010];
bool check(ll x)
{
    memset(need, 0, sizeof(need));
    int cnt = 0;
    for (int i = 1; i <= n; i++)
    {
        ll have = a[i];
        while (true)
        {
            ll nxt = have / b[i] + 1;
            if (nxt >= k)
                break;
            // printf("add %d to %d as have %d b %d\n",nxt,i,have,b[i]);
            need[nxt]++;
            have += x;
            // if(++cnt>n) return false;
        }
    }
    for (int i = 1; i <= k; i++)
    {
        need[i] += need[i - 1];
        if (need[i] > i)
            return 0;
    }
    return 1;
}
void run()
{
    if (scanf("%d%d", &n, &k) != 2)
        exit(0);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &b[i]);
    ll l = 0, r = 1.1e18;
    // printf("%d\n",check(5));
    while (l < r)
    {
        ll mid = (l + r) / 2;
        bool rt = check(mid);
        // printf("mid %lld is %d\n",mid,rt);
        if (rt)
            r = mid;
        else
            l = mid + 1;
    }
    if (r > 1e18)
        puts("-1");
    else
        printf("%lld\n", l);
}
int main()
{
    while (1)
        run();
    return 0;
}