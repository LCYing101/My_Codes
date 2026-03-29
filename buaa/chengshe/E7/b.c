#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll read()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f; // 别忘记标记的负数要乘进去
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
int compare(long long a, long long b) {
    return a - b;
}
void swap(ll *a,ll *b){
    ll tmp = *a;
    *a = *b;
    *b = tmp;
}
void stoogeSort(long long array[], int arraySize) {
    if (compare(array[0], array[arraySize - 1]) > 0) {
        swap(&array[0], &array[arraySize - 1]);              // TODO
    }
    if (arraySize >= 3) {
        int third = arraySize / 3;
        stoogeSort(array, arraySize - third);
        stoogeSort(array + third, arraySize - third);
        stoogeSort(array, arraySize - third);
    }
}
int n;
ll a[1050];
int main()
{
    n = read();
    F3(i,0,n-1) a[i] = read();
    stoogeSort(a,n);
    F3(i,0,n-1) write(a[i]),putchar(' ');
    putchar('\n');
    return 0;
}