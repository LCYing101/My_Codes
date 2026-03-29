#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
const int maxn = 1e5 + 5;
int t, n, m, q;
pair<int, int> hang[maxn], lie[maxn];
int main()
{
    // freopen("name.in", "r", stdin);
    // freopen("name.out", "w", stdout);
    cin>>t;// freopen一定要在输入之前!!
    while (t--)
    {
        memset(hang, 0, sizeof(hang));
        memset(lie, 0, sizeof(lie));
        cin >> n >> m >> q;
        bool opt;
        int x, c;
        F(q)
        {
            cin >> opt >> x >> c;
            if (opt)
            {
                lie[x] = make_pair(c, i); // c存颜色 i存操作顺序
            }
            else
            {
                hang[x] = make_pair(c, i);
            }
        }
        F3(i, 1, n)
        {
            F3(j, 1, m)
            { // i行j列
                if (lie[j].second < hang[i].second)
                    cout << hang[i].first << " ";
                else
                    cout << lie[j].first<< " ";
            }
            cout << endl;
        }
    }
    return 0;
}