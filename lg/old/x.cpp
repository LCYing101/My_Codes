
struct node {
    int l,r;
    int h;
}

node f[505][505];

bool vis[505][505];
void dfs(int x,int y) {
    vis[x][y] = 1;
    if( x == n ) {
        f[x][y].l = y;
        f[x][y].r = y;
    }

    for(int i=0;i< 4;i++ ) {
        nx,ny;
        if ( f[x][y].h <= f[nx][ny])
            continue;
        if( vis[nx][ny])  {
            update(x,y,nx,ny);
        }
        else  {
            dfs(nx,ny);
            update(x,y,nx,ny);
        }
    }

}
