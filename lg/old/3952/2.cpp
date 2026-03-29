#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

//////// 常用宏
#define F(n) for(int i=1;i<=n;++i)
#define FF(i,n) for(int i=1;i<=n;++i)
#define F3(i,s,n) for(int i=s;i<=n;++i)

/////////////// log,调试用
#define __LOG_INFO__   "[" << "Ln " << __LINE__  << "]: "

#ifdef DEBUG
#define log(...) std::cerr << __LOG_INFO__ ; __debug_with_arg_name(std::cerr,#__VA_ARGS__,__VA_ARGS__)
#else
#define log(...)
#endif

template<typename T1,typename... T2>
void __debug_with_arg_name(std::ostream & O , std::string args_str, T1&& arg1)
{

    O << args_str<< "=" << arg1 <<  '\n';
}

template<typename T1,typename... T2>
void __debug_with_arg_name(std::ostream & O , std::string args_str, T1&& arg1,T2&&... args) 
{
    auto p1 = args_str.find_first_of(",");
    O << args_str.substr(0,p1) << "=" << arg1  << ',';
    __debug_with_arg_name(O, args_str.substr(p1+1),std::forward<T2>(args)...);
}
///////////////////////
const int maxn = 1e6+5,maxe = 1e6+5; //点与边的数量
int n,m;
/* 定义全局变量 */ 

std::string s1;
char s2[10000];

void init()
{
    cin >> n >> m;
}
int len;

int head;
int next_space(int &start,int &end){
    for(head; head < len;head++)
        if(s2[head] !=' ') break;
    start = head;
    for(head; head < len;head++)
        if(s2[head] ==' ') break;
    end = head-1;
}

int to_number(int s,int t){
    int res = 0;
    for(int i =s;i <=t;i++)
        res  = res*10 + s2[i]-'0';
    return res;
}

int main(int argc,char * argv[]){
    cin.sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    // init();
    cin >> n;

    while(n--) {
        cin >> m;
        cin >> s1;
        cin.getline(s2,sizeof(s2));
        while(m--){
            cin.getline(s2,sizeof(s2));
            len = strlen(s2);
            cout << s2 << '\n';
            while( head != len) {
                int s,t;
                next_space(s,t);
                if( head == len) 
            }

        }
    }

    return 0;
}