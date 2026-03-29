#include <iostream> 
#include <string> 
#include <vector> 

using namespace std; 

int f(const string &s, const string &t)  // s = abcde , t = fg
{ 
    int n = s.length(), m = t.length(); // n = 5, m = 2

    vector<int> shift(128, m + 1); 

    int i, j;

    for (j = 0; j < m; j++) // shift 记录t字符串每个元素的出现位置
        shift[t[j]] = m - j;

    for (i =0; i<= n - m; i += shift[s[i + m]]){
        j =0;
        while(j < m && s[i +j] == t[j]) j++;
        if (j == m) return i;
    }

    return -1;
}

int main()
{
    string a ,b;
    cin >> a >> b;
    cout << f(a, b) << endl;
    return 0;
}


shift['2'] = 1

GoodLuckCsp2022   22
0123456789abcde

i = 0 ，i = shift[s[0+m / 2]] ==0+ m+1 = 3

3 =  i += shift[s[3+ m / 5]] = 3+ m+1 = 3+3 = 6

baaabaaabaaabaaaa
aaaa

baaabaaabaaabaaaa
     aaaa


baaabaaabaaabaaaa
      aaaa

baaabaaabaaabaaaa
       aaaa

baaabaaabaaabaaaa
        aaaa

baaabaaabaaabaaaa
        aaaa