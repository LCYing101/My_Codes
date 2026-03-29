#include <bits/stdc++.h>
#define int long long 
#define endl '\n'
#define x first
#define y second

using namespace std;

typedef pair<int, int> PII;
const int N = 2010;
const int M = N * N; 
int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, 1, 0, -1};
int n;
char g[N][N];
PII q[M];

bool check(int x, int y)
{
    bool c = (x > 1 && g[x - 1][y] == '1');
    bool d = (x < n && g[x + 1][y] == '1');
    bool l = (y > 1 && g[x][y - 1] == '1');
    bool r = (y < n && g[x][y + 1] == '1');

    if(c && l) 
    {
        return true;
    }
    if(c && r) 
    {
        return true;
    }
    if(d && l)
    {
        return true;
    }
    if(d && r)
    {
        return true;
    }
    
    return false;
}

void bfs()
{
    int hh = 0, tt = -1;

    for(int i = 1; i <= n; i++)
    {
    	for(int j = 1; j <= n; j++)
    	{
    		if(g[i][j] == '0' && check(i, j))
            {
                g[i][j] = '1';
                q[++tt] = {i, j};
            }
    	}
    }
    while(hh <= tt)
    {
        auto t = q[hh++];

        for(int i = 0; i < 4; i++)
        {
            int a = t.x + dx[i], b = t.y + dy[i];

            if(a < 1 || a > n || b < 1 || b > n) continue;
            if (g[a][b] == '1') continue;

            if(check(a, b))
            {
                g[a][b] = '1';
                q[++tt] = {a, b};
            }
        }
    }
}

void solve()
{
	cin >> n;
    for (int i = 1; i <= n; i ++ ) 
    {
    	scanf("%s", g[i] + 1);
    }
    bfs();
    for (int i = 1; i <= n; i ++ ) 
    {
    	cout << g[i] + 1 << endl;
    }
}

signed  main()
{
    int t;
    cin >> t;
    while (t -- )
    {
        solve();
    }

    return 0;
}