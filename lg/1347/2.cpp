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
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
int n, m;
/* 定义全局变量 */
int turn(char ch)
{
    return ch - 'A';
}
char deturn(int i)
{
    return i + 'A';
}
int toposort(vector<vector<int>> &a, vector<int> &in, int k)
{
    // 0 矛盾 1 确定 -1 不确定
    vector<vector<int>> b(a);
    queue<int> q;
    vector<int> ans, in2(in);
    bool flag = 1;
    F3(i, 0, n - 1)
    if (!in[i])
        q.emplace(i), ans.emplace_back(i);
    if (q.size() > 1)
        flag = 0;
    while (!q.empty())
    {
        int top = q.front();
        q.pop();
        while (!b[top].empty())
        {
            int s = b[top].back();
            b[top].pop_back();
            in2[s]--;
            if (!in2[s])
                q.emplace(s), ans.emplace_back(s);
        }
        if (q.size() > 1)
            flag = 0;
    }
    F3(i, 0, n - 1)
    {
        if (ans.size() < n)
        { // 存在没去掉的点 有环
            printf("Inconsistency found after %lld relations.\n", k);
            return 0;
        }
    }
    return flag ? 1 : -1;
}
void solve()
{
    vector<vector<int>> a(n);
    vector<int> in(n, 0);
    string s;
    int x;
    F(m)
    {
        cin >> s;
        if (s[0] == s[2])
        {
            printf("Inconsistency found after %lld relations.\n", i);
        }
        a[turn(s[0])].emplace_back(turn(s[2]));
        in[s[2]]++;
        int sta = toposort(a, in, i);
        if (sta == 0)
            return;
        else if (sta == 1)
        {
            x = i;
            break;
        }
        else if (i == m)
            x = m;
    }

    bool flag = 1;
    queue<int> q;
    vector<int> ans;
    F3(i, 0, n - 1)
    if (!in[i])
    {
        q.emplace(i), ans.emplace_back(i);
    }
    if (q.size() > 1)
        flag = 0;
    while (!q.empty())
    {
        int top = q.front();
        q.pop();
        while (!a[top].empty())
        {
            int s = a[top].back();
            in[s]--;
            if (!in[s])
                q.emplace(s), ans.emplace_back(s);
            a[top].pop_back();
        }
        if (q.size() > 1)
            flag = 0;
    }
    if (!flag)
        cout << "Sorted sequence cannot be determined." << endl;
    else
    {
        printf("Sorted sequence determined after %lld relations: ", x);
        for (auto i : ans)
            cout << deturn(i);
        cout << endl;
    }
}

signed main(int argc, char **argv)
{
    cin >> n >> m;
    solve();
    return 0;
}