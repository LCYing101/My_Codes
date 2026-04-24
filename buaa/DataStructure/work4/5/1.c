#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
// 定义客户结构体
typedef struct
{
    int id;          // 客户序号
    int type;        // 业务类型(即所需时间周期数)
    int arrive_time; // 到达时间
} Customer;

int main()
{
    int n;
    scanf("%d", &n);
    int *arrivals = (int *)malloc(sizeof(int) * (n + 1));
    int total_cust = 0;
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &arrivals[i]);
        total_cust += arrivals[i];
    }
    int *types = (int *)malloc(sizeof(int) * (total_cust + 1));
    for (int i = 1; i <= total_cust; i++)
        scanf("%d", &types[i]);
    int *ans = (int *)malloc(sizeof(int) * (total_cust + 1));
    Customer *queue = (Customer *)malloc(sizeof(Customer) * (total_cust + 1));
    int head = 0, tail = 0;

    // 窗口剩余服务时间，0表示空闲
    int window_time[5] = {0};
    int W = 3;        // 初始激活的窗口数
    int t = 1;        // 当前时间周期
    int cust_idx = 1; // 下一个到达客户的全局序
    int served = 0;   // 已服务客户数号
    while (served < total_cust)
    {
        for (int i = 0; i < W; i++)
            if (window_time[i] > 0)
                window_time[i]--;

        // 2. 新客户到达 窗口增加
        int arr = t <= n ? arrivals[t] : 0;
        for (int i = 0; i < arr; i++)
        {
            queue[tail].id = cust_idx;
            queue[tail].type = types[cust_idx];
            queue[tail].arrive_time = t;
            tail++;
            cust_idx++;
        }
        int Q = tail - head;
        while (t <= n && W < 5 && Q >= W * 7)
            W++;

        // 3. 客户分配及窗口减少策略
        bool assigned;
        do
        {
            assigned = 0;
            int Q = tail - head;
            for (int i = 0; i < W; i++)
            {
                if (window_time[i] == 0 && Q > 0)
                {
                    // 找到空闲窗口，取出队首客户
                    Customer c = queue[head++];
                    ans[c.id] = t - c.arrive_time; // 记录等待周期数
                    window_time[i] = c.type;       // 窗口开始服务，重置倒计时
                    served++;
                    assigned = 1;
                    Q = tail - head;

                    // 有客户接受服务后，排队人数减少，马上判断是否可以减少额外窗口
                    while (W > 3 && Q < (W - 1) * 7)
                        W--;
                    break;
                }
            }
        } while (assigned);
        t++;
    }

    for (int i = 1; i <= total_cust; i++)
        printf("%d : %d\n", i, ans[i]);
    return 0;
}