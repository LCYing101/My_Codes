#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 1e6+5,maxe = 1e6+5; //点与边的数量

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

int n,m;
/* 定义全局变量 */

// int a[maxn]; //常用的一个数组 
struct linklist{
    struct edge{int u,v,w,next;}e[maxn+5];
    int h[maxn+5],cnt=1;
    linklist(){
        memset(h,-1,sizeof(h));
    }
    void add(int u,int v,int w){
        e[cnt]={u,v,w,h[u]};
        h[u]=cnt++;
    }
    void add2(int u,int v,int w){
        add(u,v,w);
        add(v,u,w);
    }
    edge& operator[](int i){
        return e[i];
    }
}e;
struct trans{
    int u,v;
}order[maxn+5];
void init()
{
    cin >> n >> m;
    int u,v,w;
    F3(i,1,n-1){
        cin>>u>>v>>w;
        e.add2(u,v,w);
    }
    F3(i,1,m){
        cin>>u>>v;
        order[i]={u,v};
    }

}

int main(int argc,char * argv[]){
    cin.sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    init();
    return 0;
}