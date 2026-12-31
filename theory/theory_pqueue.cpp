#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

class KthLargest {
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
    int K;

public:
    KthLargest(int k, const std::vector<int>& nums) : K(k) {
        for (int x : nums) {
            pq.push(x);
            if (static_cast<int>(pq.size()) > k) {
                pq.pop();
            }
        }
    }

    int add(int val) {
        pq.push(val);
        if (static_cast<int>(pq.size()) > K) {
            pq.pop();
        }
        return pq.top();
    }
};

int main() {
    std::priority_queue<int> maxh;
    maxh.push(10);
    maxh.push(30);
    maxh.push(20);
    std::cout << "max heap top " << maxh.top() << '\n';

    std::priority_queue<int, std::vector<int>, std::greater<int>> minh;
    for (int v : {10, 30, 20, 5, 1}) {
        minh.push(v);
    }
    std::cout << "min heap top " << minh.top() << '\n';

    std::vector<int> v1 = {20, 30, 40, 25, 15};
    std::make_heap(v1.begin(), v1.end());
    v1.push_back(50);
    std::push_heap(v1.begin(), v1.end());
    std::cout << "heap front " << v1.front() << '\n';

    std::vector<int> stream = {4, 5, 8, 2};
    KthLargest kth(3, stream);
    std::cout << kth.add(3) << '\n';
    return 0;
}
