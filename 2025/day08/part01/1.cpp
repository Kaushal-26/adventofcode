// https://adventofcode.com/2025/day/8

#include <bits/stdc++.h>

// https://atcoder.github.io/ac-library/production/document_en/dsu.html

#ifndef ATCODER_DSU_HPP
#define ATCODER_DSU_HPP 1

#include <algorithm>
#include <cassert>
#include <vector>

namespace atcoder {

// Implement (union by size) + (path compression)
// Reference:
// Zvi Galil and Giuseppe F. Italiano,
// Data structures and algorithms for disjoint set union problems
struct dsu {
  public:
    dsu() : _n(0) {}
    dsu(int n) : _n(n), parent_or_size(n, -1) {}

    int merge(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        int x = leader(a), y = leader(b);
        if (x == y) return x;
        if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;
        return x;
    }

    bool same(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        return leader(a) == leader(b);
    }

    int leader(int a) {
        assert(0 <= a && a < _n);
        if (parent_or_size[a] < 0) return a;
        return parent_or_size[a] = leader(parent_or_size[a]);
    }

    int size(int a) {
        assert(0 <= a && a < _n);
        return -parent_or_size[leader(a)];
    }

    std::vector<std::vector<int>> groups() {
        std::vector<int> leader_buf(_n), group_size(_n);
        for (int i = 0; i < _n; i++) {
            leader_buf[i] = leader(i);
            group_size[leader_buf[i]]++;
        }
        std::vector<std::vector<int>> result(_n);
        for (int i = 0; i < _n; i++) {
            result[i].reserve(group_size[i]);
        }
        for (int i = 0; i < _n; i++) {
            result[leader_buf[i]].push_back(i);
        }
        result.erase(
            std::remove_if(result.begin(), result.end(),
                           [&](const std::vector<int>& v) { return v.empty(); }),
            result.end());
        return result;
    }

  private:
    int _n;
    // root node: -1 * component size
    // otherwise: parent
    std::vector<int> parent_or_size;
};

}  // namespace atcoder

#endif  // ATCODER_DSU_HPP


// ===========================================

std::string input;
std::istringstream oin;

void set_oin() {
        oin.clear(); oin.str(input);
}


// 10 for 1.in --> Sample Testcase
// 1000 for 2.in --> Main Testcase

const int LOOPS = 1000;

int main() {
        std::cin.tie(0) -> sync_with_stdio(0);
        // std::cin.exceptions(std::ios::badbit | std::ios::failbit);

        std::vector<std::array<int, 3>> points;
        int i = 0, j = 0;
        while (std::cin >> input) {
                points.push_back({0, 0, 0});
                j = 0;
                for (const auto s_value : std::views::split(input, ',')) {
                        int value = std::stoi(s_value | std::ranges::to<std::string>());
                        points[i][j] = value;
                        ++j;
                }
                ++i;
        }

        auto sq = [&](int x) -> long long {
                return (long long)x * x;
        };

        auto dis = [&](int a, int b) -> long long {
                return sq(points[a][0] - points[b][0]) + sq(points[a][1] - points[b][1]) + sq(points[a][2] - points[b][2]);
        };

        atcoder::dsu d(i);
        int dp[i][i];
        memset(dp, 0, sizeof(dp));
        for (int rep = 0; rep < LOOPS; rep++) {
                int minA = -1, minB = -1;
                for (int a = 0; a < i; ++a) {
                        for (int b = a + 1; b < i; ++b) {
                                if (dp[a][b]) continue;
                                if (minA == -1) {
                                        minA = a, minB = b;
                                } else if (dis(a, b) <= dis(minA, minB)) {
                                        minA = a, minB = b;
                                }
                        }
                }
                if (minA == -1) break;

                // std::cout << minA << " " << minB << " " << dis(minA, minB) << "\n";

                d.merge(minA, minB);
                dp[minA][minB] = 1;
        }

        auto groups = d.groups();
        std::ranges::sort(groups, [&](auto &A, auto &B) {
                return A.size() > B.size();
        });

        // for (auto &g : groups) {
        //         for (auto &el : g) std::cout << el << " ";
        //         std::cout << "\n";
        // }

        std::cout << (long long)groups[0].size() * groups[1].size() * groups[2].size() << "\n";
        return 0;
}
