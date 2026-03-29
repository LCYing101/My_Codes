#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int x, y,un=0;
ll sum=0;
char t, s[10000];
void init()
{
    scanf("%d%d\n", &x, &y);
}
int shft(char a){
    if(a>='0'&&a<='9') return (int)a;
    if(a>='a'&&a<='z') return (int)(a-'a')+11;
    if(a>='A'&&a<='Z') return (int)(a-'A')+11; 
}
int check(){
    int len=strlen(s),flag=0;
    if(len==3&&(s[0]=='n'||s[0]=='N'||s[0]=='i'||s[0]=='I')) flag=1;
    if(len==4&&(s[1]=='n'||s[1]=='N'||s[1]=='i'||s[1]=='I')) flag=1;
    if(flag) return 1;
    return 0;
}
void solve(){
    int sign=1,cnt=0,len=strlen(s);//cnt 当前处理到的位置
    if(t=='i'){
        int jz=10;
        //符号
        if(s[cnt]=='-') sign=-1,cnt++;
        else if(s[cnt]=='+') cnt++;
        //进制
        if(s[cnt]=='0'&&(s[cnt+1]=='x'||s[cnt+1]=='X')) jz=16,cnt+=2;
        else if(s[cnt]=='0') jz=8,cnt++;
        //读数
        int ws=len-cnt;//ws 位数
        F3(i,cnt,len-1){
            int t_num=shft(s[i]);
            sum+=sign*((int)s[i]*pow(jz,ws-(i-cnt+1)));
        }
    }
    else{
        if(check()){un++;return;}
    }
}
int main()
{
    init();
    while (scanf("%c %s\n", &t, &s))
    {
        solve();
    }
    return 0;
}