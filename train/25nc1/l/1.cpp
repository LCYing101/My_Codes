#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
struct Node
{
    ll val, pri;
    int cnt, sz;
    Node *l, *r;
    Node(ll v) : val(v), cnt(1), sz(1), pri(rng()), l(NULL), r(NULL) {}
};
struct FHQ_treap
{
    Node *root = NULL;

    int getsz(Node *p) { return p ? p->sz : 0; }

    void upd(Node *p)
    {
        if (p)
            p->sz = p->cnt + getsz(p->l) + getsz(p->r);
    }

    void split(Node *p, ll v, Node *&a, Node *&b)
    {
        if (!p)
        {
            a = b = NULL;
            return;
        }
        if (p->val <= v)
        {
            a = p;
            split(p->r, v, p->r, b);
        }
        else
        {
            b = p;
            split(p->l, v, a, p->l);
        }
        upd(p);
    }

    Node *merge(Node *a, Node *b)
    {
        if (!a || !b)
            return b ? b : a;
        if (a->pri > b->pri)
        {
            a->r = merge(a->r, b);
            upd(a);
            return a;
        }
        else
        {
            b->l = merge(a, b->l);
            upd(b);
            return b;
        }
    }

    void insert(ll x)
    {
        Node *l, *r;
        split(root, x, l, r);
        Node *m, *mm;
        split(l, x - 1, m, mm);
        /*
        先split(root, x) → l (≤x), r (>x)
        再split(l, x-1) → m (≤x-1), mm (=x的部分)
        若mm存在：cnt++
        否则新建节点（cnt=1）
        合并回：merge(m, mm/nw), 再merge与r
        */
        if (mm)
        {
            mm->cnt++;
            upd(mm);
            root = merge(merge(m, mm), r);
        }
        else
        {
            Node *nw = new Node(x);
            root = merge(merge(m, nw), r);
        }
    }

    void remove(ll x)
    {
        Node *l, *r;
        split(root, x, l, r);
        Node *m, *mm;
        split(l, x - 1, m, mm);
        if (mm && mm->cnt > 1)
        {
            mm->cnt--;
            upd(mm); // mm.size--;
            root = merge(merge(m, mm), r);
        }
        else
        {
            root = merge(m, r);
        }
    }

    ll _rank(ll x)
    { // 操作3: 比x小的个数 + 1
        Node *l, *r;
        split(root, x - 1, l, r);
        ll res = (ll)getsz(l) + 1;
        root = merge(l, r);
        return res;
    }

    ll kth(int k)
    { // 操作4: 第k位的数 (1-based)
        Node *p = root;
        while (p)
        {
            int ls = getsz(p->l);
            if (k <= ls)
            {
                p = p->l;
            }
            else if (k <= ls + p->cnt)
            {
                return p->val;
            }
            else
            {
                k -= ls + p->cnt;
                p = p->r;
            }
        }
        return -INF; // 不存在 (但题目中操作4保证存在)
    }

    ll pred(ll x)
    { // 操作5: 前驱 (小于x的最大数), 保证存在
        Node *l, *r;
        split(root, x - 1, l, r);
        // if (!l)
        // {
        //     root = merge(l, r);
        //     return -INF; // 不应发生
        // }
        Node *p = l;
        while (p->r)
            p = p->r;
        ll res = p->val;
        root = merge(l, r);
        return res;
    }

    ll succ(ll x)
    { // 操作6: 后继 (大于x的最小数), 保证存在
        Node *l, *r;
        split(root, x, l, r);
        // if (!r)
        // {
        //     root = merge(l, r);
        //     return INF; // 不应发生
        // }
        Node *p = r;
        while (p->l)
            p = p->l;
        ll res = p->val;
        root = merge(l, r);
        return res;
    }
    void clear(Node* &p) {
        if (!p) return;
        clear(p->l);
        clear(p->r);
        delete p;
        p = NULL;
    }
} tr;

void solve()
{
    tr.clear(tr.root);
    int n, q;
    cin >> n >> q;
    VI a(n + 1);
    F(n) cin >> a[i], tr.insert(a[i]);

    int p, v;
    F3(i, 1, q)
    {
        cin >> p >> v;
        tr.remove(a[p]);
        a[p] += v;
        tr.insert(a[p]);
        int M = n - n / 2 + 1;
        int V = tr.kth(M);
        int ans = tr._rank(V) - 1;
        cout << ans << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}