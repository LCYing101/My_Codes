#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
// #define abs(s) (s > 0 ? s : -s)
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n, a[10005], c[10005];
double q;
void msort(int b, int e) // 归并排序
{
    if (b == e)
        return;
    int mid = (b + e) / 2, i = b, j = mid + 1, k = b;
    msort(b, mid), msort(mid + 1, e);
    while (i <= mid && j <= e)
        if (a[i] <= a[j])
            c[k++] = a[i++];
        else
            c[k++] = a[j++]; // 统计答案
    while (i <= mid)
        c[k++] = a[i++];
    while (j <= e)
        c[k++] = a[j++];
    for (int l = b; l <= e; l++)
        a[l] = c[l];
}
int is_int(double a)
{
    return fabs(a - (int)(a+eps)) <= eps;
}
int main()
{
    scanf("%d %lf", &n, &q);
    F(n)
    scanf("%d", &a[i]);
    msort(1, n);
    // F(n) printf("%d ",a[i]);
    // printf("\n");
    // double ans;
    // printf("%d\n",is_int((n*q)));
    int index = (double)((double)(n) * q +eps);
    if (is_int((double)n * q))
    {
        if((a[index] + a[index + 1])%2){
            printf("%d.5\n",(a[index]+a[index+1])/2);
        }
        else printf("%d.0\n",(a[index] + a[index + 1])/2);
    }
    else
    printf("%d.0\n", a[index+1]);
    return 0;
}