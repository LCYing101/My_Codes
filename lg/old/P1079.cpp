#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl

int k_cnt=-1,c_num,k_num;
bool flag_caps[1000];
char m[1000];
string k,c;
void init()
{
    cin>>k;
    cin>>c;
}
int getk(){
    k_cnt++;
    if(k_cnt>=k_num)
    k_cnt-=k_num;
    return k_cnt;
}
void pre(){
    k_num=k.length();
    c_num=c.length();
    F(i,0,c_num-1){
        if(c[i]<='Z'&& c[i]>='A'){
        flag_caps[i]=1;
        c[i]+=32;
        }
    }
    F(i,0,k_num-1){
        if(k[i]<='Z'&& k[i]>='A')
        k[i]+=32;
    }
};
void trans(){
    F(i,0,c_num-1){
        m[i]=c[i]-k[getk()]+97;
        if(m[i]<97)
        m[i]+=26;
        if(flag_caps[i])
        m[i]-=32;
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    pre();
    trans();
    cout<<m<<endl;
    return 0;
}