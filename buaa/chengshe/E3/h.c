#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int y, mon, d, h, min;
int month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
void r_year(){
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
        month[2] = 29;
    else
        month[2] = 28;
}
void solve()
{
    scanf("%d.%d.%d %d:%d", &y, &mon, &d, &h, &min);
    h += min / 60, min %= 60;
    d += h / 24, h %= 24;
    while(mon>12) mon-=12,y++;
    r_year();
    while (d > month[mon])
    {
        d -= month[mon++];
        while(mon>12) mon-=12,y++;
        r_year();
    }
    printf("%d.%02d.%02d %02d:%02d\n", y, mon, d, h, min);
}
int main()
{
    int n;
    scanf("%d", &n);
    while (n--)
    {
        solve();
    }
    return 0;
}