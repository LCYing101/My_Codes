#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define maxn (int)2e5 + 5
typedef long long ll;
int n, m, cnt = 0, pos[maxn];
char td[maxn];
int main()
{
    scanf("%d\n", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%c ", &td[i]);
        if (td[i] == '1')
        {
            cnt++;
            pos[cnt] = i;
        }
    }
    scanf("%d", &m);
    // printf("m=%d\n",m);
    F(m)
    {
        int k;
        scanf("%d", &k);
        if (k > cnt)
        {
            printf("No Way!\n");
            continue;
        }
        else printf("%d\n",pos[cnt-k+1]);
    }
    return 0;
}