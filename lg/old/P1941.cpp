#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn = 10000, maxm = 1000;
int k, n, m, ans, cnt, t[maxn + 5][maxm + 5];
bool yn;
int crt_x,crt_y;
pair<int, int> mv[maxn + 5];
struct Pipe
{
    int p, l, h;
} pi[maxn];
void init()
{
    cin >> n >> m >> k;
    F(i, 1, n)
    {
        cin >> mv[i].first >> mv[i].second; // x y
    }
    F(i, 1, k)
    {
        int &p = pi[i].p, &l = pi[i].l, &h = pi[i].h;
        cin >> p >> l >> h;

        F(i, 0, l)
        t[p][i] = 1;
        for (int i = m; i >= h; i--)
            t[p][i] = 1;
    }
}
void dp(int x, int y)
{
    int nx, ny;
    nx = x+mv[x].first;
    int maxt = (m-y)/mv[x].second;
    F(i,0,maxt){
        
    }
}
void st()
{
    F(i, 0, m - 1)
    {
        crt_x = 0;crt_y = i;
        F(i, 1, n)
        {

            dp(crt_x, crt_y);
        }
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    st();
    return 0;
}