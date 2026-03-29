#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
//朴素二叉搜索树
/* 定义全局变量 */
struct TreeNode
{
    int key, size, count;
    TreeNode *left, *right;
    TreeNode(int value) : key(value), size(1), count(1), left(nullptr), right(nullptr) {}
};
TreeNode *findMinNode(TreeNode *root)
{
    while (root->left != nullptr)
        root = root->left;
    return root;
}
TreeNode *findMaxNode(TreeNode *root)
{
    while (root->right != nullptr)
        root = root->right;
    return root;
}
TreeNode *insert(TreeNode *root, int value)
{
    if (root == nullptr)
        return new TreeNode(value);
    if (value < root->key)
        root->left = insert(root->left, value);
    else if (value > root->key)
        root->right = insert(root->right, value);
    else
        root->count++;
    root->size = root->count + (root->left ? root->left->size : 0) +
                 (root->right ? root->right->size : 0); // 更新节点的子树大小
    return root;
}
TreeNode *remove(TreeNode *root, int value)
{
    if (root == nullptr)
        return root;

    if (value < root->key)
        root->left = remove(root->left, value);
    else if (value > root->key)
        root->right = remove(root->right, value);
    else
    {
        if (root->count > 1)
            root->count--; // 节点重复数量大于1，减少重复数量
        else
        {
            if (root->left == nullptr)
            {
                TreeNode *temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == nullptr)
            {
                TreeNode *temp = root->left;
                delete root;
                return temp;
            }
            else
            {
                TreeNode *successor = findMinNode(root->right);
                root->key = successor->key, root->count = successor->count;
                // 应该删除successor节点，否则后续的删除只会减少重复数量
                successor->count = 1;
                root->right = remove(root->right, successor->key);
            }
        }
    }
    // 继续维护size，不写成 --root->size; 是因为value可能不在树中，从而可能未发生删除
    root->size = root->count + (root->left ? root->left->size : 0) +
                 (root->right ? root->right->size : 0);
    return root;
}
int pre(TreeNode *root, int x)
{ // 小于x 最大的数
    int ret = -INF;
    while (root != nullptr)
    {
        if (root->key < x)
            ret = max(ret, root->key), root = root->right;
        else if (root->key > x)
            root = root->left;
    }
    return ret;
}
int suf(TreeNode *root, int x)
{ // 大于x 最小的数
    int ret = INF;
    while (root != nullptr)
    {
        if (root->key < x)
            root = root->right;
        else if (root->key > x)
            ret = min(ret, root->key), root = root->left;
    }
    return ret;
}

int queryRank(TreeNode *root, int v) // v的排名 有+1
{
    if (root == nullptr)
        return 1;
    if (root->key == v)
        return (root->left ? root->left->size : 0) + 1;
    if (root->key > v)
        return queryRank(root->left, v);
    return queryRank(root->right, v) + (root->left ? root->left->size : 0) +
           root->count;
}
int querykth(TreeNode *root, int k) // 排名为k的点权值
{
    if (root == nullptr)
        return -INF;
    if (root->left)
    {
        if (root->left->size >= k)
            return querykth(root->left, k);
        if (root->left->size + root->count >= k)
            return root->key;
    }
    else
    {
        if (k <= root->count)
            return root->key;
    }
    return querykth(root->right,
                    k - (root->left ? root->left->size : 0) - root->count);
}
TreeNode *tr;
void solve()
{
    int n, op, x;
    cin >> n;
    tr = nullptr;
    while (n--)
    {
        cin >> op >> x;
        switch (op)
        {
        case 1:
            tr = insert(tr, x);
            break;
        case 2:
            tr = remove(tr, x);
            break;
        case 3:
            cout << queryRank(tr, x) << endl;
            break;
        case 4:
            cout << querykth(tr, x) << endl;
            break;
        case 5:
            cout << pre(tr, x) << endl;
            break;
        case 6:
            cout << suf(tr, x) << endl;
            break;
        default:
            cout << -1 << endl;
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}