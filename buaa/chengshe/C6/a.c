#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n;
int cmp(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}
int main()
{
    double a[2005];
    scanf("%d", &n);
    F(n)
    scanf("%lf", &a[i]);
    // qsort(a+1,n,sizeof(double),cmp);
    F3(i, 1, n)
    {
        F3(j, i, n - 1)
        {
            double temp;
            if (a[j] > a[j + 1]){
                temp = a[j]; a[j] = a[j + 1]; a[j + 1] = temp;
            }
        }
        // if(flag) break;
    }
    F(n)
    printf("%.4lf ", a[i]);
    printf("\n");
    return 0;
}