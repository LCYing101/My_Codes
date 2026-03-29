#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn = 100005, maxm = 100005, maxx = 0x7f7f7f7f; // x<=10^9
int m, n, x0;
bool drv; // 0B 1A
long long h[maxn];
struct start
{
    int s, x;
} sx[maxm];
struct city
{
    int num;
    long long h; //-10^9 ~~ 10^9
} ct[maxn];
long long d(int i, int j) //
{
    return h[i] - h[j] >= 0 ? h[i] - h[j] : h[j] - h[i];
}
bool cmp(city &a, city &b)
{
    return a.h < b.h;
}
void init()
{
    cin >> n;
    F(i, 1, n)
    {
        cin >> ct[i].h; // 互不相同
        h[i] = ct[i].h;
        ct[i].num = i;
    }
    cin >> x0 >> m;
    F(i, 1, m)
    cin >> sx[i].s >> sx[i].x;
}
bool bound()
{
}
void question1()
{
    F(i, 1, n)
    { // 枚举每个城市,路程x0,求路程比最小
        long long xa=0, xb=0;
        int day = 1, crt_city = i;
        while (bound())
        {
            drv = day % 2;
            if (drv)
            { // A

                // 找到dmin2
                F(j, i + 1, n)
                { // 前面所有城市
                    long long dd = d(i, j), dmin = maxx, dmin2 = maxx;
                    dmin = min(dmin, dd);
                    // dmin2=min(dmin2,dd);
                    if (dd != dmin)
                        dmin2 = min(dmin2, dd);
                }
                ///////////
            }
            else
            { // B
            };
        }
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    sort(ct + 1, ct + 1 + n, cmp);
    question1();
    return 0;
}