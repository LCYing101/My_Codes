#include <iostream>
#include <vector>
#include <cmath>
#include <set>
#include <random>
#include <chrono>

using namespace std;

struct Point {
    int x, y;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, r;
    if (!(cin >> n >> r)) return 0;

    vector<Point> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i].x >> p[i].y;
    }
    int dy_step = ceil(r * sqrt(3.0));
    int dx_step = 2 * r;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> dist_x(0, dx_step - 1);
    uniform_int_distribution<int> dist_y(0, dy_step - 1);

    set<pair<int, int>> best_circles;
    while (true) {
        int dx = dist_x(rng);
        int dy = dist_y(rng);

        int covered_count = 0;
        set<pair<int, int>> current_circles;

        for (const auto& pt : p) {
            bool covered = false;
            int y_rel = pt.y - dy;
            int i_approx = round((double)y_rel / dy_step);
            for (int i = i_approx - 2; i <= i_approx + 2; ++i) {
                int cy = i * dy_step + dy;
                if (abs(pt.y - cy) > r) continue;

                int x_offset = (abs(i) % 2 == 1) ? r : 0;
                int x_rel = pt.x - dx - x_offset;
                
                int j_approx = round((double)x_rel / dx_step);

                for (int j = j_approx - 2; j <= j_approx + 2; ++j) {
                    int cx = j * dx_step + x_offset + dx;
                    if (abs(pt.x - cx) > r) continue;
                    long long dist2 = 1LL * (pt.x - cx) * (pt.x - cx) + 1LL * (pt.y - cy) * (pt.y - cy);
                    
                    if (dist2 <= 1LL * r * r) {
                        current_circles.insert({cx, cy});
                        covered = true;
                        break;
                    }
                }
                if (covered) break;
            }
            if (covered) {
                covered_count++;
            }
        }
        if (covered_count * 100 >= 89 * n) {
            best_circles = current_circles;
            break;
        }
    }

    cout << best_circles.size() << "\n";
    for (auto c : best_circles) {
        cout << c.first << " " << c.second << "\n";
    }

    return 0;
}