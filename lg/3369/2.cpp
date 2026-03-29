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
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
struct TreeNode
{
    int key, size, count, height;
    TreeNode *left, *right;

    TreeNode(int value) : key(value), size(1), count(1), height(1),
                          left(nullptr), right(nullptr) {}
};

class AVLTree
{
private:
    TreeNode *root;

    // 获取高度
    int getHeight(TreeNode *node)
    {
        return node ? node->height : 0;
    }

    // 获取平衡因子（左 - 右）
    int getBalance(TreeNode *node)
    {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    // 更新 size 和 height
    void update(TreeNode *node)
    {
        if (!node)
            return;
        node->size = node->count +
                     (node->left ? node->left->size : 0) +
                     (node->right ? node->right->size : 0);
        node->height = max(getHeight(node->left), getHeight(node->right)) + 1;
    }

    // 右旋 (LL)
    TreeNode *rightRotate(TreeNode *y)
    {
        TreeNode *x = y->left,*T2 = x->right;

        x->right = y;
        y->left = T2;

        update(y);
        update(x);

        return x;
    }

    // 左旋 (RR)
    TreeNode *leftRotate(TreeNode *x)
    {
        TreeNode *y = x->right,*T2 = y->left;

        y->left = x;
        x->right = T2;

        update(x);
        update(y);

        return y;
    }

    // 平衡调整
    TreeNode *balance(TreeNode *node)
    {
        update(node); // 先更新 size 和 height
        int bal = getBalance(node);

        // LL
        if (bal > 1 && getBalance(node->left) >= 0)
        {
            return rightRotate(node);
        }
        // LR
        if (bal > 1 && getBalance(node->left) < 0)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        // RR
        if (bal < -1 && getBalance(node->right) <= 0)
        {
            return leftRotate(node);
        }
        // RL
        if (bal < -1 && getBalance(node->right) > 0)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node; // 已平衡
    }

    // 插入
    TreeNode *insert(TreeNode *node, int value)
    {
        if (node == nullptr)
        {
            return new TreeNode(value);
        }

        if (value < node->key)
        {
            node->left = insert(node->left, value);
        }
        else if (value > node->key)
        {
            node->right = insert(node->right, value);
        }
        else
        {
            node->count++;
            update(node);
            return node;
        }

        return balance(node); // 插入后平衡
    }

    // 删除
    TreeNode *remove(TreeNode *node, int value)
    {
        if (node == nullptr)
            return node;

        if (value < node->key)
            node->left = remove(node->left, value);
        else if (value > node->key)
            node->right = remove(node->right, value);
        else
        {
            if (node->count > 1)
            {
                node->count--;
                update(node);
                return node;
            }
            else
            {
                if (node->left == nullptr || node->right == nullptr)
                {
                    TreeNode *temp = node->left ? node->left : node->right;
                    node = temp == nullptr ? nullptr : temp;
                    delete temp;
                }
                else
                {
                    TreeNode *successor = findMinNode(node->right);
                    node->key = successor->key;
                    node->count = successor->count;
                    successor->count = 1; // 准备删除
                    node->right = remove(node->right, successor->key);
                }
            }
        }

        if (node == nullptr)
            return node;

        return balance(node); // 删除后平衡
    }

    TreeNode *findMinNode(TreeNode *node)
    {
        while (node && node->left)
            node = node->left;
        return node;
    }

public:
    AVLTree() : root(nullptr) {}

    void insert(int value) { root = insert(root, value); }

    void remove(int value) { root = remove(root, value); }

    int pre(int x)
    { // 小于x的最大值
        int ret = -INF;
        TreeNode *cur = root;
        while (cur)
        {
            if (cur->key < x)
                ret = max(ret, cur->key), cur = cur->right;
            else
                cur = cur->left;
        }
        return ret;
    }

    int suf(int x)
    { // 大于x的最小值
        int ret = INF;
        TreeNode *cur = root;
        while (cur)
        {
            if (cur->key > x)
                ret = min(ret, cur->key), cur = cur->left;
            else
                cur = cur->right;
        }
        delete cur;
        return ret;
    }

    int queryRank(int v)
    { // v 的排名（从1开始）
        int rank = 1;
        TreeNode *cur = root;
        while (cur)
        {
            if (cur->key == v)
                return rank + (cur->left ? cur->left->size : 0);
            else if (cur->key > v)
                cur = cur->left;
            else
                rank += (cur->left ? cur->left->size : 0) + cur->count, cur = cur->right;
        }
        delete cur;
        return rank;
    }

    int querykth(int k)
    { // 第k小的数
        TreeNode *cur = root;
        while (cur)
        {
            int left_size = cur->left ? cur->left->size : 0;
            if (k <= left_size)
                cur = cur->left;
            else if (k <= left_size + cur->count)
                return cur->key;
            else
                k -= left_size + cur->count, cur = cur->right;
        }
        delete cur;
        return root->key; // 不存在
    }
} avltr;

void solve()
{
    int n, op, x;
    cin >> n;
    while (n--)
    {
        cin >> op >> x;
        switch (op)
        {
        case 1:
            avltr.insert(x);
            break;
        case 2:
            avltr.remove(x);
            break;
        case 3:
            cout << avltr.queryRank(x) << endl;
            break;
        case 4:
            cout << avltr.querykth(x) << endl;
            break;
        case 5:
            cout << avltr.pre(x) << endl;
            break;
        case 6:
            cout << avltr.suf(x) << endl;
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