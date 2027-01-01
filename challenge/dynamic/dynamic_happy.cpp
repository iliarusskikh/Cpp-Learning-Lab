#include <iostream>
#include <string>
#include <vector>

class Solution {
public:
    std::string getHappyString(int n, int k) {
        std::vector<std::vector<int>> f(n, std::vector<int>(3, 0));
        f[0][0] = f[0][1] = f[0][2] = 1;
        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < 3; ++j) {
                for (int c = 0; c < 3; ++c) {
                    if (j != c) {
                        f[i][c] += f[i - 1][j];
                    }
                }
            }
        }

        if (k > f[n - 1][0] + f[n - 1][1] + f[n - 1][2]) {
            return "";
        }

        std::string ans;
        int last = -1;
        for (int i = n - 1; i >= 0; --i) {
            for (int j = 0; j <= 2; ++j) {
                if (j == last) {
                    continue;
                }
                if (k > f[i][j]) {
                    k -= f[i][j];
                } else {
                    last = j;
                    ans += static_cast<char>('a' + j);
                    break;
                }
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    std::cout << s.getHappyString(3, 9) << '\n';
    return 0;
}
