// https://adventofcode.com/2025/day/9

#include <bits/stdc++.h>

std::string input;
std::istringstream oin;

void set_oin() {
        oin.clear(); oin.str(input);
}

int main() {
        std::cin.tie(0) -> sync_with_stdio(0);
        // std::cin.exceptions(std::ios::badbit | std::ios::failbit);

        std::vector<std::array<int, 2>> points;
        for (int i = 0; std::cin >> input; ++i) {
                points.push_back({0, 0});
                int j = 0;
                for (const auto s_value : std::views::split(input, ',')) {
                        int value = std::stoi(s_value | std::ranges::to<std::string>());
                        points[i][j] = value;
                        ++j;
                }
        }

        int N = (int) points.size();
        long long max_area = 0, area = 0;
        for (int i = 0; i < N; ++i) {
                for (int j = i + 1; j < N; ++j) {
                        int Px = points[i][0], Py = points[i][1];
                        int Qx = points[j][0], Qy = points[j][1];

                        if (Px > Qx) std::swap(Px, Qx), std::swap(Py, Qy);

                        if (Py <= Qy) {
                                area = Qx - Px + 1;
                                area *= Qy - Py + 1;
                        } else {
                                area = Qx - Px + 1;
                                area *= Py - Qy + 1;
                        }

                        max_area = std::max(max_area, area);
                }
        }

        std::cout << max_area << "\n";
        return 0;
}
