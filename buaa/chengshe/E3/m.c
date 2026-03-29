#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int a1, b1, c1, d1, a2, b2, c2, d2;
int p_cnt, px[10], py[10];
int abs(int x)
{
    return x > 0 ? x : -x;
}
void init()
{
    p_cnt = 0;
    scanf("%d %d %d %d %d %d %d %d", &a1, &b1, &c1, &d1, &a2, &b2, &c2, &d2);
}
int _in2(int x1, int y1)
{
    if (x1 >= a2 && x1 <= c2 && y1 >= b2 && y1 <= d2)
        return 1;
    return 0;
}
int _in1(int x2, int y2)
{
    if (x2 >= a1 && x2 <= c1 && y2 >= b1 && y2 <= d1)
        return 1;
    return 0;
}
void check_in()
{
    if (_in2(a1, b1))
        px[++p_cnt] = a1, py[p_cnt] = b1;
    if (_in2(a1, d1))
        px[++p_cnt] = a1, py[p_cnt] = d1;
    if (_in2(c1, b1))
        px[++p_cnt] = c1, py[p_cnt] = b1;
    if (_in2(c1, d1))
        px[++p_cnt] = c1, py[p_cnt] = d1;
    if (_in1(a2, b2))
        px[++p_cnt] = a2, py[p_cnt] = b2;
    if (_in1(a2, d2))
        px[++p_cnt] = a2, py[p_cnt] = d2;
    if (_in1(c2, b2))
        px[++p_cnt] = c2, py[p_cnt] = b2;
    if (_in1(c2, d2))
        px[++p_cnt] = c2, py[p_cnt] = d2;
}
int no_in(int x, int y)
{
    if (p_cnt == 4)
        return 0;
    F3(i, 1, p_cnt)
    if (px[i] == x && py[i] == y)
        return 0;
    return 1;
}
void check_cross()
{
    if (a2 >= a1 && a2 <= c1 && b1 >= b2 && b1 <= d2 && no_in(a2, b1))
        px[++p_cnt] = a2, py[p_cnt] = b1;
    if (c2 >= a1 && c2 <= c1 && b1 >= b2 && b1 <= d2 && no_in(c2, b1))
        px[++p_cnt] = c2, py[p_cnt] = b1;
    if (a2 >= a1 && a2 <= c1 && d1 >= b2 && d1 <= d2 && no_in(a2, d1))
        px[++p_cnt] = a2, py[p_cnt] = d1;
    if (c2 >= a1 && c2 <= c1 && d1 >= b2 && d1 <= d2 && no_in(c2, d1))
        px[++p_cnt] = c2, py[p_cnt] = d1;
    if (a1 >= a2 && a1 <= c2 && b2 >= b1 && b2 <= d1 && no_in(a1, b2))
        px[++p_cnt] = a1, py[p_cnt] = b2;
    if (c1 >= a2 && c1 <= c2 && b2 >= b1 && b2 <= d1 && no_in(c1, b2))
        px[++p_cnt] = c1, py[p_cnt] = b2;
    if (a1 >= a2 && a1 <= c2 && d2 >= b1 && d2 <= d1 && no_in(a1, d2))
        px[++p_cnt] = a1, py[p_cnt] = d2;
    if (c1 >= a2 && c1 <= c2 && d2 >= b1 && d2 <= d1 && no_in(c1, d2))
        px[++p_cnt] = c1, py[p_cnt] = d2;
}
void solve()
{
    init();
    check_in();
    check_cross();
    // printf("p_cnt=%d\n", p_cnt);
    ll crs = 0, rx = 0, ry = 0, s1 = (d1 - b1) * (c1 - a1), s2 = (d2 - b2) * (c2 - a2);
    if (p_cnt < 4)
        crs = 0;
    else
    {
        F3(i, 2, 4)
        {
            if (px[i] - px[1] != 0)
                rx = abs(px[i] - px[1]);
            if (py[i] - py[1] != 0)
                ry = abs(py[i] - py[1]);
        }
        crs = rx * ry;
    }
    printf("%lld %lld\n", crs, s1 + s2 - crs);
}
int main()
{
    int tt;
    scanf("%d", &tt);
    while (tt--)
    {
        solve();
    }
    return 0;
}