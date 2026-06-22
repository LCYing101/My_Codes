#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll qread()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
void write(ll x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
// 定义全局变量

//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
typedef struct Node
{
    bool is_num;
    char ch;
    int num;
    struct Node *left, *right;
} Node;
Node *sta_num[10000];
Node *sta_ch[10000];
int cnt_num = 0, cnt_ch = 0;
char s[20000];
void calc()
{
    // 取出num两个 ch一个运算 再放回sta
    Node *tt = sta_ch[cnt_ch];
    tt->right = sta_num[cnt_num], tt->left = sta_num[cnt_num - 1];
    int b = sta_num[cnt_num--]->num, a = sta_num[cnt_num--]->num;
    char ch = sta_ch[cnt_ch--]->ch;
    int ans;
    if (ch == '+')
        ans = a + b;
    else if (ch == '-')
        ans = a - b;
    else if (ch == '/')
        ans = a / b;
    else
        ans = a * b;
    tt->num = ans;
    sta_num[++cnt_num] = tt;
}
bool pri_cmp(char s1, char s2)
{
    // s1当前的 小于等于s2就计算s2再出栈
    // 1则s1小于等于
    if (s1 == '+' || s1 == '-')
        return 1;
    if ((s1 == '*' || s1 == '/') && (s2 == '*' || s2 == '/'))
        return 1;
    return 0;
}
void prt(Node *rt)
{
    if (rt->is_num)
        write(rt->num), putchar(' ');
    else
        putchar(rt->ch), putchar(' ');
}
void solve()
{
    fgets(s, 18000, stdin);
    int sz = strlen(s), i = 0;
    int ans = 0;
    Node *tt;
    while (i < sz && s[i] != '=')
    {
        if (s[i] == ' ')
        {
            i++;
            continue;
        }
        if (isdigit(s[i]))
        {
            int tmp = s[i] - '0';
            while (i + 1 < sz && isdigit(s[i + 1]))
                tmp = 10 * tmp + (int)s[i + 1] - '0', i++;
            tt = (Node *)malloc(sizeof(Node));
            tt->left = tt->right = NULL, tt->is_num = true, tt->num = tmp;
            sta_num[++cnt_num] = tt;
        }
        else
        {
            if (s[i] == '(')
            {
                tt = (Node *)malloc(sizeof(Node));
                tt->left = tt->right = NULL, tt->is_num = false, tt->ch = s[i];
                sta_ch[++cnt_ch] = tt;
            }
            else if (s[i] == ')')
            {
                // 直到遇见(
                while (cnt_ch && sta_ch[cnt_ch]->ch != '(')
                    calc();
                cnt_ch--;
            }
            else
            {
                //+-*/ 比优先级 当前优先级小于等于则可计算前面的运算符栈顶
                // 有上一个运算符且不是左括号
                while (cnt_ch && sta_ch[cnt_ch]->ch != '(' && pri_cmp(s[i], sta_ch[cnt_ch]->ch))
                    calc();
                tt = (Node *)malloc(sizeof(Node));
                tt->left = tt->right = NULL, tt->is_num = false, tt->ch = s[i];
                sta_ch[++cnt_ch] = tt;
            }
        }
        i++;
    }
    while (cnt_ch)
        calc();
    Node *top = sta_num[cnt_num];
    prt(top), prt(top->left), prt(top->right);
    endl;
    write(top->num);
    endl;
}
int main()
{
    solve();
    return 0;
}