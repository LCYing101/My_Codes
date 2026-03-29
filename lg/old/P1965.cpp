#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl

long long n, m, k, x, temp, t2;

void init()
{
    cin >> n >> m >> k >> x;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    temp = x % n;
    t2 = m % n;
    F(i, 1, k)
    t2 = t2 * 10 % n;
    temp = (temp + t2 % n) % n;
    cout << temp << endl;
    return 0;
}