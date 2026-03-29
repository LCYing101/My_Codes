#include <bits/stdc++.h>
using namespace std;

int n, m;

int toId(char c) { return c - 'A'; }
char toChar(int id) { return 'A' + id; }

// 返回值含义：
// -1: 有环（矛盾）
//  0: 无环，但拓扑序不唯一
//  1: 无环，且拓扑序唯一（ans 中保存序列）
int checkTopo(const vector<vector<int>> &graph, vector<int> indeg, vector<int> &ans)
{
    queue<int> q;
    bool flag = 1;
    for (int i = 0; i < n; ++i)
    {
        if (indeg[i] == 0)
        {
            q.push(i);
        }
    }

    while (!q.empty())
    {
        if (q.size() > 1)
            flag = 0; // 不唯一

        int u = q.front();
        q.pop();
        ans.push_back(u);

        for (int v : graph[u])
        {
            if (--indeg[v] == 0)
            {
                q.push(v);
            }
        }
    }
    //有环的优先级比拓扑序是否唯一更高
    if (ans.size() < n)
        return -1; // 有环
    if (!flag)
        return 0;
    return 1; // 唯一拓扑序
}

int main()
{
    cin >> n >> m;

    vector<vector<int>> graph(n);
    vector<int> indeg(n, 0);

    for (int i = 1; i <= m; ++i)
    {
        string rel;
        cin >> rel;
        int u = toId(rel[0]);
        int v = toId(rel[2]);
        if (u == v)
        {
            cout << "Inconsistency found after " << i << " relations." << endl;
            return 0;
        }
        graph[u].push_back(v);
        indeg[v]++;
        vector<int> temp_indeg = indeg;
        vector<int> ans;
        int sta = checkTopo(graph, temp_indeg, ans);

        if (sta == -1)
        {
            cout << "Inconsistency found after " << i << " relations." << endl;
            return 0;
        }
        else if (sta == 1)
        {
            cout << "Sorted sequence determined after " << i << " relations: ";
            for (int id : ans)
            {
                cout << toChar(id);
            }
            cout << "." << endl;
            return 0;
        }
    }
    cout << "Sorted sequence cannot be determined." << endl;
    return 0;
}