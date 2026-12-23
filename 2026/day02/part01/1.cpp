// https://adventofcode.com/2026/day/2

#include <bits/stdc++.h>

int main() {
        #ifdef Kaushal_26
        auto start_time = std::chrono::high_resolution_clock::now();
        #endif

        auto solve = [&]() -> void {
                std::string S; std::cin >> S;

                std::string F = "roygbvroygbv";

                int res = 0, it = 0;
                for (int i = 0, ok = 0; i < (int)S.size(); ++i) {
                        ok = 0;
                        for (int j = it + 1; j < (int)F.size(); ++j) {
                                ok++;
                                if (S[i] == F[j]) {
                                        it = j % 6;     
                                        break;
                                }
                        }
                        res += ok;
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
