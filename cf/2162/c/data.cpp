#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 1e6 + 5, maxm = 3e6 + 5, _mod = 1e7 - 5;
int n, m;
//
std::random_device rd;
std::default_random_engine __r(rd());
ll rnd(int l, int r) // 生成l到r的随机数
{
    return __r() % (r - l + 1) + r;
}
//
int main()
{
    // code
    cout << 100 << endl;
    for (int i = 1; i <= 100; i++)
    {
        cout << rnd(10000001,10000009) << " " << rnd(10001, 10000000) << endl;
    }
    return 0;
}