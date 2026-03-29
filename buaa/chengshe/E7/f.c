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

void modify(char ch[], int *len) //去\n \r
{
    if (ch[*len - 2] == '\n' || ch[*len - 2] == '\r')
        ch[*len - 2] = '\0', *len -= 2;
    else if (ch[*len - 1] == '\n' || ch[*len - 1] == '\r')
        ch[*len - 1] = '\0', *len -= 1;
}
char *v[1010];
int cnt,l[1010];
bool exist(char ch[])
{
    if(cnt == 0) return false;
    F3(i, 0, cnt - 1)
        if (!strcmp(v[i], ch))
            return true;
    return false;
}
void add_v(char ch[], int len)
{
    v[cnt] = (char *)malloc(len+5);
    l[cnt] = len;
    strcpy(v[cnt++], ch);
}
void move_v(char ch[]) //把最上面移到这里，然后弹出
{
    F3(i, 0, cnt - 2)
    {
        if (!strcmp(ch, v[i]))
        {
            v[i] = (char *)realloc(v[i],l[cnt - 1]+5);
            strcpy(v[i], v[cnt - 1]);
            free(v[cnt - 1]),v[cnt-1]=NULL;
            l[i] = l[cnt - 1], l[cnt - 1] = 0;
            cnt--;
            return;
        }
    }
    // i =  cnt - 1
    free(v[cnt - 1]);
    l[cnt - 1] = 0, cnt--;
}
void add(const char s1[],const char s2[], int len2)
{
    int idx;
    F3(i, 0, cnt - 1)
    {
        if (!strcmp(s1, v[i]))
        {
            idx = i;
            break;
        }
    }
    v[idx] =(char *)realloc(v[idx],l[idx]+len2+5);
    strcat(v[idx],s2);
    l[idx]+=len2+1;
}
int main()
{
    int n = read();
    F3(i, 0, n - 1)
    v[i] = NULL;
    char ch[11000], ch1[11000];
    F(n)
    {
        int op = read();
        scanf("%s", ch);
        int len = strlen(ch);
        modify(ch, &len);
        if (op == 1)
        {
            if (!exist(ch))
            {
                add_v(ch, len);
                printf("Delicious!\n");
            }
            else
            {
                printf("Not Applicable\n");
            }
        }
        else if (op == 2)
        {
            move_v(ch);
        }
        else
        {
            scanf("%s", ch1);
            int len2 = strlen(ch1);
            modify(ch1, &len2);
            add(ch, ch1, len2);
        }
        // F3(i,0,cnt-1){
            // printf("v[%d]=%s\n",i,v[i]);
        // }
    }
    return 0;
}