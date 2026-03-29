#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n, m, t = 1, a[(int)1e5 + 5];
ll pre[(int)1e5 + 5], ha[(int)1e5 + 5];
void quick_sort(int *a, int low, int high)
{
    int i = low;    // 起始位置
    int j = high;   // 结束位置
    int key = a[i]; // 基准值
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
void init()
{
    scanf("%d%d", &n, &m);
    F(n)
    {
        scanf("%d", &a[i]);
        pre[a[i]]++;
    }
    quick_sort(a, 1, n);
    ha[1] = 1, a[1] = 1;
    F3(i, 2, n)
    if (a[i] > ha[t])
        ha[++t] = a[i], a[i] = t;
    else
        a[i] = t;
    F(t)
    pre[i] += pre[i - 1];
}
int bs(int l, int r, int key)
{ // 从左到右找第一个映射i 使得ha[l]>key
    int mid;
    while (l < r)
    {
        mid = (l + r) >> 1;
        if (ha[mid] < key)
            l = mid + 1;
        else
            r = mid;
    }
    return l;
}
int main()
{
    init();
    // F(t)
    // printf("ha[%d]=%d\n", i, ha[i]);
    // F(t)
    // printf("pre[%d]=%d\n", i, pre[i]);
    F(m)
    {
        int q, p, tp, tq;
        scanf("%d%d", &q, &p);
        tp = bs(1, t, p), tq = bs(1, t, q-1);
        while (ha[tp] > p && tp > 0)
            tp--;
        while (ha[tq] >= q && tq > 0)
            tq--;
        // printf("bs=%d bs=%d\n", tp, tq);
        printf("%lld\n", pre[tp] - pre[tq]);
    }
    return 0;
}