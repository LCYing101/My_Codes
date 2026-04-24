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
// 定义全局变量
int cmp(const void *s1, const void *s2)
{
    return strcmp((char *)s1, (char *)s2);
}
bool check(char ch)
{
    // ch是不是合法标识符字符
    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch == '_') || (ch >= '0' && ch <= '9'))
        return true;
    return false;
}
void solve()
{
    int str_cnt = 0;
    char des[60][50];

    char tmp[1000];
    int cnt = 0;

    char text[300];
    fgets(text, 250, stdin);

    int ptr = 0;
    while (text[ptr] != '\0')
    {
        char crt = text[ptr++];
        if (check(crt))
        {
            tmp[cnt++] = crt;
        }
        else
        {
            if (!cnt)
                continue;
            tmp[cnt] = '\0';
            cnt = 0;
            if (isdigit(tmp[0]))
                continue;
            bool same = 0;
            F3(i, 0, str_cnt - 1)
            {
                if (!strcmp(des[i], tmp))
                {
                    same = 1;
                    break;
                }
            }
            if (!same)
                strcpy(des[str_cnt++], tmp);
        }
    }

    qsort(des, str_cnt, 50 * sizeof(char), cmp);
    F3(i, 0, str_cnt - 1)
    {
        printf("%s ", des[i]);
    }
    endl;
}
int main()
{
    solve();
    return 0;
}