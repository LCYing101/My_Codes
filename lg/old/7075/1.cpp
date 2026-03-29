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
bool BC_run(int y)
{
    if ((y - 1) % 4 == 0)
        return 1;
    else
        return 0;
}
bool AC_run(int y)
{
    if (y % 100 == 0 && y % 400 != 0)
        return 0;
    else if (y % 4 == 0)
        return 1;
    return 0;
}
///////////////////////month 平年
int month[15] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}, p_year = 365;
ll q, day;
/* 定义全局变量 */
void init()
{
    cin >> q;
}
void deal(bool AC, int crt_year, int crt_day)
{
    log(crt_day);
    int cnt = 1;
    if ((!AC && BC_run(crt_year)) || (AC && AC_run(crt_year))) // ac具体☞日历
        month[2] = 29;
    else
        month[2] = 28;
    while (1)
    {
        if (crt_day <= month[cnt] && !AC)
        {
            cout << crt_day << " " << cnt << " " << crt_year << " BC" << endl;
            return;
        }
        else if (crt_day <= month[cnt] && AC)
        {
            cout << crt_day << " " << cnt << " " << crt_year << endl;
            return;
        }
        crt_day -= month[cnt];
        cnt++;
    }
}
void BC(ll day)
{
    int s = day / 1461, y = day % 1461 + 1; // 下一年是4713-4s,大周期
    int crt_year = (4713 - 4 * s);          // 小周期
    if (y == 1461)
    {
        cout << "31 "
             << "12 " << crt_year - 3 << " BC" << endl;
        return;
    }
    while ((BC_run(crt_year) && y > 366) || (y > 365 && !BC_run(crt_year)))
    {
        if (BC_run(crt_year))
            y -= 366;
        else
            y -= 365;
        crt_year--;
    } // y 0~364
    deal(0, crt_year, y);
}
void AC(ll day)
{ // day=577736时 为儒略历最后一天1582,10，4
    if (day < 577737)
    {
        int crt_year = 1, s = day / 1461, y = day % 1461 + 1;
        crt_year += 4 * s;
        if (y == 1461)
        {
            cout << "31 "
                 << "12 " << crt_year + 3 << endl;
            return;
        }
        while ((BC_run(crt_year) && y > 366) || (y > 365 && !BC_run(crt_year)))
        {
            if (BC_run(crt_year))
                y -= 366;
            else
                y -= 365;
            crt_year++;
        } // y 0~364
        deal(1, crt_year, y);
    }
    else
    {
        day -= 577736; // day=0 1582,10,15
        if (day <= 77)
        {
            deal(1, 1582, 288 + day);
        }
        else
        {
            day -= 78; // day=0 1583,1,1
            int s = day / 146097, y = day % 146097 + 1;
            int crt_year = 1583 + 400 * s;
            if (y == 146097)
            {
                cout << "31 "
                     << "12 " << crt_year + 146096 << endl;
                return;
            }
            while ((BC_run(crt_year) && y > 366) || (y > 365 && !BC_run(crt_year)))
            {
                if (BC_run(crt_year))
                    y -= 366;
                else
                    y -= 365;
                crt_year++;
            } // y 0~364
            deal(1, crt_year, y);
        }
    }
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(q)
    {
        cin >> day;
        if (day < 1721424)
            BC(day);
        else
            AC(day - 1721423); // 公元1年1月1日为第一天
    }
    return 0;
}