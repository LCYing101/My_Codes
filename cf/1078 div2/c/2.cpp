#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--)
    {
        int n, k;
        cin >> n >> k;
        vector<string> s(k);
        for (auto &str : s)
            cin >> str;

        vector<int> col_mask(n, 0);
        for (int j = 0; j < k; j++)
        {
            for (int i = 0; i < n; i++)
            {
                int bit = s[j][i] - 'a';
                col_mask[i] |= (1 << bit);
            }
        }
        vector<int> divs;
        for (int i = 1; i * i <= n; ++i)
        {
            if (n % i == 0)
            {
                divs.push_back(i);
                if (i != n / i)
                    divs.push_back(n / i);
            }
        }
        sort(divs.begin(), divs.end());

        // 二分找最小的 d
        int best_d;
        for (auto d : divs)
        {
            bool flag = 1;
            for (int r = 0; r < d; r++)
            {
                int common = (1 << 26) - 1;
                for (int pos = r; pos < n; pos += d)
                {
                    common &= col_mask[pos];
                    if (common == 0)
                        break;
                }
                if (common == 0)
                {
                    flag = 0;
                    break;
                }
            }
            if (!flag)
                continue;
            best_d = d;
            break;
        }

        // 现在构造答案
        string ans(n, '#');
        for (int r = 0; r < best_d; r++)
        {
            int common = (1 << 26) - 1;
            for (int pos = r; pos < n; pos += best_d)
            {
                common &= col_mask[pos];
            }
            char ch = 'a' + (63 - __builtin_clzll(common));
            for (int pos = r; pos < n; pos += best_d)
                ans[pos] = ch;
        }
        cout << ans << '\n';
    }
    return 0;
}