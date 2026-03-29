#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn=10000+5,maxm=500000+5,maxp=30000;
int n, m ,p;
pair<int,int> car[maxp+5];
struct linklist{
    typedef struct{int u,v,w,next;} edge;
    edge e[maxm];
    int cnt,h[maxn];
    linklist(){
        cnt=0;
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
struct dijkstra {
    int dis[maxn];
    bool vis[maxn];
    typedef pair<int,int> P;//第一个存储距离，第二个编号
    priority_queue<P,vector<P>,greater<P>> q;
    dijkstra(){
        memset(dis,0x7f,sizeof(dis));
        memset(vis,0,sizeof(vis));
    }
    void work(int s){
        dis[s]=0;
        q.push(make_pair(0,s));
        while(!q.empty()){
            int uu=q.top().second;
            q.pop();
            if( vis[uu] ) continue;
            vis[uu]=1; //???
        
        for(int i=e.h[uu];~i;i=e[i].next){
            int &v=e[i].v,&w=e[i].w;
            if(vis[v]==0 && dis[uu]+w>dis[v]){
                dis[v]=dis[uu]+w;
                q.push(make_pair(dis[v],v));
            }
        }
        }
    }
}d;
void init()
{
    int u,v,w;
    cin>>n>>m;
    F(i,1,m){
        cin>>u>>v>>w;
        e.add2(u,v,w);
    }
    cin>>p;
    F(i,1,p){
        cin>>car[i].first>>car[i].second;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    d.work(1);

    return 0;
}