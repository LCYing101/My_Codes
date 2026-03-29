#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
#define MAX_LEN 11000
typedef struct
{
    int d[MAX_LEN]; // 0-based 倒序存储
    int len;        // 数字长度 只支持非负数
} BINT;
// 将字符串转换为高精度结构体
BINT BINT_change(char str[])
{
    BINT a;
    memset(a.d, 0, sizeof(a.d));
    int pre = 0;
    while (str[pre] == '0')
        pre++; // 前导零
    a.len = strlen(str) - pre;
    for (int i = 0; i < a.len; i++)
    {
        a.d[i] = str[a.len + pre - 1 - i] - '0'; // 逆序存储
    }
    return a;
}
BINT BINT_change(string str)
{
    BINT a;
    memset(a.d, 0, sizeof(a.d));
    int pre = 0;
    while (str[pre] == '0')
        pre++; // 前导零
    a.len = str.size() - pre;
    if (!a.len) // 特判str = "0"
    {
        a.d[0] = 0, a.len = 1;
        return a;
    }
    for (int i = 0; i < a.len; i++)
    {
        a.d[i] = str[a.len + pre - 1 - i] - '0'; // 逆序存储
    }
    return a;
}
int BINT_cmp(BINT a, BINT b)
{ // 1 a大 0 等大 -1 b大
    if (a.len != b.len)
        return a.len > b.len ? 1 : -1;
    rof(i, a.len - 1, 0) if (a.d[i] != b.d[i]) return a.d[i] > b.d[i] ? 1 : -1;
    return 0;
}
void BINT_print(BINT a)
{
    for (int i = a.len - 1; i >= 0; i--)
        printf("%d", a.d[i]);
    printf("\n");
}
// 高精加
BINT BINT_add(BINT a, BINT b)
{
    BINT c;
    memset(c.d, 0, sizeof(c.d));
    int len = a.len > b.len ? a.len : b.len;
    int carry = 0; // 进位
    for (int i = 0; i < len; i++)
    {
        int temp = a.d[i] + b.d[i] + carry;
        c.d[i] = temp % 10;
        carry = temp / 10;
    }
    c.len = len;
    if (carry)
        c.d[c.len++] = carry; // 进位
    return c;
}
// 高精减 保证a >= b
BINT BINT_sub(BINT a, BINT b)
{
    BINT c;
    if (BINT_cmp(a, b) == -1)
    {
        c = a, a = b, b = c;
    }
    memset(c.d, 0, sizeof(c.d));
    for (int i = 0; i < a.len; i++)
    {
        if (a.d[i] < b.d[i])
        { // 借位
            a.d[i + 1]--;
            a.d[i] += 10;
        }
        c.d[i] = a.d[i] - b.d[i];
    }
    c.len = a.len;
    while (c.len > 1 && c.d[c.len - 1] == 0)
        c.len--; // 去前导0
    return c;
}
// 高精乘 高精*低精
BINT BINT_mul(BINT a, int b)
{
    BINT c;
    memset(c.d, 0, sizeof(c.d));
    int carry = 0;
    for (int i = 0; i < a.len; i++)
    {
        int temp = a.d[i] * b + carry;
        c.d[i] = temp % 10;
        carry = temp / 10;
    }
    c.len = a.len;
    while (carry)
    { // 乘法的进位可能不止一位
        c.d[c.len++] = carry % 10;
        carry /= 10;
    }
    return c;
}
// 高精除 高精/低精
BINT BINT_divi(BINT a, int b)
{
    BINT c;
    memset(c.d, 0, sizeof(c.d));
    c.len = a.len;
    int rem = 0; // rem 余数
    for (int i = a.len - 1; i >= 0; i--)
    { // 高位
        int temp = rem * 10 + a.d[i];
        c.d[i] = temp / b;
        rem = temp % b;
    }
    while (c.len > 1 && c.d[c.len - 1] == 0)
        c.len--; // 去前导0
    return c;
}
void solve()
{
    string tmp_a, tmp_b;
    cin >> tmp_a >> tmp_b;
    BINT a = BINT_change(tmp_a), b = BINT_change(tmp_b);
    if (BINT_cmp(a, b) >= 0)
    {
        BINT_print(BINT_sub(a, b));
    }
    else
    {
        printf("-");
        BINT_print(BINT_sub(b, a));
    }
}

signed main(int argc, char **argv)
{
    // ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}