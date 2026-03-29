#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn = 1005, maxm = 10005;
int n, m, k;
int d[maxn];
struct visit
{
    int t, a, b;
} vis[maxm];
void init()
{
    cin >> n >> m >> k;
    F(i, 1, n - 1)
    cin >> d[i];
    F(i, 1, m)
    {
        cin >> vis[i].t >> vis[i].a >> vis[i].b;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    
    return 0;
}