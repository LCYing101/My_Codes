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
int b[40];
bool flag;
/* 定义全局变量 */
struct sta
{
    int s[(int)2e4 + 5], cnt = 0;
    int top() { return cnt != 0 ? s[cnt] : -1; }
    void pop() { cnt--; }
    void push(int i) { s[++cnt] = i; }
    bool empty() { return cnt == 0; }
    int size() { return cnt; }
    void clear() { cnt = 0; }
} z, o;
int query(int i, int j)
{
    cout << "? " << i << " " << j << endl
         << flush;
    int temp;
    cin >> temp;
    return temp;
}
void calc(int i)
{
    int cnt = 0;
    while (i > 0)
        b[++cnt] += i & 1, i >>= 1;
}
void solve()
{
    memset(b, 0, sizeof(b));
    int n, bit, ans = 0;
    cin >> n;
    if (n == -1)
    {
        flag = 1;
        return;
    }
    F(n)
    calc(i);
    bit = log(n) / log(2) + 1;
    sta z1, o1, z0, o0;
    z1.clear(), o1.clear(), z0.clear(), o0.clear();
    // 处理第一位
    F3(i, 1, n - 1)
    {
        int q = query(i, 1);
        if (q == -1)
        {
            flag = 1;
            return;
        }
        if (q)
            o1.push(i);
        else
            z1.push(i);
    }
    if (o1.size() != b[1])
        ans |= 1;
    F3(i, 2, bit) // 处理第i位
    {
        int x = 1 << (i - 1);
        if (i % 2)
        {
            // 上一次是0 这一次是1
            if (o0.size() == b[i - 1]) // 此位是0
            {
                o1.clear(), z1.clear();
                while (!z0.empty())
                {
                    int top = z0.top();
                    z0.pop();
                    int q = query(top, x);
                    if (q == -1)
                    {
                        flag = 1;
                        return;
                    }
                    if (q)
                        o1.push(i);
                    else
                        z1.push(i);
                }
            } // qn is 0 at i-1 bit
            else
            {
                o1.clear(), z1.clear();
                while (!o0.empty())
                {
                    int top = o0.top();
                    o0.pop();
                    int q = query(top, x);
                    if (q == -1)
                    {
                        flag = 1;
                        return;
                    }
                    if (q)
                        o1.push(i);
                    else
                        z1.push(i);
                }
            }
            b[i] = 0; // 从第1位到第i-1位都一样 则记录第i位是否为1
            F3(j, 1, n)
            {
                bool flag = 1;
                F3(k, 1, i - 1)
                {
                    int temp = 1 << (k - 1);
                    if (temp & ans != temp & j)
                    {
                        flag = 0;
                        break;
                    }
                }
                if (flag)
                    b[i] += (j >> (i - 1)) & 1;
            }
            if (o1.size() != b[i])
                ans |= x;
        }
        else
        // 这次是0 上次是1
        {
            if (o1.size() == b[i - 1])
            {
                o0.clear(), z0.clear();
                while (!z1.empty())
                {
                    int top = z1.top();
                    z1.pop();
                    int q = query(top, x);
                    if (q == -1)
                    {
                        flag = 1;
                        return;
                    }
                    if (q)
                        o0.push(top);
                    else
                        z0.push(top);
                }
            } // qn is 0 at i-1 bit
            else
            {
                o0.clear(), z0.clear();
                while (!o1.empty())
                {
                    int top = o1.top();
                    o1.pop();
                    int q = query(top, x);
                    if (q == -1)
                    {
                        flag = 1;
                        return;
                    }
                    if (q)
                        o0.push(top);
                    else
                        z0.push(top);
                }
            }
            b[i] = 0;
            F3(j, 1, n)
            {
                bool flag = 1;
                F3(k, 1, i - 1)
                {
                    int temp = 1 << (k - 1);
                    if (temp & ans != temp & j)
                    {
                        flag = 0;
                        break;
                    }
                }
                if (flag)
                    b[i] += (j >> (i - 1)) & 1;
            }
            if (o0.size() != b[i])
                ans |= x;
        }
        cout << "b[" << i<<"]=" << " " << b[i] << endl;
    }
    cout << "! " << ans << endl
         << flush;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt-- && !flag)
        solve();
    return 0;
}