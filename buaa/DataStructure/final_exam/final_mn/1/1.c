#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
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

//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
typedef struct cai
{
    char name[10];
    int cnt;
    int pri;
} cai;
cai list[500];
int cnt = 0;
int cmp(const void *a,const void *b)
{
    cai *aa =(cai *)a,*bb = (cai *)b;
    if(aa->cnt * aa->pri != bb->cnt * bb->pri)
    return aa->cnt * aa->pri < bb->cnt * bb->pri ? -1 : 1;
    return aa->cnt < bb->cnt ? -1 : 1;
}
void solve()
{
    int n = qread();
    int table, num, pri;
    char id[10];
    F(n)
    {
        scanf("%d %s %d %d", &table, id, &num, &pri);
        bool find = 0;
        F3(i, 1, cnt)
        {
            if (!strcmp(list[i].name, id))
            {
                list[i].cnt += num;
                find = 1;
                break;
            }
        }
        if (find)
            continue;
        else
            list[++cnt].cnt = num, list[cnt].pri = pri, strcpy(list[cnt].name, id);
    }
    qsort(list+1,cnt,sizeof(cai),cmp);
    int sum = 0;
    F3(i,1,cnt)
    {
        printf("%s %d %d\n",list[i].name,list[i].cnt,list[i].cnt * list[i].pri);
        sum += list[i].cnt * list[i].pri;
    }
    write(sum),endl;
}
int main()
{
    solve();
    return 0;
}