#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

// inline int read()
// {
//     int x=0,f=1;
//     char ch=getchar();
//     while(ch<'0'||ch>'9')
//     {
//         if(ch=='-')
//             f=-1;
//         ch=getchar();
//     }
//     while(ch>='0' && ch<='9')
//         x=x*10+ch-'0',ch=getchar();
//     return x*f;
// }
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
int n, a[(int)1e5 + 5], pos[15], _max = -1;
void init()
{
    F3(i, 0, 9)
    pos[i] = -1;
    scanf("%d",&n);
    F(n)
    scanf("%d",&a[i]);
}
int main()
{
    int flag=0;
    init();
    _max = a[n];
    for (int i = n; i >= 1; i--)
    {
        if (a[i] < _max)
        {
            int t = a[i] + 1, temp;
            while (pos[t] == -1)
                t++;
            temp = a[i];
            a[i] = a[pos[t]];
            a[pos[t]] = temp;
            F3(j,1,i) printf("%d ",a[j]);
            for(int j=n;j>=i+1;j--) printf("%d ",a[j]);
            // quick_sort(a, i + 1, n);
            flag=1;
            break;
        }
        if (a[i] > _max)
            _max = a[i];
        if (pos[a[i]] == -1)
            pos[a[i]] = i;
    }
    if(!flag)
    F(n)
    printf("%d ", a[i]);
    return 0;
}