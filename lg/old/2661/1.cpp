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

int n,t[maxn+5],ans=0x7f7f7f7f;
/* 定义全局变量 */

// int a[maxn]; //常用的一个数组 
struct linklist{
    struct edge{int u,v,w,next;}e[maxn+5];
    int h[maxn+5],cnt=0;
    linklist(){
        memset(h,-1,sizeof(h));
    }
    void add(int u,int v,int w){
        e[cnt]={u,v,w,h[u]};
        h[u]=cnt++;
    }
    edge operator[](int i){
        return e[i];
    }
}e;
int color_cnt,dfn[maxn+5],low[maxn+5],instack[maxn+5],color[maxn+5],DFN;
stack<int> sta;
void tarjan(int u){
    dfn[u]=low[u]=++DFN;//dfs
    sta.push(u);
    instack[u] = 1;
    for(int i=e.h[u];~i;i=e[i].next){
        int v=e[i].v;
        if(dfn[v]==0){
            tarjan(v);
            low[u]=min(low[u],low[v]);
        }
        else if(instack[v]){
            low[u]=min(low[u],low[v]);
        }
    }
    if(low[u]==dfn[u]){
        color_cnt++;
        int t,cnt=0;
        // log(color_cnt);
        do{
            t=sta.top();sta.pop();
            instack[t]=0;
            color[t]=color_cnt;
            // log(t);
            cnt++;
        }while(t!=u);
        if(cnt==1) return;
       ans=min(cnt,ans);
    }
    // log(u,dfn[u],low[u]);
}
void init()
{   
    int t;
    cin>>n;
    F(n){
        cin>>t;
        e.add(i,t,1);
    }
}
int main(int argc,char * argv[]){
    cin.sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    init();
    for(int i=1;i<=n;i++)
        if( !dfn[i])
            tarjan(i);
            cout<<ans<<endl;
    return 0;
}