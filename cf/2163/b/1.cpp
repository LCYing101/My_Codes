#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9

///////////////////////
const int maxn = 2e5 + 5;
int p[maxn], n;
string x;
/* 定义全局变量 */
bool check()
{ // 是否为全0串
    F3(i, 0, n - 1)
    if (x[i] != '0')
        return 0;
    return 1;
}
void update(int l, int r)
{
    int _max = max(p[l], p[r]), _min = min(p[l], p[r]);
    F3(i, l + 1, r - 1)
    if (p[i] > _min && p[i] < _max)
        x[i] = '0';
}
void solve()
{
    cin >> n;
    int M,m;
    F3(i, 0, n - 1){
    cin >> p[i];
    if(p[i] == 1) m = i;
    if(p[i] == n) M = i;
    }
    cin >> x;
    update(0,M),update(0,m),update(min(M,m),max(M,m)),update(m,n-1),update(M,n-1);
    if (check())
    {
        cout << "5" << endl;
        cout << 0+1 << ' ' << M+1 << endl;
        cout << 0+1 << ' ' << m+1 << endl;
        cout << min(M,m)+1 << ' ' << max(M,m)+1 << endl;
        cout << m+1 << ' ' << n << endl;
        cout << M+1 << ' ' << n << endl;
        return;
    }
    else{
        cout << -1 << endl;
        return ;
    }
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}