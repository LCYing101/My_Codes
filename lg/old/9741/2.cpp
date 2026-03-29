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
const int maxn = 2e6+5,maxe = 1e6+5,_mod=998244353; //点与边的数量
int n,z[maxn];
/* 定义全局变量 */ 
void init()
{
    cin >> n ;
    F(n) {cin>>z[i];}
}
int main(int argc,char * argv[]){
    init();
    F(n){
        if(n>=2*i-1) cout<<!z[n-2*i+2]<<" ";
        else cout<<z[2*i-n-1]<<" ";                                                                                                                                                                                                     
    }
    cout<<endl;
    return 0;
}