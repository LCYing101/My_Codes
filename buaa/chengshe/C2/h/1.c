#include <stdio.h>
typedef long long ll;
ll h, p, q, n, sum, temp;
void solve()
{
    sum = 0;
    int flag = 0;
    for (int i = 1; i <= n; i++)
    {
        scanf("%lld", &temp);
        sum += temp;
        if (sum + h >= q && !flag)
        {
            printf("up\n");
            flag = 1;
        }
        else if (sum + h <= p && !flag)
        {
            printf("down\n");
            flag = 1;
        }
    }
    if (flag)
        return;
    if (sum > 0)
        printf("up\n");
    else if (sum < 0)
        printf("down\n");
    else
        printf("No\n");
}
int main()
{
    while (scanf("%lld%lld%lld%lld", &h, &p, &q, &n) != EOF)
        solve();
    return 0;
}