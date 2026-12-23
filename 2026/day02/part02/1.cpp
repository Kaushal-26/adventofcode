// https://adventofcode.com/2026/day/2

#include <bits/stdc++.h>

int main() {
        #ifdef Kaushal_26
        auto start_time = std::chrono::high_resolution_clock::now();
        #endif

        auto solve = [&]() -> void {
                std::string S; std::cin >> S;

                std::string F = "roygbvroygbv";

                std::map<char, int> idx;
                for (int i = 0; i < 6; ++i) idx[F[i]] = i;

                int dp[7][7] = {0};
                for (int i = 0; i < 6; ++i) {
                        for (int j = 0; j < 6; ++j) {
                                dp[i][j] = j - i;
                                if (dp[i][j] < 0) dp[i][j] += 6;
                                if (i == j) dp[i][i] = 6;
                        }
                }

                auto answer = [&](std::string T) -> int {
                        int res = 0, it = 0;
                        for (int i = 0, ok = 0; i < (int)T.size(); ++i) {
                                ok = 0;
                                for (int j = it + 1; j < (int)F.size(); ++j) {
                                        ok++;
                                        if (T[i] == F[j]) {
                                                it = j % 6;     
                                                break;
                                        }
                                }
                                res += ok;
                        }
                        return res;
                };

                auto go = [&](int first_char) -> int {
                        std::map<char, int> h;
                        for (auto &s : S) h[s] ++;

                        if (h[F[first_char]] == 0) return 0;
                        
                        std::string nS = std::string(1, F[first_char]);
                        h[F[first_char]] --;

                        int last = first_char;
                        for (int i = 1; i < (int)S.size(); ++i) {
                                int pos = 6;
                                for (int j = 0; j < 6; ++j) {
                                        if (h[F[j]] > 0 && dp[last][j] > dp[last][pos]) {
                                                pos = j;
                                        }
                                }

                                nS += F[pos];
                                h[F[pos]] --;
                                last = pos;
                        }
                
                        return answer(nS);
                };

                int best = 0;
                for (int i = 0; i < 6; ++i) {
                        int tk = go(i);
                        best = std::max(best, tk);
                }

                std::cout << best << "\n";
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
