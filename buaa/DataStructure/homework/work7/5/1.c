#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353 #define INF 2147483647 #define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
#define midl putchar(' ')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll qread()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
void write(ll x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
// 定义全局变量
int cmp_cnt = 0;
int a[105], c[105];
//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
// heap
void swap(int *a, int *b) //
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
// 小根堆 private:
int h[1000], h_cnt;
void heap_up(int k)
{
    while (k > 1)
    {
        int fa = k / 2;
        cmp_cnt++;
        if (h[k] < h[fa])
        {
            swap(&h[k], &h[fa]);
            k = fa;
        }
        else
            break;
    }
}
void heap_down(int k)
{
    while (k * 2 <= h_cnt)
    {
        int t = k * 2;
        if (t + 1 <= h_cnt && h[t + 1] > h[t])
            t++; // 优先换小的子节点
        cmp_cnt++;
        if (h[t] <= h[k])
            break; // 无需下滤了
        swap(&h[k], &h[t]);
        k = t;
    }
}
// public:
void heap_push(int data) // 进函数构造的
{
    h[++h_cnt] = data;
    heap_up(h_cnt);
}
int heap_top() { return h[1]; }
void heap_pop() // pop
{
    h[1] = h[h_cnt--];
    heap_down(1);
}
// heap --end
// merge_sort
void msort(int l, int r) // 归并排序 nlogn
{
    if (l == r)
        return;
    int mid = (l + r) >> 1, i, j, k;
    i = k = l, j = mid + 1;
    // 分治
    msort(l, mid), msort(mid + 1, r);
    // 双指针
    while (i <= mid && j <= r)
    {
        cmp_cnt++;
        if (a[i] <= a[j])
            c[k++] = a[i++];
        else
            c[k++] = a[j++]; // ans+=mid-i+1 //统计逆序对数
    }
    while (i <= mid)
        c[k++] = a[i++];
    while (j <= r)
        c[k++] = a[j++];
    // 更新原数组
    for (int i = l; i <= r; i++)
        a[i] = c[i];
}
// merge_sort --end
// quick_sort
void quickSort(int k[], int left, int right)
{
    int i, last;
    if (left < right)
    {
        last = left;
        for (i = left + 1; i <= right; i++)
        {
            cmp_cnt++;
            if (k[i] < k[left])
                swap(&k[++last], &k[i]);
        }
        swap(&k[left], &k[last]);
        quickSort(k, left, last - 1);
        quickSort(k, last + 1, right);
    }
}
// quick_sort --end
void solve()
{
    int n = qread(), way = qread();
    F(n)
    a[i] = qread();
    if (way == 1)
    {
        //
        F3(i, 1, n - 1)
        {
            // i ~ n
            int _min = a[i], min_pos = i;
            F3(j, i + 1, n)
            {
                cmp_cnt++;
                if (a[j] < _min)
                    _min = a[j], min_pos = j;
            }
            int tmp = a[i];
            a[i] = a[min_pos];
            a[min_pos] = tmp;
        }
        F(n)
        printf("%d ", a[i]);
        endl, write(cmp_cnt), endl;
    }
    else if (way == 2)
    {
        F3(i, 1, n)
        {
            bool flag = 0;
            // 1 ~ n-i+1
            F3(j, 1, n - i)
            {
                cmp_cnt++;
                if (a[j] > a[j + 1])
                {
                    flag = 1;
                    int tmp = a[j];
                    a[j] = a[j + 1];
                    a[j + 1] = tmp;
                }
            }
            if (!flag)
                break;
        }
        F(n)
        printf("%d ", a[i]);
        endl, write(cmp_cnt), endl;
    }
    else if (way == 3)
    {
        F(n) h[i] = a[i];
        h_cnt = n;
        for (int i = n / 2; i >= 1; i--)
        {
            heap_down(i);
        }
        for (int i = n; i > 1; i--)
        {
            // 交换堆顶与当前末尾
            int temp = h[1];
            h[1] = h[i];
            h[i] = temp;

            // 调整剩余的 i-1 个元素
            h_cnt--;
            heap_down(1);
        }
        F(n)
        printf("%d ", h[i]);
        endl, write(cmp_cnt), endl;
    }
    else if (way == 4)
    {
        msort(1, n);
        F(n)
        printf("%d ", a[i]);
        endl, write(cmp_cnt), endl;
    }
    else if (way == 5)
    {
        quickSort(a, 1, n);
        F(n)
        printf("%d ", a[i]);
        endl, write(cmp_cnt), endl;
    }
}
int main()
{
    solve();
    return 0;
}