#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn = 200005, maxm = 200005; // maxw,maxv=10^6;maxs=10^12;
int n, m, l[maxm], r[maxm], maxv;
long long y[maxm], sum_cnt[maxm];
long long s;
struct Mine
{
    int w, v;
} mine[maxn];
void init()
{
    cin >> n >> m >> s;
    F(i, 1, n)
    {
        cin >> mine[i].w >> mine[i].v;
        maxv = max(maxv, mine[i].v);
    }
    F(i, 1, m)
    cin >> l[i] >> r[i];
}
long long answer(int w)
{
    long long answer = 0;
    memset(y, 0, sizeof(y));
    memset(sum_cnt, 0, sizeof(sum_cnt));
    F(i, 1, n)
    {
        y[i] = y[i - 1];
        sum_cnt[i] = sum_cnt[i - 1];
        if (mine[i].w > w)
        {
            y[i] += mine[i].v;
            sum_cnt[i]++;
        }
    }
    F(i, 1, m)
    answer += (sum_cnt[r[i]] - sum_cnt[l[i] - 1]) * (y[r[i]] - y[l[i] - 1]);
    return answer;
}
bool check(int mid)
{
    if (answer(mid) > s)
        return true;
    else
        return false;
}
int bs_search(int l, int r)
{
    while (l != r)
    {
        int mid = (l + r) >> 1;
        if (check(mid))
            l = mid + 1;
        else
            r = mid;
    }
    return l;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    int temp = bs_search(0, maxv);
    long long a = answer(temp) - s;
    long long b = answer(temp - 1) - s;
    long long c = answer(temp + 1) - s;
    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;
    if (c < 0)
        c = -c;
    a = min(a, b);
    a = min(a, c);
    cout << a << endl;
    return 0;
}