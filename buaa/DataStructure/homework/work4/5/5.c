#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
#define MAX_N 1000005
ll qread()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
int arrivals[MAX_N];
int types[MAX_N];
int arr_time[MAX_N];
int ans[MAX_N];

typedef struct {
    int busy;         
    int rem;          
} Window;

Window win[5];  

int main() {
    int n_cycles = qread();
    
    int total_customers = 0;
    
    for(int i = 1; i <= n_cycles; i++) {
        arrivals[i] = qread();
        total_customers += arrivals[i];
    }
    
    for(int i = 1; i <= total_customers; i++) {
        types[i] = qread();
    }
    
    int head = 1, tail = 1; 
    int t = 1;            
    int active = 3;       
    int served = 0;       
    
    while (served < total_customers) {
        for(int i = 0; i < 5; i++) {
            if(win[i].busy) {
                win[i].rem--;
                if(win[i].rem == 0) {
                    win[i].busy = 0;
                }
            }
        }
        
        if (t <= n_cycles) {
            for (int i = 0; i < arrivals[t]; i++) {
                arr_time[tail++] = t;
            }
            
            int Q = tail - head;
            while (active < 5 && Q >= 7 * active) {
                active++;
            }
        }
        
        for (int i = 0; i < active; i++) {
            if (!win[i].busy && head < tail) {
                int c_id = head++;           
                ans[c_id] = t - arr_time[c_id]; 
                win[i].busy = 1;
                win[i].rem = types[c_id];    
                served++;
            }
        }
        int Q = tail - head; 

        while (active > 3 && Q < 7 * active) {
            active--;
        }
        
        t++; 
    }
    
    for (int i = 1; i <= total_customers; i++) {
        printf("%d : %d\n", i, ans[i]);
    }
    
    return 0;
}