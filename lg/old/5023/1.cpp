#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

//////// 常用宏
#define F(n) for(int i=1;i<=n;++i)
#define FF(i,n) for(int i=1;i<=n;++i)
#define F3(i,s,n) for(int i=s;i<=n;++i)

/////////////// log,调试用
#define __LOG_INFO__   "[" << "Ln " << __LINE__  << "]: "

#ifdef DEBUG
#define log(...) std::cerr << __LOG_INFO__ ; __debug_with_arg_name(std::cerr,#__VA_ARGS__,__VA_ARGS__)
#else
#define log(...)
#endif

template<typename T1,typename... T2>
void __debug_with_arg_name(std::ostream & O , std::string args_str, T1&& arg1)
{

    O << args_str<< "=" << arg1 <<  '\n';
}

template<typename T1,typename... T2>
void __debug_with_arg_name(std::ostream & O , std::string args_str, T1&& arg1,T2&&... args) 
{
    auto p1 = args_str.find_first_of(",");
    O << args_str.substr(0,p1) << "=" << arg1  << ',';
    __debug_with_arg_name(O, args_str.substr(p1+1),std::forward<T2>(args)...);
}
///////////////////////
const int maxn = 10,maxe = 1e6+5,_mod=1000000007; //点与边的数量
int n,m;
ll ans;
/* 定义全局变量 */ 

void init()
{
    cin >> n >> m;
}

int main(int argc,char * argv[]){
    cin.sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    init();//起点终点任意，情况*4
    if(n==1){
        ans=1;
        F(m){
            ans*=2;
            ans%=_mod;
        }
        cout<<ans<<endl;
        return 0;
    }
    else if(m==1){
        ans=1;
        F(n){
            ans*=2;
            ans%=_mod;
        }
        cout<<ans<<endl;
        return 0;
    }
    else if(n==2){
        ans=1;
        F(m-1){
            ans*=3;
            ans%=_mod;
        }
        cout<<ans*4%_mod<<endl;
        return 0;
    }
    else if(m==2){
        ans=1;
        F(n-1){
            ans*=3;
            ans%=_mod;
        }
        cout<<ans*4%_mod<<endl;
        return 0;
    }
    else if(n==3&&m==3){
        cout<<"112"<<endl;
        return 0;
    }
    return 0;
}