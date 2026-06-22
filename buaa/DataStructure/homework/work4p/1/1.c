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
// FILE *fout = fopen("fileout.txt", "w");
typedef struct
{
    char kh;
    int lenth;
} Node;
Node stack[1000];
int cnt = 0;
bool check(char ch)
{
    if (ch == '(' || ch == ')' || ch == '{' || ch == '}')
    return true;
    return false;
}
bool check_pair(char left, char right)
{
    if ((left == '(' && right == ')') || (left == '{' && right == '}'))
    return true;
    return false;
}
void solve()
{
    // 去掉"" //后面 和/* */之间的内容
    FILE *fin = fopen("example.c", "r");
    bool global_zs = 0;
    int lenth = 0;
    char text[1000];
    while (fgets(text, 800, fin) != NULL)
    {
        lenth++;
        int len = strlen(text);
        int ptr = 0;
        bool in_str = 0;
        while (ptr < len)
        {
            if (!global_zs && ptr && text[ptr] == '*' && text[ptr - 1] == '/')
                global_zs = 1, ptr++;
            else if (global_zs && ptr && text[ptr] == '/' && text[ptr - 1] == '*')
            {
                global_zs = 0;
                ptr++;
            }
            else if (global_zs)
            {
                ptr++;
            }
            else if (ptr && text[ptr] == text[ptr - 1] && text[ptr] == '/')
                break;
            else if (text[ptr] == '"')
                in_str = !in_str, ptr++;
            else if (in_str)
                ptr++;
            else if (check(text[ptr]))
                stack[++cnt].kh = text[ptr], stack[cnt].lenth = lenth, ptr++;
            else
                ptr++;
        }
    }
    Node stack_cp[1000];
    int cnt_cp = 0;
    F3(i, 1, cnt)
    {
        if (!cnt_cp)
        {
            stack_cp[++cnt_cp] = stack[i];
        }
        else
        {
            if (check_pair(stack_cp[cnt_cp].kh, stack[i].kh))
                cnt_cp--;
            else
            {
                if (stack[i].kh == '{' && stack_cp[cnt_cp].kh == '(')
                {
                    printf("without maching '%c' at line %d\n", stack_cp[cnt_cp].kh, stack_cp[cnt_cp].lenth);
                    return;
                }
                if(stack[i].kh==')'||stack[i].kh == '}'){
                    printf("without maching '%c' at line %d\n", stack[i].kh,stack[i].lenth);
                    return;
                }
                stack_cp[++cnt_cp] = stack[i];
            }
        }
    }

    if (!cnt_cp)
    {
        // 输出栈
        F3(i, 1, cnt)
        putchar(stack[i].kh);
        endl;
    }
    else
    {
        // without maching <x> at line <n>
        printf("without maching '%c' at line %d\n", stack_cp[cnt_cp].kh, stack_cp[cnt_cp].lenth);
    }
}
int main()
{
    solve();
    return 0;
}