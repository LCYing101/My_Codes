#include <stdio.h>
#include <stdlib.h>
#define int long long
long long deal(int n, long long m, int arr[]) {
    long long count = 0;
    for (int i = 0; i < n - 2; i++) {
        int j = i + 1;
        int k = n - 1;
        while (j < k) {
            long long sum = (long long)arr[i] + arr[j] + arr[k];
            
            if (sum == m) {
                if (arr[j] == arr[k]) {
                    int cnt = k - j + 1;
                    count += (long long)cnt * (cnt - 1) / 2;
                    break;
                } else {
                    int left_count = 1;
                    int right_count = 1;
                    while (j + 1 < k && arr[j] == arr[j + 1]) {
                        left_count++;
                        j++;
                    }
                    while (k - 1 > j && arr[k] == arr[k - 1]) {
                        right_count++;
                        k--;
                    }
                    
                    count += (long long)left_count * right_count;
                    j++;
                    k--;
                }
            } else if (sum < m) {
                j++;
            } else {
                k--;
            }
        }
    }
    return count;
}
signed main() {
    int n;
    long long m;
    scanf("%lld %lld", &n, &m);
    int *arr = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%lld", &arr[i]);
    }
    long long result = deal(n, m, arr);
    printf("%lld\n", result);
    return 0;
}
