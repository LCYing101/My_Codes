#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////
const int maxn = 2e5 + 5;
int a[maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    bool odd = 0, even = 0;
    cin >> n;
    F(n)
    {
        cin >> a[i];
        if (a[i] % 2)
            odd = 1;
        else
            even = 1;
    }
    if (!(odd && even))
    {
        F(n) cout << a[i] << " ";
        cout << endl;
        return ;
    }
    else {
        sort(a+1,a+n+1);
        F(n) cout << a[i] << " ";
        cout << endl;
        return;
    }
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}