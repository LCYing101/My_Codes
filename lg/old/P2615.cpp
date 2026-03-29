#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl

int n,m[50][50];

void init()
{
    cin>>n;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    m[1][n/2+1]=1;
    int lastx=1,lasty=n/2+1;
    F(i,2,n*n){
        if(lastx==1){
            if(lasty==n){
                m[lastx+1][lasty]=i;
                lastx+=1;
            }
            else {
                m[n][lasty+1]=i;
                lastx=n;
                lasty+=1;
            }
        }
        else if(lasty==n){
            m[lastx-1][1]=i;
            lastx=lastx-1;
            lasty=1;
        }
        else{
            if(m[lastx-1][lasty+1]==0){
                m[lastx-1][lasty+1]=i;
                lastx-=1;lasty+=1;
            }
            else {
                m[lastx+1][lasty]=i;
                lastx+=1;
            }
        }
    }
    F(i,1,n){
    F(j,1,n)
    cout<<m[i][j]<<" ";
    cout<<endl;
    }
    return 0;
}