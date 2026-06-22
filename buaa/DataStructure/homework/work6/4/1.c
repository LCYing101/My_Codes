#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 0x3f3f3f3f
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
#define midl putchar(' ')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll qread()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
void write(ll x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
// 定义全局变量

//
// FILE *fout = fopen("fileout.txt", "w");
char sta[1000][1000];
int adj[1000][1000];
int lines, sta_id = -1;
int get_id(char s[])
{
    F3(i, 0, sta_id)
    {
        if (!strcmp(sta[i], s))
            return i;
    }
    strcpy(sta[++sta_id], s);
    return sta_id;
}
void solve()
{
    // 存图
    FILE *fin = fopen("bgstations.txt", "r");
    fscanf(fin, "%d", &lines);
    F(lines)
    {
        int line_id, sta_cnt;
        fscanf(fin, "%d %d", &line_id, &sta_cnt);
        int pre_id = -1;
        F3(j, 1, sta_cnt)
        {
            char name[1000];
            int tmp;
            fscanf(fin, "%s %d", name, &tmp);
            int cur_id = get_id(name);
            if (pre_id != -1)
                adj[pre_id][cur_id] = adj[cur_id][pre_id] = line_id;
            pre_id = cur_id;
        }
    }
    // 起点终点
    char s_name[1000], t_name[1000];
    scanf("%s %s", s_name, t_name);
    int s_id = get_id(s_name), t_id = get_id(t_name);
    // dijkstra
    int dis[1000], pre[1000];
    bool vis[1000];
    memset(dis, 0x3f, sizeof(dis)), memset(pre, -1, sizeof(pre)), memset(vis, 0, sizeof(vis));
    dis[s_id] = 0;
    F3(i, 0, sta_id)
    {
        // 寻找未访问节点中距离最小的节点u
        int u = -1;
        int min_dis = INF;
        F3(j, 0, sta_id)
        if (!vis[j] && dis[j] < min_dis)
            min_dis = dis[j], u = j;
        if (u == -1 || u == t_id)
            break;
        // 用u更新邻接节点
        vis[u] = 1;
        F3(i, 0, sta_id)
        if (!vis[i] && dis[u] + 1 < dis[i] && adj[u][i])
            dis[i] = dis[u] + 1, pre[i] = u;
    }
    // 回溯得到路径
    int path[1000], path_len = 0;
    int tmp = t_id;
    while (tmp != -1)
        path[++path_len] = tmp, tmp = pre[tmp];
    F3(i, 1, path_len / 2)
    {
        int tmp = path[i];
        path[i] = path[path_len - i + 1], path[path_len - i + 1] = tmp;
    }
    // path[1 -> path_len]
    printf("%s", sta[s_id]);
    int tmp_idx = 1;
    while (1)
    {
        // 先处理一段得到这段的编号 然后处理直到断开
        int curr_line = adj[path[tmp_idx]][path[tmp_idx + 1]], cnt = 1;
        F3(i, tmp_idx + 1, path_len - 1)
        {
            int next_line = adj[path[i]][path[i + 1]];
            if (curr_line == next_line)
                cnt++;
            else
            {
                printf("-%d(%d)-%s", curr_line, cnt, sta[path[i]]);
                tmp_idx = i, cnt = 0;
                break;
            }
        }
        if (tmp_idx + cnt == path_len)
        {
            if (cnt)
                printf("-%d(%d)-%s", curr_line, cnt, sta[path[path_len]]);
            break;
        }
    }
}
int main()
{
    solve();
    return 0;
}