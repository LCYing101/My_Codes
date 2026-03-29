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
const int maxn = 1e5 + 5;
/* 定义全局变量 */
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
struct Node
{
    ll val, pri, sz;
    Node *l, *r;
    bool reverse;
    Node(ll v) : val(v), sz(1), pri(rng()), l(NULL), r(NULL), reverse(false) {}
};
class FHQ_treap
{
private:
    Node *root = NULL;
    int getsz(Node *p) { return p ? p->sz : 0; }
    void pushdown(Node *p)
    {
        if (!p || !p->reverse)
            return;
        swap(p->l, p->r);
        // Node *temp = p->l;
        // p->l = p->r,p->r = temp;
        if (p->l)
            p->l->reverse ^= 1;
        if (p->r)
            p->r->reverse ^= 1;
        p->reverse = false;
    }
    void upd(Node *p)
    {
        if (p)
            p->sz = 1 + getsz(p->l) + getsz(p->r);
    }

    void split(Node *p, ll size, Node *&a, Node *&b)
    {
        if (!p)
        {
            a = b = NULL;
            return;
        }
        if (p->reverse)
            pushdown(p);
        int l_size = getsz(p->l);
        if (l_size < size)
        {
            a = p;
            split(p->r, size - l_size - 1, p->r, b);
        }
        else
        {
            b = p;
            split(p->l, size, a, p->l);
        }
        upd(p);
    }

    Node *merge(Node *a, Node *b)
    {
        if (!a || !b)
            return b ? b : a;
        if (a->pri > b->pri)
        {
            pushdown(a);
            a->r = merge(a->r, b);
            upd(a);
            return a;
        }
        else
        {
            pushdown(b);
            b->l = merge(a, b->l);
            upd(b);
            return b;
        }
    }
    void ldr(Node *p)
    {
        if (!p)
            return;
        pushdown(p);
        ldr(p->l);
        cout << p->val << ' ';
        ldr(p->r);
    }

public:
    void insert(int val) { root = merge(root, new Node(val)); }
    void reverse(int l, int r)
    {
        Node *x, *y, *z;
        split(root, l - 1, x, y); // root -- x,y(y,z)
        split(y, r - l + 1, y, z);
        y->reverse ^= 1;
        root = merge(merge(x, y), z);
    }
    void output()
    {
        ldr(root);
        cout << endl;
    }
} fhq;
void solve()
{
    int n, m;
    cin >> n >> m;
    // 初始a[i] = i;
    F(n)
    fhq.insert(i);
    int l, r;
    while (m--)
    {
        cin >> l >> r;
        fhq.reverse(l, r);
    }
    fhq.output();
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}