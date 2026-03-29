#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
void quick_sort(ll *a, int low, int high)
{
    int i = low;   // 起始位置
    int j = high;  // 结束位置
    ll key = a[i]; // 基准值
    while (i < j)
    {
        while (i < j && a[j] >= key)
            j--;
        a[i] = a[j];
        while (i < j && a[i] <= key)
            i++;
        a[j] = a[i];
    }
    a[i] = key;
    if (i - 1 > low)
        quick_sort(a, low, i - 1); // 递归左侧部分
    if (i + 1 < high)
        quick_sort(a, i + 1, high); // 递归右侧部分
    return;
}
ll quick_power(int base, int power)
{
    ll result = 1;
    while (power > 0)
    {
        if (power & 1)
            result *= base;
        base *= base;
        power >>= 1;
    }
    return result;
}

int main()
{
    int n, a[110][110];
    scanf("%d", &n);
    F3(i, 1, n)
    F3(j, 1, n)
    scanf("%d", &a[i][j]);
    F3(j, 1, n)
    {
        F3(i, 1, n)
        printf("%d ", a[i][j]);
        printf("\n");
    }
    return 0;
}