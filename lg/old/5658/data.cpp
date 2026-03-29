#include <bits/stdc++.h>
using namespace std;

int main()
{
    std::random_device rd;
    std::default_random_engine rn(rd());
    int n = 6;
    for (int i = 1; i <= n; i++)
    {
        int x = rn() % 2;
        if (x == 1)
            cout << '(';
        else
            cout << ')';
    }
    return 0;
}