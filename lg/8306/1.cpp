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
const int maxn = 3e6 + 5;
/* 定义全局变量 */
struct TRIE
{
    int trie[maxn][63];
    int cnt[maxn];    // 以该节点结束的字符串数量（即有多少sj的前缀对应这个节点）
    int node_cnt = 1; // 节点从1开始，0是根
    int turn(char ch)
    {
        if (ch >= '0' && ch <= '9')
            return ch - '0';
        if (ch >= 'a' && ch <= 'z')
            return ch - 'a' + 10; // 10 35
        return ch - 'A' + 36;     // 36~61
    }
    void insert(const string &s)
    {
        int p = 0;
        for (char ch : s)
        {
            int c = turn(ch);
            if (trie[p][c] == 0)
            {
                trie[p][c] = node_cnt++;
            }
            p = trie[p][c];
            cnt[p]++; // 每经过一个前缀，都计数，因为这个前缀对应一个sj的开头部分
        }
    }
    int query(const string &t)
    {
        int p = 0;
        for (char ch : t)
        {
            int c = turn(ch);
            if (trie[p][c] == 0)
            {
                return 0; // 路径不存在，无匹配
            }
            p = trie[p][c];
        }
        return cnt[p];
    }
    void init()
    {
        memset(trie, 0, sizeof(int) * 63 * (node_cnt + 1));
        memset(cnt, 0, sizeof(int) * (node_cnt + 1));
        node_cnt = 1;
    }
} trie;
void solve()
{
    int n, q;
    cin >> n >> q;
    string ch;
    F(n)
    {
        cin >> ch;
        trie.insert(ch);
    }
    F(q)
    {
        cin >> ch;
        cout << trie.query(ch) << endl;
    }
    trie.init();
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