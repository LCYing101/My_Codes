#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll a[200005], b[200005];
int n;
void quick_sort(ll *a, int low, int high)
{
    int i = low;   // 起始位置
    int j = high;  // 结束位置
    ll key = a[i]; // 基准值
    while (i < j)
    {
        while (i < j && a[j] >= key) j--;
        a[i] = a[j];
        while (i < j && a[i] <= key)i++;
        a[j] = a[i];
    }
    a[i] = key;
    if (i - 1 > low)
        quick_sort(a, low, i - 1); // 递归左侧部分
    if (i + 1 < high)
        quick_sort(a, i + 1, high); // 递归右侧部分 
    return;
}
void solve()
{
    if (n % 2 == 0)
    {
        ll ans = 0;
        quick_sort(a, 1, n);
        for (int i = 1; i <= n - 1; i += 2)
        {
            ans += a[i + 1] - a[i];
        }
        printf("%lld\n", ans);
    }
    else
    {
        ll ans, temp = 0;
        quick_sort(a, 1, n);
        // printf("%d",b[1]);
        // for(int i=1;i<=n;i++) printf("a[%d]=%lld ",i,a[i]);
        for (int i = 2; i <= n - 1; i += 2)
            temp += a[i + 1] - a[i];
        temp += b[1];
        ans = temp;
        for (int i = 2; i <= n; i++)
        {
            if (i % 2 == 0)
            {
                temp -= b[i - 1];
                temp -= a[i + 1] - a[i];
                temp += b[i];
                temp += a[i + 1] - a[i - 1];
            }
            else
            {
                temp -= b[i - 1];
                temp -= a[i] - a[i - 2];
                temp += b[i];
                temp += a[i - 1] - a[i - 2];
            }
            if (temp < ans)
                ans = temp;
            // printf("temp=%lld\n",temp);
        }
        printf("%lld\n", ans);
    }
}
int main()
{
    scanf("%d", &n);
    F(n) { scanf("%lld", &a[i]); }
    F(n) { scanf("%lld", &b[i]); }
    solve();
    return 0;
}