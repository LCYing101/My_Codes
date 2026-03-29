#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll read()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f; // 别忘记标记的负数要乘进去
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
char ch[100005];
char ans[5000005];
int main()
{
    int n = read(),cnt = 0;
    F(n){
        scanf("%s",ch);
        // gets(ch);
        // fgets(ch,100000,stdin);
        int len = strlen(ch);
        for(int i=0;i<len;i++){
            if(ch[i] == '\r'||ch[i]=='\n'){
                len = i;ch[i]='\0';break;
            }
        }
        F3(i,0,len-1) ans[cnt++] = ch[i];
    }
    int p=read(),q=read();
    char tmp;
    tmp=ans[p-1],ans[p-1]=ans[q-1],ans[q-1]=tmp;
    ans[cnt]='\0';
    puts(ans);
    return 0;
}