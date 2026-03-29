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
bool s[100];
/* 定义全局变量 */
void solve()
{
    int a, b, cnt = 0, za, zb, num = 0;
    cin >> za >> zb;
    a = za, b = zb;
    // int temp = a;
    if (__builtin_clz(za) > __builtin_clz(zb))
    {
        cout << "-1\n";
        return;
    }
    else if (a == b)
    {
        cout << "0\n";
        return;
    }
    while (a > 0 || b > 0)
    {
        s[cnt++] = (a ^ b) % 2;
        if ((a ^ b) % 2)
            num++;
        a >>= 1;
        b >>= 1;
    }
    cout << num << endl;
    F3(i, 0, cnt - 1)
    {
        if (s[i])
        {
            cout << (1 << i) << " ";
            // temp ^= 1 << i;
        }
    }
    // if(temp == zb) cout<<"correct" ;
    cout << endl;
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