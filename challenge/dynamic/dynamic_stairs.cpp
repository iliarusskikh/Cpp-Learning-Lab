#include <iostream>
#include <vector>

int findStep(int n) {
    if (n == 1 || n == 0) {
        return 1;
    }
    if (n == 2) {
        return 2;
    }
    return findStep(n - 3) + findStep(n - 2) + findStep(n - 1);
}

int countWays(int n) {
    if (n < 0) {
        return 0;
    }
    std::vector<int> res(n + 1);
    res[0] = 1;
    if (n >= 1) {
        res[1] = 1;
    }
    if (n >= 2) {
        res[2] = 2;
    }
    for (int i = 3; i <= n; ++i) {
        res[i] = res[i - 1] + res[i - 2] + res[i - 3];
    }
    return res[n];
}

int main() {
    const int n = 4;
    std::cout << "recursive: " << findStep(n) << "\nDP: " << countWays(n) << '\n';
    return 0;
}
