#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

/////////////// log,调试用
#define __LOG_INFO__ "[" \
                         << "Ln " << __LINE__ << "]: "

#ifdef DEBUG
#define log(...)               \
    std::cerr << __LOG_INFO__; \
    __debug_with_arg_name(std::cerr, #__VA_ARGS__, __VA_ARGS__)
#else
#define log(...)
#endif

template <typename T1, typename... T2>
void __debug_with_arg_name(std::ostream &O, std::string args_str, T1 &&arg1)
{

    O << args_str << "=" << arg1 << '\n';
}

template <typename T1, typename... T2>
void __debug_with_arg_name(std::ostream &O, std::string args_str, T1 &&arg1, T2 &&...args)
{
    auto p1 = args_str.find_first_of(",");
    O << args_str.substr(0, p1) << "=" << arg1 << ',';
    __debug_with_arg_name(O, args_str.substr(p1 + 1), std::forward<T2>(args)...);
}
///////////////////////
int t, l, bl_cnt = 0;
stack<char> a[13];
char bl[105];
struct F
{
    char i;
    string x,y;
} f;
void pre()
{
    memset(bl, 0, sizeof(bl));
    bl_cnt = 0;
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> t;
    F3(num, 1, t)
    {
        bool err = 0;
        // log(num);
        pre(); // bl,bl_cnt清零
        ////////////小明复杂度猜想的翻译
        char o;
        int oo;
        cin >> l;
        cin>>o>>o>>o;
        if(o=='1') {oo=0;cin>>o;}
        else cin>>o>>oo>>o;
        ////////////
        F3(i, 1, l)
        { // 读行
            char test;
            cin >> test;
            if (test == 'F')
            {
                a[num].push('F');
                cin >> f.i >> f.x >> f.y;
                bl[++bl_cnt] = f.i;
                if (f.x == "n") // 进不去此循环和嵌套
                {
                    a[num].push('Q'); // Q代表结算复杂度,注意还有E要结尾
                }
                else if (f.y != "n" &&f.y >=f.x) // 进得去但此循环为常数
                {
                    a[num].push('U'); // w--
                }
                else if (f.y != "n" && f.x > f.y)
                { // 进不去
                    a[num].push('Q');
                }
                //////
            }
            else a[num].push('E');
        }
        ///结算
        int _max = 0, f_num = 0, e_num = 0, cnt = 0, f_crt = 0;
        while (!a[num].empty())
        {
            char t;
            t = a[num].top();
            a[num].pop();
            //////
            if (t == 'E')
            {
                e_num++;
                cnt++;
                f_crt = 0;
            }
            else if (t == 'F')
            {
                f_crt++;
                f_num++;
                // _max=max(cnt,_max);
                // cnt=0;
            }
            else if (t == 'U')
            {
                cnt--;
            }
            else if (t == 'Q')
            {
                cnt -= f_crt + 1;
                _max = max(cnt, _max);
                cnt = 0;
                f_crt = 0;
            }
            if (f_num == e_num && f_num != 0)
            {
                F3(i,bl_cnt-f_crt+1,bl_cnt){
                    F3(j,bl_cnt+1-f_crt,bl_cnt){
                        if(i==j) continue;
                        if(bl[i]==bl[j]) {err=1;cout<<"ERR"<<endl;break;}
                    }
                    if(err) break;
                    bl_cnt=bl_cnt-f_crt;
                }
                _max = max(cnt, _max);
                cnt = 0;
            }
            if (err) break;
            ///////
        }
        if(err) continue;
        if (f_num != e_num)
        {
            cout << "ERR" << endl;
            continue;
        }
        if (_max == oo)
            cout << "Yes" << endl;
        else
            cout << "No" << endl;
    }
    return 0;
}