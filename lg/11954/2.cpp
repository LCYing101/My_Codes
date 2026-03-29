#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;
const int N=5e5+10;
int n,m,u,v,dfn[N],num,siz[N];
int head[N],cnt=1,rt=1,du[N];
bool vis[N<<1],vv[N<<1],ok;
vector<PII> ans;

struct node{
    int nxt,to;
}edge[N<<1];

void add(int from,int to)
{
	du[to]++;
    edge[++cnt].nxt=head[from];
    edge[cnt].to=to;
    head[from]=cnt;
}

void dfs(int u)
{
    dfn[u]=++num;
    for(int e=head[u];e;e=edge[e].nxt)
    {
        int v=edge[e].to;
        if(dfn[v]) continue;
        vis[e]=vis[e^1]=1;dfs(v);
    }
}

void dfs0(int u,int fa)
{
    siz[u]=1;
    for(int e=head[u];e;e=edge[e].nxt)
    {
        if(ok) return;
        int v=edge[e].to;
        if(v==fa||!vis[e]) continue;
        dfs0(v,u);siz[u]+=siz[v];
        if(!ok&&siz[v]>1&&n-siz[v]>1)//端开u，v之后图会被分为v的子树和不含v子树的其他部分的两个连通块
        {
            ok=1;ans.push_back(make_pair(u,v));
            return;
        }
    }
}

int main()
{
    scanf("%d%d",&n,&m);
    while(m--) scanf("%d%d",&u,&v),add(u,v),add(v,u);
    for(int i=1;i<=n;i++) if(du[i]==n-1) rt=i;//把这行删去会被下面的数据hack，误判无解
    dfs(rt);//先求解生成树，生成树上的边用vis来标记
    for(int i=1;i<=n;i++)
        for(int e=head[i];e;e=edge[e].nxt)
            if(!vis[e]&&!vv[e]) vv[e]=vv[e^1]=1,ans.push_back(make_pair(i,edge[e].to));//使用成对变换技巧vv数组为true表示已经输出过了就不重复输出
    dfs0(rt,0);//找合法的点
    if(!ok)//无解
    {
        printf("-1\n");
        return 0;
    }
    printf("%d\n",(int)ans.size());
    for(auto i:ans) printf("%d %d\n",i.first,i.second);
    return 0;
}
