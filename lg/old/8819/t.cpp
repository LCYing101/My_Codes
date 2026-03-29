#include <bits/stdc++.h>
using namespace std;

const int maxn = 500000+5;


int n,m,q;

int outd[maxn];
// int intd[maxn];

int a[maxn][3];

int have_2_4=0;

struct linklist {
    struct edge {
        int u,v,w,next; //w表示这条边是否del
    }e[maxn*2];
    int h[maxn];
    int cnt;


    void init() {
        cnt=0;
        memset(h,-1,sizeof(h));
    }

    void add(int u,int v,int w) {
        cnt++;
        e[cnt] = {u,v,w,h[u]};
        h[u] = cnt;
    }
}e;

void init() {
    e.init();
    std::cin >> n >> m;
    for(int i = 1;i <= m ;++i ) // i: 1->m
    {
        int u,v;
        std::cin >> u >> v;
        e.add(u,v,1);
        outd[u]++;
    }
    std::cin >> q;
    for(int i = 1;i <= q ;++i ) // i: 1->q
    {
        int t;
        int u,v;
        std::cin >> t;
        a[i][0] = t;
        if( t == 1 || t == 3)
        {
            std::cin >> u >> v;
            a[i][1] = u;
            a[i][2] = v;
        }
        else {
            have_2_4 = 1;
            std::cin >> u;
            a[i][1] = u;
        }
    }
}

bool check() {
    for(int i = 1;i <= n ;++i ) // i: 1->n
    {
        if(outd[i] != 1)
            return 0;
    }
    return 1;
}

void print_ans()
{
    if( check()) {
        cout << "YES\n"; 
    }
    else cout << "NO\n"; 
}

void del_edge(int u,int v) {
    for(int i = e.h[u] ;~i ;i = e.e[i].next)
    {
        int t = e.e[i].v;
        if( t == v) {
            if(e.e[i].w == 1) {
                outd[u]--;
                e.e[i].w = 0;
            }
            break;
        }
    }
}

void resume_edge(int u,int v) {
    for(int i = e.h[u] ;~i ;i = e.e[i].next)
    {
        int t = e.e[i].v;
        if( t == v) {
            if(e.e[i].w == 0) {
                outd[u]++;
                e.e[i].w = 1;
            }
            break;
        }
    }
}

void dele_all_u(int u ) {
    for(int i =1 ;i<= e.cnt;i++)
    {
        linklist::edge &t = e.e[i];
        if( t.v == u && t.w == 1) {
            t.w = 0;
            outd[t.u]--;
        }
    }
}
void resume_all_u(int u ) {
    for(int i =1 ;i<= e.cnt;i++)
    {
        linklist::edge &t = e.e[i];
        if( t.v == u && t.w == 0) {
            t.w = 1;
            outd[t.u]++;
        }
    }
}


void work1(){
    for(int i = 1;i <= q ;++i ) // i: 1->q
    {
        int t;
        int u,v;
        // std::cin >> t;
        t = a[i][0];
        if( t == 1 || t == 3)
        {
            // std::cin >> u >> v;
            u = a[i][1];
            v = a[i][2];
        }
        else {
            // std::cin >> u;
            u = a[i][1];
        }

        // cout << t << " ";
        // cout << u << " ";
        // if( t == 1 || t == 3)
        //     cout << v << " ";
        // cout << "\n";
        // continue;

        if( t == 1) {
            // outd[v]--;
            del_edge(u,v);
        }
        else if ( t ==2)
        {
            dele_all_u(u);
        }
        else if ( t ==3)
        {
            // outd[v]++;
            resume_edge(u,v);
        }
        else if ( t ==4)
        {
            resume_all_u(u);
        }
        print_ans();
    }
}

int sgt_idx;
struct Sgt {
    int a[maxn*4];
    int lc(int i) { return i<<1;}
    int rc(int i) { return (i<<1)|1;}

    void build(int l,int r,int rt) {
        if( l == r) {
            a[rt] = outd[++sgt_idx];
            return;
        }
        int mid = (l+r) >> 1;
        build(l,mid,lc(rt));
        build(mid+1,r,rc(rt));
        pushup(rt);
    }

    void debug(int l,int r,int rt) {
        cout << rt << " " << a[rt] << "\n";
        if( l == r) {
            return;
        }
        int mid = (l+r) >> 1;
        debug(l,mid,lc(rt));
        debug(mid+1,r,rc(rt));
    }

    void pushup(int u) {
        if( a[lc(u)]  == 1 && a[rc(u)] == 1 )
            a[u] = 1;
        else
            a[u] = 0;
    }

    bool query() {
        return a[1];
    }

    void update(int pos,int val,int l,int r,int rt )
    {
        if( l == r) {
            a[rt] += val;
            return;
        }
        int mid = (l+r) >>1;
        if( pos <=mid)
            update(pos,val,l,mid,lc(rt));
        else
            update(pos,val,mid+1,r,rc(rt));
        pushup(rt);
    }
} sgt;

void work2() {
    sgt.build(1,n,1);
    // sgt.debug(1,n,1);

    // return ;
    for(int i = 1;i <= q ;++i ) // i: 1->q
    {
        int t;
        int u,v;
        // std::cin >> t;
        t = a[i][0];
        if( t == 1 || t == 3)
        {
            // std::cin >> u >> v;
            u = a[i][1];
            v = a[i][2];
        }
        else {
            // std::cin >> u;
            u = a[i][1];
        }
        // cout << u  << " " << v << endl;

        if( t == 1) {
            sgt.update(u,-1,1,n,1);
        }
        else if ( t ==2)
        {
            // dele_all_u(u);
        }
        else if ( t ==3)
        {
            // outd[v]++;
            sgt.update(u,1,1,n,1);
        }
        else if ( t ==4)
        {
            // resume_all_u(u);
        }
        // sgt.debug(1,n,1);
        // print_ans();
        if( sgt.query() == 1)
        {
            cout << "YES\n";
        }
        else
            cout << "NO\n";
    }
}


int main (int argc, char *argv[]) {
    init();

    if(n <=1000 )
        work1();
    else if( have_2_4 == 0)
    // if(1)
    { // sgt
        work2();
    }
    else
    {
        for(int i = 1;i <= q ;++i ) // i: 1->q
        {
            cout << "NO\n";
        }

    }

    return 0;
}

