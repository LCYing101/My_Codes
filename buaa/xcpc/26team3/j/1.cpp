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

void solve()
{
    int n;
    cin >> n;
    VI x(n + 1), a(n + 1);
    F(n) cin >> x[i] >> a[i];
    if (n == 1)
    {
        cout << 0 << ' ' << 0 << endl;
        return;
    }
    
    VI diff;
    F3(i, 1, n) {
        F3(j, i + 1, n) {
            if (a[i] != a[j]) {
                diff.emplace_back(abs(x[i] - x[j]));
            }
        }
    }
    sort(diff.begin(), diff.end());
    diff.erase(unique(diff.begin(), diff.end()), diff.end());

    VI yue;
    for (auto &num : diff)
    {
        for (int i = 1; i * i <= num; i++)
        {
            if (num % i == 0) {
                yue.emplace_back(i);
                yue.emplace_back(num / i);
            }
        }
    }
    sort(yue.begin(), yue.end());
    yue.erase(unique(yue.begin(), yue.end()), yue.end());
    VI ans = yue;

    VI ans2;
    F3(t, 1, n)
    {
        if (binary_search(ans.begin(), ans.end(), t))
        {
            continue;
        }

        map<int, int> mod_color;
        bool valid = true;

        F3(i, 1, n)
        {
            int rem = (x[i] % t + t) % t;
            if (mod_color.count(rem) && mod_color[rem] != a[i])
            {
                valid = false;
                break;
            }
            else
            {
                mod_color[rem] = a[i];
            }
        }

        if (!valid)
        {
            ans2.push_back(t);
            continue;
        }

        if (mod_color.size() == t)
        {
            vector<int> C(t);
            for (int i = 0; i < t; i++)
            {
                C[i] = mod_color[i];
            }

            int min_period = t;
            // 寻找序列 C 的最小周期
            for (int p = 1; p < t; p++)
            {
                if (t % p == 0)
                {
                    bool ok = true;
                    for (int i = 0; i < t - p; i++)
                    {
                        if (C[i] != C[i + p])
                        {
                            ok = false;
                            break;
                        }
                    }
                    if (ok)
                    {
                        min_period = p;
                        break;
                    }
                }
            }

            // 如果固定序列的最小周期严格小于 t，则 t 不可能是图案的“最小”周期
            if (min_period < t)
            {
                ans2.push_back(t);
            }
        }
    }

    // 将第二类无效周期合并
    for (auto v : ans2)
    {
        ans.push_back(v);
    }

    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());

    int sum = 0;
    for (int v : ans) {
        sum += v;
    }

    cout << ans.size() << " " << sum << "\n";
}
signed main()
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}