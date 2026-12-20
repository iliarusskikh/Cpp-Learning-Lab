#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

int eggDrop(int n, int k) {
    if (k == 1 || k == 0) {
        return k;
    }
    if (n == 1) {
        return k;
    }

    int best = INT_MAX;
    for (int x = 1; x <= k; ++x) {
        const int res = std::max(eggDrop(n - 1, x - 1), eggDrop(n, k - x));
        if (res < best) {
            best = res;
        }
    }
    return best + 1;
}

int eggDropDP(int n, int k) {
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(k + 1, 0));
    for (int i = 1; i <= n; ++i) {
        dp[i][1] = 1;
        dp[i][0] = 0;
    }
    for (int j = 1; j <= k; ++j) {
        dp[1][j] = j;
    }
    for (int i = 2; i <= n; ++i) {
        for (int j = 2; j <= k; ++j) {
            dp[i][j] = INT_MAX;
            for (int x = 1; x <= j; ++x) {
                const int res = 1 + std::max(dp[i - 1][x - 1], dp[i][j - x]);
                dp[i][j] = std::min(dp[i][j], res);
            }
        }
    }
    return dp[n][k];
}

int main() {
    std::cout << "recursive: " << eggDrop(2, 10) << "\nDP: " << eggDropDP(2, 10) << '\n';
    return 0;
}
