#include <iostream>
using namespace std;
const int maxn = 1e5 + 5;
int q[maxn], h = 0, t = -1;
bool empty()
{
    return h > t;
}
void pop()
{
    h++;
}
void push(int x)
{
    q[++t] = x;
}
int front()
{
    return q[h];
}
int main()
{
    int n, opt, x;
    cin >> n;
    while (n--)
    {
        cin >> opt;
        switch (opt)
        {
        case 1:
            cin >> x;
            push(x);
            break;
        case 2:
            if (empty())
                cout << "ERR_CANNOT_POP" << endl;
            else
                pop();
            break;
        case 3:
            if (empty())
                cout << "ERR_CANNOT_QUERY" << endl;
            else
                cout << front() << endl;
            break;
        case 4:
            if (empty())
                cout << 0 << endl;
            else
                cout << t - h + 1 << endl;
            break;
        default:
            cout << '?' << endl;
        }
    }
}
// 64 位输出请用 printf("%lld")