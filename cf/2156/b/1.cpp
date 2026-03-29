#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define INF 2147483647
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 2e5 + 5;
bool is_a[25];
/* 定义全局变量 */
void solve()
{
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    bool all_a = 1;
    F3(i, 0, n - 1)
    {
        is_a[i + 1] = (s[i] == 'A' ? 1 : 0);
        if (s[i] == 'B')
            all_a = 0;
    }
    int a;
    F(q)
    {
        cin >> a;
        if (all_a)
        {
            cout << a << endl;
            continue;
        }
        else
        {
            int cnt = 0,r = 1;
            while(a!=0){
                if(is_a[r]) a--;
                else a/=2;
                if(++r == n+1) r = 1;
                cnt++;
            }
            cout << cnt << endl;
        }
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