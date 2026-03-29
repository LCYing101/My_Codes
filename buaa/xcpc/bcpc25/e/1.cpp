#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////
const int maxn = 1e6 + 5;
int a[maxn];
/* 定义全局变量 */
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
struct Node
{
    ll val,pri;
    int cnt;
    Node *l, *r;
    Node(ll v) : val(v), cnt(1), pri(rng()), l(NULL), r(NULL) {}
};
struct FHQ_treap
{
    Node *root = NULL;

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
    }

    Node *merge(Node *a, Node *b)
    {
        if (!a || !b)
            return b ? b : a;
        if (a->pri > b->pri)
        {
            a->r = merge(a->r, b);
            return a;
        }
        else
        {
            b->l = merge(a, b->l);
            return b;
        }
    }

    void insert(ll x)
    {
        Node *l, *r;
        split(root, x, l, r);
        Node *m, *mm;
        split(l, x - 1, m, mm);
        if (mm)
        {
            mm->cnt++;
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
            root = merge(merge(m, mm), r);
        }
        else
        {
            root = merge(m, r);
        }
    }
    int get_min(){
        Node *t = root;
        while(t->l != nullptr)
        t = t->l;
        return t->val;
    }
    int get_max(){
        Node *t = root;
        while(t->r != nullptr)
        t = t->r;
        return t->val;
    }
    bool empty(){
        return root == nullptr;
    }
    void op(){
        int _max = get_max(),_min = get_min();
        remove(_max);
        if(_max == _min)
        return;
        insert(_max-_min); 
    }
} tr;
void solve()
{
    int n,cnt=0;
    cin >> n;
    F(n) cin >> a[i],tr.insert(a[i]);
    while(!tr.empty()){
        tr.op();
        cnt++;
    }
    cout << cnt << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}