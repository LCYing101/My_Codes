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

void delete(char *str, int pos, int len)
{
    int str_len = strlen(str);
    len = min(len, str_len - pos);
    memmove(str + pos, str + pos + len, str_len - pos - len + 1);
}
void insert(char *dest, int pos, const char *src)
{
    int dest_len = strlen(dest);
    int src_len = strlen(src);
    pos = min(pos, dest_len);
    memmove(dest + pos + src_len, dest + pos, dest_len - pos + 1);
    memcpy(dest + pos, src, src_len);
}

typedef struct operation
{
    int op, pos, n;
    char str[520];
} operation;
operation stack[10000];
int cnt = 0;

void solve()
{
    char text[1000] = {0}; // 初始化清空
    fgets(text, 999, stdin);
    int len = strlen(text);
    while (len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r')) {
        text[len - 1] = '\0';
        len--;
    }

    int n;
    if (scanf("%d", &n) == 1)
    {
        F3(i, 1, n)
        {
            cnt++;
            stack[cnt].op = qread();
            stack[cnt].pos = qread();
            scanf("%s", stack[cnt].str);
            stack[cnt].n = strlen(stack[cnt].str); 
        }
    }
    
    int opt, pos, nn;
    while (scanf("%d", &opt) && opt != -1)
    {
        if (opt == 1)
        // 新增字符串
        {
            cnt++;
            stack[cnt].op = opt;
            stack[cnt].pos = qread();
            scanf("%s", stack[cnt].str);
            stack[cnt].n = strlen(stack[cnt].str);
            insert(text, stack[cnt].pos, stack[cnt].str);
        }
        else if (opt == 2)
        // 删除字符串
        {
            cnt++;
            stack[cnt].op = opt;
            stack[cnt].pos = qread();
            nn = qread();
            int text_len = strlen(text);
            int actual_len = min(nn, text_len - stack[cnt].pos);
            if (stack[cnt].pos < text_len) {
                strncpy(stack[cnt].str, text + stack[cnt].pos, actual_len);
            }
            stack[cnt].str[actual_len] = '\0'; // strncpy 不会自动加结束符
            stack[cnt].n = actual_len;
            delete(text, stack[cnt].pos, nn);
        }
        else if (opt == 3)
        // 撤销操作
        {
            if (!cnt)
                continue;
            operation top = stack[cnt];
            if (top.op == 1)
            {
                delete(text, top.pos, top.n);
            }
            else
            {
                insert(text, top.pos, top.str);
            }
            cnt--; 
        }
    }
    puts(text);
}
int main()
{
    solve();
    return 0;
}