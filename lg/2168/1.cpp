#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
struct Node
{
    int w, h;
    Node() { h = 0, w = 0; }
    Node(int _w, int _h) : w(_w), h(_h) {}
    bool operator<(const Node &a) const { return a.w == w ? h > a.h : w > a.w; }
};
void solve()
{
    int n, k;
    cin >> n >> k;
    int ans = 0;
    priority_queue<Node> q;
    int tmp;
    F(n)
    {
        cin >> tmp;
        q.push(Node(tmp, 1));
    }

    tmp = ((k - 1) - (n - 1) % (k - 1)) % (k - 1);
    F(tmp)
    q.push(Node(0, 1));

    while (q.size() >= k)
    {
        int w_sum = 0, h_max = -1;
        F(k)
        {
            Node t = q.top();
            q.pop();
            w_sum += t.w;
            h_max = max(h_max, t.h);
        }
        ans += w_sum;
        q.push(Node(w_sum, h_max + 1));
    }
    cout << ans << endl
         << q.top().h - 1 << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();
    return 0;
}