#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 2e5 + 5;
ll n, a_pos[maxn], b_pos[maxn];
string s;
/* 定义全局变量 */
void solve()
{
    ll a_cnt = 0, b_cnt = 0, ans;
    cin >> n >> s;
    if (n <= 2)
    {
        cout << 0 << endl;
        return;
    }
    for (ll i = 0; i < s.size(); i++)
    {
        if (s[i] == 'a')
        {
            a_cnt++;
            a_pos[a_cnt] = i;
        }
        else
        {
            b_cnt++;
            b_pos[b_cnt] = i;
        }
    }
    if (a_cnt == 1 || b_cnt == 1)
    {
        cout << 0 << endl;
        return;
    }
    // case a
    ll temp = 0;
    if (a_cnt % 2)
    {
        for (ll i = 1; i < (a_cnt + 1) / 2; i++)
        {
            temp += a_pos[(a_cnt + 1) / 2] - a_pos[i] - i;
        }
        for (ll i = a_cnt; i > (a_cnt + 1) / 2; i--)
        {
            temp += a_pos[i] - a_pos[(a_cnt + 1) / 2] - (a_cnt - i + 1);
        }
    }
    else
    {
        for (ll i = 1; i < (a_cnt) / 2; i++)
        {
            temp += a_pos[(a_cnt) / 2] - a_pos[i] - i;
        }
        for (ll i = a_cnt; i > (a_cnt) / 2; i--)
        {
            temp += a_pos[i] - a_pos[(a_cnt) / 2] - (a_cnt - i + 1);
        }
    }
    ans = temp;
    // case b
    temp = 0;
    if (b_cnt % 2)
    {
        for (ll i = 1; i < (b_cnt + 1) / 2; i++)
        {
            temp += b_pos[(b_cnt + 1) / 2] - b_pos[i] - i;
        }
        for (ll i = b_cnt; i > (b_cnt + 1) / 2; i--)
        {
            temp += b_pos[i] - b_pos[(b_cnt + 1) / 2] - (b_cnt - i + 1);
        }
    }
    else
    {
        for (ll i = 1; i < (b_cnt) / 2; i++)
        {
            temp += b_pos[(b_cnt) / 2] - b_pos[i] - i;
        }
        for (ll i = b_cnt; i > (b_cnt) / 2; i--)
        {
            temp += b_pos[i] - b_pos[(b_cnt) / 2] - (b_cnt - i + 1);
        }
    }
    ans = min(temp, ans);
    cout << ans << endl;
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