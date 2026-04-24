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
int S, T;
int pre[65536], his_move[65536];
void solve()
{
    char ch;
    F3(i, 0, 15)
    {
        cin >> ch;
        if (ch == '1')
            S |= (ch - '0') << i;
    }
    F3(i, 0, 15)
    {
        cin >> ch;
        if (ch == '1')
            T |= (ch - '0') << i;
    }
    if (S == T)
    {
        cout << 0 << endl;
        return;
    }
    F3(i, 0, 65535)
    pre[i] = -1; // -1代表未访问过

    queue<int> q;
    q.push(S);
    pre[S] = S;
    // BFS 使得在访问每一种状态的时候都是最优的 不会存在先到步数劣的情况
    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        if (u == T)
            break;
        // 遍历u中的16个点 访问一步到达的情况
        F3(r, 0, 3)
        {
            F3(idx, 0, 3)
            {
                int i = 4 * r + idx; // 二进制数中的下标
                int bit_i = (u >> i) & 1;
                bool flag = 0;
                // 与右边交换
                if (idx + 1 < 4)
                {
                    int j = i + 1;
                    int bit_j = (u >> j) & 1;
                    if (bit_i != bit_j) // 可交换
                    {
                        int v = u ^ (1 << i) ^ (1 << j);
                        if (pre[v] == -1) // 且之前未访问过
                        {
                            pre[v] = u;
                            his_move[v] = (r + 1) * 1000 + (idx + 1) * 100 + (r + 1) * 10 + idx + 2;
                            q.push(v);
                            if (v == T)
                                flag = 1;
                        }
                    }
                }
                // 与下边交换
                if (!flag && r + 1 < 4)
                {
                    int j = i + 4;
                    int bit_j = (u >> j) & 1;
                    if (bit_i != bit_j)
                    {
                        int v = u ^ (1 << i) ^ (1 << j);
                        if (pre[v] == -1)
                        {
                            pre[v] = u;
                            his_move[v] = (r + 1) * 1000 + (idx + 1) * 100 + (r + 2) * 10 + idx + 1;
                            q.push(v);
                            if (v == T)
                                flag = 1;
                        }
                    }
                }
                if (flag)
                    break;
            }
        }
    }

    VI path;
    int curr = T;
    while (curr != S)
    {
        path.push_back(his_move[curr]);
        curr = pre[curr];
    }

    cout << path.size() << endl;
    rof(i, path.size() - 1, 0)
            cout
        << path[i] << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}