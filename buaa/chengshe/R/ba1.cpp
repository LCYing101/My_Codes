#include <iostream>
#include <vector>
#include <map>
using namespace std;

map<pair<int, bool>, vector<int>> memo; // 记忆化存储

// 函数返回从状态state开始，处理k个环的操作序列
// isRemove为true表示要取下，false表示要放上
vector<int> solve(int k, int state, bool isRemove, int n) {
    if (k == 0) return {state};
    
    pair<int, bool> key = {k, isRemove};
    if (memo.count(key)) {
        vector<int> result = {state};
        vector<int> subSteps = memo[key];
        for (int step : subSteps) {
            result.push_back(step);
        }
        return result;
    }
    
    vector<int> steps;
    if (isRemove) {
        // 取下k连环
        if (k == 1) {
            steps = {state, state ^ 1};
        } else {
            vector<int> step1 = solve(k - 2, state, true, n);
            int state1 = step1.back();
            
            vector<int> step2 = {state1, state1 ^ (1 << (k - 1))};
            int state2 = step2.back();
            
            vector<int> step3 = solve(k - 2, state2, false, n);
            int state3 = step3.back();
            
            vector<int> step4 = solve(k - 1, state3, true, n);
            
            // 合并所有步骤
            steps = step1;
            steps.insert(steps.end(), step2.begin() + 1, step2.end());
            steps.insert(steps.end(), step3.begin() + 1, step3.end());
            steps.insert(steps.end(), step4.begin() + 1, step4.end());
        }
    } else {
        // 放上k连环
        if (k == 1) {
            steps = {state, state ^ 1};
        } else {
            vector<int> step1 = solve(k - 1, state, false, n);
            int state1 = step1.back();
            
            vector<int> step2 = solve(k - 2, state1, true, n);
            int state2 = step2.back();
            
            vector<int> step3 = {state2, state2 ^ (1 << (k - 1))};
            int state3 = step3.back();
            
            vector<int> step4 = solve(k - 2, state3, false, n);
            
            // 合并所有步骤
            steps = step1;
            steps.insert(steps.end(), step2.begin() + 1, step2.end());
            steps.insert(steps.end(), step3.begin() + 1, step3.end());
            steps.insert(steps.end(), step4.begin() + 1, step4.end());
        }
    }
    
    memo[key] = vector<int>(steps.begin() + 1, steps.end());
    return steps;
}

int main() {
    int n;
    cin >> n;
    
    int initial = (1 << n) - 1;
    vector<int> result = solve(n, initial, true, n);
    
    for (int state : result) {
        cout << state << endl;
    }
    
    return 0;
}
