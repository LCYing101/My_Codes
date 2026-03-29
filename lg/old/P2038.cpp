#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn = 20;
int n, d, t[130][130];
long long ans[130][130], _max;
struct cross
{
    int x, y, k;
} c[maxn + 5];
void init()
{
    cin >> d >> n;
    F(i, 1, n)
    {
        cin >> c[i].x >> c[i].y >> c[i].k;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(i, 0, 128)
    {
        F(j, 0, 128)
        {
            F(k, 1, n)
            {
                if (c[k].x <= i + d && c[k].x >= i - d && c[k].y <= j + d && c[k].y >= j - d)
                {
                    ans[i][j] += c[k].k;
                }
            }
            _max = max(ans[i][j], _max);
        }
    }
    int cnt = 0;
    F(i, 0, 128)
    F(j, 0, 128)
    {
        if (ans[i][j] == _max)
            cnt++;
    }
    cout << cnt << " " << _max << endl;
    return 0;
}