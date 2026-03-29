#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 1000, maxm = 100;
int n, m, cnt = 0, pre = 1;
int a[maxn + 5], b[maxm + 5]; // b词典 a文章
void init()
{
    cin >> m >> n;
    F(i, 1, n)
    cin >> a[i];
}

int main()
{
    init();
    F(i, 1, m)
    {
        b[i] = -1;
    }

    F(i, 1, n)
    {
        F(j, 1, m)
        {
            if (b[j] == -1)
            {
                b[j] = a[i];
                cnt++;
                break;
            }
            if (b[j] == a[i])
                break;
            if (j == m)
            {
                b[pre] = a[i];
                cnt++;
                pre++;
                if (pre == m + 1)
                    pre = 1;
            }
        }
    }
    cout << cnt << endl;
    return 0;
}