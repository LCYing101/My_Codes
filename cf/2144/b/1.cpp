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
int tt, n, p[maxn];
bool flag[maxn], ex[maxn];
/* 定义全局变量 */

int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        memset(p, 0, sizeof(p));
        memset(flag, 0, sizeof(flag));
        memset(ex, 0, sizeof(ex));
        cin >> n;
        F(n)
        {
            cin >> p[i];
            ex[p[i]] = 1;
            if (p[i] != 0 && p[i] != i)
                if (p[i] > i)
                    F3(j, i, p[i])
            flag[j] = 1;
            else F3(j, p[i], i)
                flag[j] = 1;
        }
        int ans = 0;
        int l, r;
        bool wow = 0;
        F(n)
        if (p[i] == 0)
        {
            l = i;
            break;
        }
        else if (i == n)
            wow = 1;
        if (wow)
        {
            F(n)
            if (flag[i])
                ans++;
            cout << ans << endl;
            continue;
        }
        for (int i = n; i >= 1; i--)
            if (p[i] == 0)
            {
                r = i;
                break;
            }
        int ql = l, qr = r;
        F(n)
        if (!ex[i])
        {
            ql = i;
            break;
        }
        for (int i = n; i >= 1; i--)
            if (!ex[i])
            {
                qr = i;
                break;
            }

        if (ql < r)
            F3(i, ql, r)
        flag[i] = 1;
        else if (ql > r)
            F3(i, r, ql)
                flag[i] = 1;

        if (l < qr)
            F3(i, l, qr)
        flag[i] = 1;
        else if (l > qr)
            F3(i, qr, l)
                flag[i] = 1;
        F(n)
        if (flag[i])
            ans++;
        cout << ans << endl;
    }
    return 0;
}