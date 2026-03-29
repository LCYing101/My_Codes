#include <bits/stdc++.h>
using namespace std;
typedef  long long ll;

const int maxn = 1e6+5;
const int inf = 0x7f7f7f7f;
const int ninf = -0x7f7f7f7f;
const ll llninf = -0x7f7f7f7f7f7f7f7f;

int n,m,q;

int a[maxn]; // 存a数组
int at[maxn]; // 修改值的a数组

int idx=0;
long long ans = -0x7f7f7f7f7f7f7f7f; //选一人最大的ans

void upd_ans(long long v)
{
    if( ans < v) ans = v;
}


struct node {
    int m1,m2; //最大值,最小值
    node()
    : m1{ninf},m2{inf}
    {}

    void operator=(int i ) {
        m1 = i;
        m2 = i;
    }
};

std::ostream & operator<<(std::ostream & os,node & a) {
    os << a.m1 << " " <<  a.m2 << "\n";
    return os;
}

inline int lp(int p)        { return p<<1;     }
inline int rp(int p)        { return (p<<1)|1; }
inline int mid(int l,int r) { return (l+r)>>1; }

//用来求a的值
template<typename T=int,int N = maxn>
struct sgt_point{
    T tr[N*4+5];

    using pushup_func_ptr = void (*)(T *,int);
    using init_ret_ptr = void (*)(T&);
    using update_ret_ptr = void (*)(T&,T&);
    pushup_func_ptr pushup_func;
    init_ret_ptr init_ret;
    update_ret_ptr update_ret;

    inline void pushup(int p){
        pushup_func(tr,p);
    }

    void build(int l,int r,int p){
        if( l == r ) {
            tr[p] = at[++idx];
            return;
        }
        int m = mid(l,r);
        build(l,m,lp(p));
        build(m+1,r,rp(p));
        pushup(p);
    }

    T query(int L,int R,int l,int r,int p){
        if( L <=l && r<=R ) {
            return tr[p];
        }
        int m = mid(l,r);
        T ret;
        init_ret(ret); //初始ret
        if( L <= m ) {
            T t = query(L,R,l,m,lp(p));
            update_ret(ret,t);
        }
        if( R >=m+1)
        {
            T t = query(L,R,m+1,r,rp(p));
            update_ret(ret,t);
        }
        return ret;
    }
};


sgt_point<node> sgt_a; //求a的最值
sgt_point<node> sgt_b; //求b的最值
sgt_point<int> sgt_a_min_positive; // 求a的最小正值
sgt_point<int> sgt_a_max_negative; // 求a的最大负值


void push_up_node(node * tr,int p) {
    tr[p].m1 = std::max(tr[lp(p)].m1,tr[rp(p)].m1);
    tr[p].m2 = std::min(tr[lp(p)].m2,tr[rp(p)].m2);
}

void init_node(node & a) {
    a.m1 = ninf; a.m2 = inf;
}

void update_node_ret(node &ret,node & v) {
    if( ret.m1 < v.m1) ret.m1 = v.m1;
    if( ret.m2 > v.m2) ret.m2 = v.m2;
}
// ------------- 最小正值

void push_up_min_posi(int * tr,int p) {
    tr[p] = std::min(tr[lp(p)],tr[rp(p)]);
}

void init_min_posi(int &a) {
    a = inf;
}

void update_min_posi(int & ret, int & v) {
    if( ret > v) ret = v;
}
// ------------- 最大负值

void push_up_max_neg(int * tr,int p) {
    tr[p] = std::max(tr[lp(p)],tr[rp(p)]);
}

void init_max_neg(int &a) {
    a = ninf;
}

void update_max_neg(int & ret, int & v) {
    if( ret < v) ret = v;
}


void init() {
    sgt_a.pushup_func = sgt_b.pushup_func = push_up_node;
    sgt_a.init_ret = sgt_b.init_ret = init_node;
    sgt_a.update_ret = sgt_b.update_ret = update_node_ret;

    sgt_a_min_positive.pushup_func = push_up_min_posi;
    sgt_a_min_positive.init_ret = init_min_posi;
    sgt_a_min_positive.update_ret = update_min_posi;

    sgt_a_max_negative.pushup_func = push_up_max_neg;
    sgt_a_max_negative.init_ret = init_max_neg;
    sgt_a_max_negative.update_ret = update_max_neg;

    cin >> n >> m >> q;
    for(int i = 1;i <= n ;++i ) // i: 1->n
    {
        cin >> a[i];
        at[i] = a[i];
    }
    idx=0;
    sgt_a.build(1,n,1); //建立a的求最值

    for(int i = 1;i <= n ;++i ) // 创建一个求最小正值
    {
        at[i] = a[i];
        //所有的负数,都改成inf
        if( at[i] < 0 ) at[i] = inf;
    }
    idx = 0;
    sgt_a_min_positive.build(1,n,1);


    for(int i = 1;i <= n ;++i ) // 创建一个求最大负值
    {
        at[i] = a[i];
        //所有的正数,都改成ninf
        if( at[i] >= 0 ) at[i] = ninf;
    }
    idx = 0;
    sgt_a_max_negative.build(1,n,1);

    //读取b数组
    for(int i = 1;i <= m ;++i ) // i: 1->n
    {
        cin >> at[i];
    }
    idx=0;
    sgt_b.build(1,m,1); //建立b的求最值
}

int main (int argc, char *argv[]) {
    init();
    for(int i = 1;i <= q ;++i ) // i: 1->p
    {
        int l1,r1;
        int l2,r2;
        cin >> l1 >> r1 >> l2 >> r2;

        node bm = sgt_b.query(l2,r2,1,m,1); //b的最值
        // cout << bm ;
        ans = llninf; //选一人最大的ans
        
        node ba = sgt_a.query(l1,r1,1,n,1);
        //最大正值
        if( ba.m1 >= 0) {
            if( bm.m2 >= 0) // b min >= 0
                upd_ans((ll)ba.m1 * (ll)bm.m2);
        }

        if( ba.m2 <0 ) { // a 选最小负值
            if ( bm.m1 <= 0 )
                upd_ans( (ll)ba.m2 * (ll)bm.m1);
        }

        // a选最大负值
        int t = sgt_a_max_negative.query(l1,r1,1,n,1);
        if( t != ninf) { //存在最大负值
            if( bm.m1 >= 0)
                upd_ans( ll(t) * ll(bm.m1) );
        }
        // a选最小正值
        t = sgt_a_min_positive.query(l1,r1,1,n,1);
        if( t != inf) {
            if(bm.m2 < 0)
                upd_ans( ll(t) * ll(bm.m2) );
        }
        cout << ans << "\n";
    }

    // cout << t.m1 << "\n";
    // cout << t.m2;
    // for(int i =1;i<=3;i++) {
    //     cout << sgt_b.tr[i];
    // }


    return 0;
}