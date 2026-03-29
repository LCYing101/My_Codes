#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N,Q;
    cin >> N >> Q;

    vector<ll> X(N), Y(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i] >> Y[i];
    }

    vector<int> A(Q), B(Q);
    for (int j = 0; j < Q; ++j) {
        cin >> A[j] >> B[j];
        --A[j]; --B[j];  // 转为 0-based
    }

    // 排序所有怪物的索引，按极角升序 (ccw)
    vector<int> order(N);
    iota(order.begin(), order.end(), 0);

    auto polar_less = [&](int i, int j) -> bool {
        bool ui = (Y[i] > 0 || (Y[i] == 0 && X[i] > 0));
        bool uj = (Y[j] > 0 || (Y[j] == 0 && X[j] > 0));
        if (ui != uj) return ui;
        ll cr = X[i] * Y[j] - Y[i] * X[j];
        if (cr != 0) return cr > 0;
        return false;
    };

    sort(order.begin(), order.end(), polar_less);

    // 处理每个询问
    for (int q = 0; q < Q; ++q) {
        int a = A[q], bb = B[q];  // 注意避免与内置 b 冲突，用 bb
        bool pa_lt_pb = polar_less(a, bb);

        int cnt = 0;

        auto cmp = [&](int i, int t) { return polar_less(i, t); };

        if (!pa_lt_pb) {
            // 不跨 0： [angle_b, angle_a]
            auto itL = lower_bound(order.begin(), order.end(), bb, cmp);
            auto itR = upper_bound(itL, order.end(), a, cmp);
            cnt = itR - itL;
        } else {
            // 跨 0： [angle_b, max] + [min, angle_a]
            auto itL1 = lower_bound(order.begin(), order.end(), bb, cmp);
            cnt += order.end() - itL1;

            auto itR2 = upper_bound(order.begin(), order.end(), a, cmp);
            cnt += itR2 - order.begin();
        }

        cout << cnt << '\n';
    }

    return 0;
}