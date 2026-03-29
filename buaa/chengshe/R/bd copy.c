#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll read()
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
char ch[1100];
char ans[1100][50];
int _a;
int main()
{
    fgets(ch, 1005, stdin);
    int len = strlen(ch);
    // printf("ch=%s\nlen=%d\n", ch, len);
    int cnt = 0;
    bool flag = 0;
    while (cnt < len)
    {
        if (ch[cnt] == '\\')
        {
            if (cnt + 1 == len)
            {
                flag = 1;
                break;
            }
            switch (ch[cnt + 1])
            {
            case '\\':
                ans[_a++][0] = '\\';
                break;
            case '"':
                ans[_a++][0] = '"';
                break;
            case 'n':
            case 't':
                strcpy(ans[_a++], "space");
                break;
            default:
                flag = 1;
                break;
            }
            cnt += 2;
        }
        else if (ch[cnt] == '%')
        {
            if (cnt + 1 == len)
            {
                flag = 1;
                break;
            }
            switch (ch[cnt + 1])
            {
            case '%':
                ans[_a++][0] = '%';
                break;
            case 'd':
                strcpy(ans[_a++], "int");
                break;
            case 'f':
                strcpy(ans[_a++], "float");
                break;
            case 's':
                strcpy(ans[_a++], "char[]");
                break;
            case 'c':
                strcpy(ans[_a++], "char");
                break;
            default:
                flag = 1;
                break;
            }
            cnt += 2;
        }
        else if (ch[cnt] == ' ')
        {
            strcpy(ans[_a++], "space");
            cnt++;
        }
        else
        {
            ans[_a++][0] = ch[cnt]; // len = 1+1;
            cnt++;
        }

        if (flag)
            break;
    }
    if (flag)
    {
        printf("FORMAT STRING ERR0R\n");
        return 0;
    }
    F3(i, 0, _a - 1)
    {
        int _len = strlen(ans[i]);
        char tmp = ans[i][0];
        if (_len == 1 && tmp!='\\'&&tmp!='"'&&tmp!='%')
            write((int)ans[i][0]), putchar('\n');
        else
            puts(ans[i]);
    }
    return 0;
}