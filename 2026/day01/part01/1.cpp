// https://adventofcode.com/2026/day/1

#include <bits/stdc++.h>
#include <cassert>

int main() {
        #ifdef Kaushal_26
        auto start_time = std::chrono::high_resolution_clock::now();
        #endif

        auto solve = [&]() -> void {
                std::map<int, int> hash;
                for (int i = 0; std::cin >> i;) {
                        hash[i] ++;
                }

                assert((int)hash.size() >= 3);

                std::map<int, std::vector<int>, std::greater<int>> highest;
                for (auto &[x, y] : hash) {
                        highest[y].push_back(x);
                }

                for (auto it = ++highest.begin(); it != highest.end(); ++it) {
                        for (auto &el : it -> second) {
                                (highest.begin() -> second).push_back(el);
                        }
                }

                int64_t res = 1;
                for (int i = 0; i < 3; ++i) {
                        res *= (highest.begin() -> second)[i];
                }

                std::cout << res << "\n";
        };

        int testcases = 1; // std::cin >> testcases;
        for (int i = 1; i <= testcases; ++ i) {
                #ifdef Kaushal_26
                std::cout << "\n\n" << std::string(50, '=');
                std::cout << "\n\n" << "Testcase #" << i << ": ";
                #endif

                solve();
        }

        #ifdef Kaushal_26
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        std::cout << "\n\n" << std::string(50, '=');
        std::cout << "\n\n" << "Time taken: " << duration.count() << " milliseconds";
        std::cout << "\n\n" << std::string(50, '=') << "\n\n";
        #endif

        return 0;
}
