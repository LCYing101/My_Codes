#include <iostream>
#include <list>
#include <vector>

using namespace std;
const int maxn = 5e5+5;
// 使用 bool 数组记录结点是否还在链表中
bool exists[maxn];
// 存储每个编号对应的迭代器
list<int>::iterator pos[maxn];

int main()
{
    int N, M;
    if (!(cin >> N >> M))
        return 0;

    list<int> L;
    for (int i = 1; i <= N; ++i)
    {
        // 初始插入并记录迭代器
        pos[i] = L.insert(L.end(), i);
        exists[i] = true;
    }

    while (M--)
    {
        int op, x, y;
        cin >> op;
        if (op == 1)
        {
            cin >> x >> y;
            // 只有当 x, y 存在且 x != y 时操作
            if (exists[x] && exists[y] && x != y)
            {
                // 将 x 移动到 y 的位置之前（即左侧）
                L.splice(pos[y], L, pos[x]);
            }
        }
        else if (op == 2)
        {
            cin >> x >> y;
            if (exists[x] && exists[y] && x != y)
            {
                // 将 x 移动到 y 的下一个位置之前（即 y 的右侧）
                L.splice(next(pos[y]), L, pos[x]);
            }
        }
        else if (op == 3)
        {
            cin >> x;
            if (exists[x])
            {
                L.erase(pos[x]);
                exists[x] = false;
            }
        }
    }

    // 输出结果
    if (L.empty())
    {
        cout << "Empty!" << endl;
    }
    else
    {
        for (auto x : L)
            cout << x << ' ';
        cout << endl;
    }

    return 0;
}