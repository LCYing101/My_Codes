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
typedef struct
{
    char name[25];
    int dis;
} Place;
Place place[55];
typedef struct
{
    char id[10];
    int dis;
} Car;
Car car[55];
int cmp(const void *a, const void *b)
{
    Car *ca = (Car *)a, *cb = (Car *)b;
    return ca->dis < cb->dis ? 1 : -1;
}
void solve()
{
    int n = qread();
    F(n)
    {
        scanf("%s %d", place[i].name, &place[i].dis);
    }
    int car_cnt = qread();
    char temp[25];
    F(car_cnt)
    {
        scanf("%s", car[i].id);
        scanf("%s", temp);
        int dy_id = -1;
        F3(j, 1, n)
        {
            if (!strcmp(temp, place[j].name))
            {
                dy_id = j;
                break;
            }
        }
        car[i].dis = place[dy_id].dis;
    }
    // 
    int push_cnt = 0;
    Car sta_a[50], sta_b[50];
    int acnt = 0, bcnt = 0;
    // b中1是栈顶
    rof(i,car_cnt,1)
    {
        sta_b[++bcnt] = car[i];
    }
    while (bcnt)
    {
        // 从sta_b中找到最近最远车厢
        int _max = -1, m_id = 0;
        rof(i, bcnt, 1)
        {
            if (sta_b[i].dis > _max)
                _max = sta_b[i].dis, m_id = i;
        }
        sta_a[++acnt] = sta_b[m_id];
        // m_id ~ bcnt
        if (m_id == bcnt)
        {
            bcnt--;
            push_cnt++;
        }
        else
        {
            push_cnt += bcnt - m_id + 2;
            F3(i, m_id, bcnt - 1)
            sta_b[i] = sta_b[i + 1];
            bcnt--;
        }
    }
    F3(i, 1, acnt)
    printf("%s ", sta_a[i].id);
    endl;
    write(push_cnt);
    endl;
}
int main()
{
    solve();
    return 0;
}