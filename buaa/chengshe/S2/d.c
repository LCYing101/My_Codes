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
#define rof(i,s,t) for(int i=s;i>=t;i--)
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
char pt[20],m[1000010];
ll len1,len2;
int main()
{
    gets(pt);
    gets(m);
    // scanf("%s",m);
    // fgets(m,1000005,stdin);
    // m[len2++] = getchar();
    // while(m[len2-1]!='\n' || m[len2-1]!='\r') m[len2++] = getchar();
    len1 = strlen(pt);
    len2 = strlen(m);
    if(m[len2-1]=='\r') len2--;
    if(pt[len1-1]=='\r') len1--;
    // printf("len1=%lld len2=%lld\n",len1,len2);
    F3(i,0,len1-1) if(pt[i]>='A'&&pt[i]<='Z') pt[i]+=32;
    F3(i,0,len2-1) if(m[i]>='A'&&m[i]<='Z') m[i]+=32;
    // a~z
    int fst = -1,cnt=0;
    F3(i,0,len2-len1){
        int cmp = 0;
        F3(j,0,len1-1){
            if(pt[j] == m[i+j])
            cmp++;
            else break;
        }
        if(cmp == len1){
            //i ~ i+len1-1
            if((i==0 || (m[i-1]==' ')) && (i+len1==len2 || (m[i+len1]==' '))){
                if(fst == -1) fst = i;
                cnt++; 
            }
        }
    }
    if(!cnt) {
        printf("-1\n");
    }
    else{
        printf("%d %d\n",cnt,fst);
    }
    return 0;
}