#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn = 100000, _max = 0x7f7f7f7f, _mod=100000000-3;
int n, q[maxn + 5], ans; //
pair<int, int> a[maxn + 5], b[maxn + 5];
struct BIT
{
    int tr[maxn+5];
    int lowbit(int p) { return p & (-p); }
    int fa(int p) { return p + lowbit(p); }
    int left(int p) { return p - lowbit(p); }
    void update(int p, int num)
    {
        for (int i = p; i <= n; i = fa(i))
        {
            tr[i] += num;
        }
    }
    int query(int p)
    {
        int sum = 0;
        for (int i = p; i > 0; i = left(i))
            sum += tr[i];
        return sum;
    }
} bit;
void init()
{
    cin >> n;
    F(i, 1, n)
    {
        cin >> a[i].first;
        a[i].second = i;
    }
    F(i, 1, n)
    {
        cin >> b[i].first;
        b[i].second = i;
    }
}
bool cmp(pair<int, int> a, pair<int, int> b)
{
    if (a.first < b.first)
        return 1;
    else if (a.first == b.first && a.second < b.second)
        return 1;
    return 0;
};
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    sort(a + 1, a + n + 1 ,cmp);
    sort(b + 1, b + n + 1,cmp);
    F(i, 1, n)
    {
        a[i].first = b[i].second;
    }
    sort(a + 1, a + n + 1,cmp);
    F(i, 1, n)
    {
        int t = a[i].second;
        bit.update(t, 1);
        ans += i - bit.query(t);
        ans%=_mod;
    }
    cout << ans << endl;
    return 0;
}