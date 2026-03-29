#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int tree[100005], l, m, u, v;
/* 定义全局变量 */
void init()
{
    cin >> l >> m;
}

int main(int argc, char **argv)
{
    init();
    memset(tree, -1, sizeof(tree));
    for (int i = 1; i <= m; i++)
    {
        cin>>u>>v;
        for(int j=u;j<=v;j++) tree[j]=0;
    }
    int ans=0;
    for(int i=0;i<=l;i++)
    if(tree[i]==-1) ans++;
    cout<<ans<<endl;
    return 0;
}