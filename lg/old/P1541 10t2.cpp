#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 350, maxm = 120;
int n, m, s[5];
int a[maxn + 5];
int f[41][41][41][41];
void init()
{
    cin >> n >> m;
    F(i, 1, n)
        cin >> a[i];
    int temp;
    while (m--)
    {
        cin >> temp;
        s[temp]++;
    }
}
int main()
{
    init();
    f[0][0][0][0] = a[1];
    F(i, 0, s[1])
    F(j, 0, s[2])
    F(k, 0, s[3])
    F(l, 0, s[4])
    {
        if (i >= 1)
            f[i][j][k][l] = max(f[i - 1][j][k][l] + a[i + 2 * j + 3 * k + 4 * l + 1], f[i][j][k][l]);
        if (j >= 1)
            f[i][j][k][l] = max(f[i][j - 1][k][l] + a[i + 2 * j + 3 * k + 4 * l + 1], f[i][j][k][l]);
        if (k >= 1)
            f[i][j][k][l] = max(f[i][j][k - 1][l] + a[i + 2 * j + 3 * k + 4 * l + 1], f[i][j][k][l]);
        if (l >= 1)
            f[i][j][k][l] = max(f[i][j][k][l - 1] + a[i + 2 * j + 3 * k + 4 * l + 1], f[i][j][k][l]);
    }
    cout << f[s[1]][s[2]][s[3]][s[4]] << endl;
    return 0;
}