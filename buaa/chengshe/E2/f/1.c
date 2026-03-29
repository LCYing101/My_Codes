#include <stdio.h>
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n, q;
ll d[100005];

int main()
{
    scanf("%d", &n);
    d[1] = 0;
    for (int i = 2; i <= n; i++)
    {
        scanf("%lld", &d[i]);
        d[i] += d[i - 1];
    }
    scanf("%d", &q);
    F(q)
    {
        int s, t;
        scanf("%d%d", &s, &t); // d[s+1] d[t] (t-s-1)*190
        printf("%lld\n",d[t]-d[s]+(t-s)*190);
    }
    return 0;
}